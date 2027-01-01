/**
 * Cuts the mask walks' screenshots into the crops folder the masks tool decodes from.
 *
 * Each walk's shots sit in a folder named after the walk, shot_000.png and on, one a step and look in shot
 * order: every step shown in each of its walk's looks in turn. Each picture a step cuts goes into
 * <out>/<set>-<look>/<file>, such as panel-probe-a/klingon-heart-slot.png.
 *
 * Before it cuts anything it checks each shot was taken in the look its place says, since one dropped tap
 * shifts every shot after it into the wrong look. The frame under a shot comes from the frame layers, and
 * plenty of a frame's coloured pixels show through whatever the watch draws over it, a quarter at least even
 * under Orbit's rings. So a shot whose frame matches the frame of its look less well than the frame of another
 * look, or matches under a quarter of it, stops the cut.
 *
 * Usage: node tools/masks/crop-shots.ts --watch=<emery|gabbro> --shots=<folder> --out=<folder>
 */
import fs from 'node:fs';
import path from 'node:path';
import sharp from 'sharp';
import { readPicture } from '../../paf/plugins/thumbnails/masks/shots.ts';
import type { Watch } from '../../src/settings-app/models/settings-data.models.ts';
import { framePixels } from './frame-layers.ts';
import { picturesOf, walks, type Walk } from './plan.ts';

/**
 * How much of a frame's coloured pixels show the frame's own colour in a shot.
 *
 * @param shot The shot's pixels.
 * @param frame The frame's pixels.
 * @return The share, 0 to 1.
 */
export function frameMatch(shot: Uint8Array, frame: Uint8Array): number {
  let coloured = 0;
  let matching = 0;

  for (let pixel = 0; pixel < frame.length; pixel++) {
    if (frame[pixel] !== 0) {
      coloured++;
      matching += shot[pixel] === frame[pixel] ? 1 : 0;
    }
  }

  return coloured ? matching / coloured : 1;
}

/**
 * Checks every shot of a walk was taken in the look its place says.
 *
 * @param walk The walk.
 * @param dir The folder holding its shots.
 * @return One line for each shot that looks wrong. Empty means every shot sits where it should.
 */
export async function checkShots(walk: Walk, dir: string): Promise<string[]> {
  const problems: string[] = [];

  for (let step = 0; step < walk.screens.length; step++) {
    const frame = walk.screens[step].pictures[0].frame;

    for (let look = 0; look < walk.themes.length; look++) {
      const shot = path.join(dir, `shot_${String(step * walk.themes.length + look).padStart(3, '0')}.png`);

      if (!fs.existsSync(shot)) {
        problems.push(`${walk.name} step ${step} ${walk.looks[look]}: no ${path.basename(shot)}`);
        continue;
      }

      const pixels = (await readPicture(shot)).rgb;
      const scores = walk.themes.map((theme) => frameMatch(pixels, framePixels(walk.watch, frame, theme).pixels));
      const own = scores[look];
      const best = Math.max(...scores.filter((_score, at) => at !== look));

      if (own < 0.25 || own < best - 0.02) {
        problems.push(`${walk.name} step ${step} ${walk.looks[look]}: its frame matches ${Math.round(own * 100)}% against ${Math.round(best * 100)}% for another look`);
      }
    }
  }

  return problems;
}

/**
 * Cuts every picture of every walk on a watch out of its shots.
 *
 * @param watch The watch.
 * @param shotsDir The folder holding a folder of shots for each walk.
 * @param out The crops folder.
 * @return How many crops it wrote.
 */
export async function cropShots(watch: Watch, shotsDir: string, out: string): Promise<number> {
  let written = 0;

  for (const walk of walks(watch)) {
    const dir = path.join(shotsDir, walk.name);

    // every walk feeds a look some set decodes or checks with, so a walk left unshot would leave every picture
    // plain, and the masks tool would write that over the committed masks
    if (!fs.existsSync(dir)) {
      throw new Error(`no shots for ${walk.name} in ${shotsDir}. Every mask walk has to be shot before the cut`);
    }

    const problems = await checkShots(walk, dir);

    if (problems.length) {
      throw new Error(`${walk.name}'s shots are out of step:\n  ${problems.join('\n  ')}`);
    }

    // each shot is read whole once, however many pictures it is cut into, since sharp opening a file by path is
    // many times slower on a Windows drive under WSL
    const read = new Map<string, Buffer>();

    for (const picture of picturesOf(walk)) {
      if (picture.box.w === 0) {
        throw new Error(`${walk.name} has no panel boxes yet. Measure them from its Classic shots into tools/masks/panel-boxes.json, or round-panel-boxes.json for gabbro, first`);
      }

      for (let look = 0; look < walk.themes.length; look++) {
        const shot = path.join(dir, `shot_${String(picture.step * walk.themes.length + look).padStart(3, '0')}.png`);
        const folder = path.join(out, `${picture.set}-${walk.looks[look]}`);
        const { x, y, w, h } = picture.box;
        const pixels = read.get(shot) ?? fs.readFileSync(shot);

        read.set(shot, pixels);
        fs.mkdirSync(folder, { recursive: true });
        await sharp(pixels).extract({ left: x, top: y, width: w, height: h }).png().toFile(path.join(folder, picture.file));
        written++;
      }
    }
  }

  return written;
}

// every Node the face's engines allow has import.meta.main
if (import.meta.main) {
  const option = (name: string) => process.argv.find((arg) => arg.startsWith(`--${name}=`))?.slice(name.length + 3);
  const watch = option('watch') as Watch | undefined;
  const shots = option('shots');
  const out = option('out');

  if ((watch !== 'emery' && watch !== 'gabbro') || !shots || !out) {
    console.error('usage: node tools/masks/crop-shots.ts --watch=<emery|gabbro> --shots=<folder> --out=<folder>');
    process.exit(1);
  }

  cropShots(watch, path.resolve(shots), path.resolve(out))
    .then((count) => console.log(`cut ${count} crops into ${out}`))
    .catch((error: Error) => {
      console.error(error.message);
      process.exit(1);
    });
}
