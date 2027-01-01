/**
 * Packs the frame tables in src/frames into resources/data/frames.g.bin, the resource the watch draws
 * its frames from, and the round ones in src/frames/round into frames-round.g.bin for a round watch.
 *
 * The tables are C, so this builds tools/frame-render/pack.c with them using the computer's own C
 * compiler, runs it, and keeps what it writes. Run it through npm run gen:frames after editing a table.
 * The frames spec packs them again and checks the committed resource still matches.
 */
import { execFileSync } from 'node:child_process';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';

/** The face's root, two folders up from this file. */
const ROOT = path.resolve(import.meta.dirname, '../..');

/** Where the round tables sit under src/frames. */
const ROUND = 'round/';

/** One packed resource, committed beside the face's other resources. */
interface FramePack {
  /** The resource the watch reads. */
  resource: string;
  /** Whether it holds the round tables. */
  round: boolean;
}

/** Every packed resource, one for each shape of screen. */
export const FRAME_PACKS: FramePack[] = [
  { resource: path.join(ROOT, 'resources/data/frames.g.bin'), round: false },
  { resource: path.join(ROOT, 'resources/data/frames-round.g.bin'), round: true },
];

/**
 * The C a frame tool is built from: the tool, the watch's own frame drawing it checks each look with, then
 * every table in src/frames and the folder each culture keeps there, so a new table file needs no edit here.
 */
function sources(tool: string, round: boolean): string[] {
  const tables = fs
    .readdirSync(path.join(ROOT, 'src/frames'), { recursive: true, encoding: 'utf8' })
    .map((name) => name.split(path.sep).join('/'))
    .filter((name) => name.endsWith('.c') && name.startsWith(ROUND) === round)
    .map((name) => `src/frames/${name}`)
    .sort();

  return [tool, 'src/c/frame/frame_raster.c', 'src/c/frame/frame_runs.c', 'src/c/frame/frame_draw.c', ...tables];
}

/**
 * Builds a frame tool with the computer's own C compiler, along with the watch's frame drawing and every
 * table.
 *
 * @param tool The tool's C file, from the face's root.
 * @param round Whether to build it with the round tables.
 * @param out Where the program goes.
 * @param extra More arguments for the compiler, such as a define.
 */
export function buildFrameTool(tool: string, round: boolean, out: string, extra: string[] = []): void {
  execFileSync(
    'cc',
    ['-std=c11', '-Wall', '-Wextra', '-Werror', '-O2', '-Isrc/c/frame', '-Isrc/frames', ...(round ? ['-DFRAME_ROUND'] : []), ...sources(tool, round), ...extra, '-o', out],
    { cwd: ROOT, stdio: ['ignore', 'inherit', 'inherit'] }
  );
}

/**
 * Builds the packer in a folder of its own, runs it, and returns the resource it writes.
 *
 * @param round Whether to pack the round tables.
 * @return The packed tables.
 */
export function packFrames(round: boolean): Buffer {
  const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'frames-'));

  try {
    const packer = path.join(dir, 'pack');

    buildFrameTool('tools/frame-render/pack.c', round, packer);

    return execFileSync(packer, { cwd: ROOT, stdio: ['ignore', 'pipe', 'inherit'], maxBuffer: 1 << 20 });
  } finally {
    fs.rmSync(dir, { recursive: true, force: true });
  }
}

// every Node the face's engines allow has import.meta.main
if (import.meta.main) {
  for (const { resource, round } of FRAME_PACKS) {
    fs.mkdirSync(path.dirname(resource), { recursive: true });
    fs.writeFileSync(resource, packFrames(round));
    console.log(`Packed the frame tables into ${path.relative(ROOT, resource)}`);
  }
}
