/**
 * Keeps a picture of each frame layout in tools/frame-render/pictures, so a change to the drawing code
 * or a table shows as a picture that no longer matches.
 *
 * The frames are drawn on the computer by render.c, with the same code the watch draws them with. The
 * themes share a layout's shapes, so one theme of each layout is kept. After a change that is meant to
 * move something, run npm run gen:frame-pictures, look over the pictures git lists, and commit them.
 */
import { execFileSync } from 'node:child_process';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import sharp from 'sharp';
import { buildFrameTool } from './pack-frames.ts';

/** Where the saved pictures are, in a folder for each shape of screen. */
const PICTURES = path.join(import.meta.dirname, 'pictures');

/** How the names of the kept theme's frames end. */
const KEPT_THEME = '-classic.ppm';

/** A picture's pixels, three bytes each. */
export interface FramePicture {
  width: number;
  height: number;
  pixels: Buffer;
}

/** One shape of screen and the folder its pictures are in. */
export interface PictureSet {
  folder: string;
  /** Whether it is drawn from the round tables. */
  round: boolean;
}

/** Every set of pictures, one for each shape of screen. */
export const PICTURE_SETS: PictureSet[] = [
  { folder: path.join(PICTURES, 'emery'), round: false },
  { folder: path.join(PICTURES, 'gabbro'), round: true },
];

/** Reads a picture render.c wrote. Its header is three lines, the size on the second. */
function readPpm(file: string): FramePicture {
  const bytes = fs.readFileSync(file);
  const header = /^P6\n(\d+) (\d+)\n255\n/.exec(bytes.toString('latin1', 0, 32));

  if (!header) {
    throw new Error(`${file} is not a picture render.c wrote`);
  }

  return { width: Number(header[1]), height: Number(header[2]), pixels: bytes.subarray(header[0].length) };
}

/**
 * Draws the kept theme of every layout.
 *
 * @param round Whether to draw the round frames.
 * @return Each picture by its name, such as starfleet-stardate-mirrored.
 */
export function drawPictures(round: boolean): Map<string, FramePicture> {
  const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'frame-pictures-'));

  try {
    const program = path.join(dir, 'render');

    buildFrameTool('tools/frame-render/render.c', round, program);
    execFileSync(program, [dir], { stdio: ['ignore', 'ignore', 'inherit'] });

    const names = fs.readdirSync(dir).filter((name) => name.endsWith(KEPT_THEME));

    return new Map(names.sort().map((name) => [name.slice(0, -KEPT_THEME.length), readPpm(path.join(dir, name))]));
  } finally {
    fs.rmSync(dir, { recursive: true, force: true });
  }
}

/**
 * Reads a set's saved pictures.
 *
 * @param folder The set's folder.
 * @return Each picture by its name, the way drawPictures names them.
 */
export async function readPictures(folder: string): Promise<Map<string, FramePicture>> {
  const pictures = new Map<string, FramePicture>();

  for (const name of fs.readdirSync(folder).sort()) {
    const { data, info } = await sharp(path.join(folder, name))
      .removeAlpha()
      .raw()
      .toBuffer({ resolveWithObject: true });

    pictures.set(path.basename(name, '.png'), { width: info.width, height: info.height, pixels: data });
  }

  return pictures;
}

/**
 * Writes pictures into a folder as PNGs, clearing out any already there.
 *
 * @param folder The folder, made if it is missing.
 * @param pictures Each picture by its name.
 */
export async function writePictures(folder: string, pictures: Map<string, FramePicture>): Promise<void> {
  fs.rmSync(folder, { recursive: true, force: true });
  fs.mkdirSync(folder, { recursive: true });

  for (const [name, { width, height, pixels }] of pictures) {
    await sharp(pixels, { raw: { width, height, channels: 3 } })
      .png({ compressionLevel: 9 })
      .toFile(path.join(folder, `${name}.png`));
  }
}

/** Draws every set and saves it over the pictures already there. */
async function savePictures(): Promise<void> {
  for (const { folder, round } of PICTURE_SETS) {
    const pictures = drawPictures(round);

    await writePictures(folder, pictures);
    console.log(`Saved ${pictures.size} frame pictures in ${path.relative(process.cwd(), folder)}`);
  }
}

// every Node the face's engines allow has import.meta.main
if (import.meta.main) {
  void savePictures();
}
