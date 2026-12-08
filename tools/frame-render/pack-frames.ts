/**
 * Packs the frame tables in src/frames into resources/data/frames.g.bin, the resource the watch draws
 * its frames from.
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

/** The resource the watch reads, committed beside the face's other resources. */
export const FRAMES_RESOURCE = path.join(ROOT, 'resources/data/frames.g.bin');

/**
 * The C the packer is built from: the packer, then every table in src/frames and the folder each culture
 * keeps there, so a new table file needs no edit here.
 */
const SOURCES = [
  'tools/frame-render/pack.c',
  ...fs
    .readdirSync(path.join(ROOT, 'src/frames'), { recursive: true, encoding: 'utf8' })
    .filter((name) => name.endsWith('.c'))
    .map((name) => `src/frames/${name.split(path.sep).join('/')}`)
    .sort(),
];

/**
 * Builds the packer in a folder of its own, runs it, and returns the resource it writes.
 *
 * @return The packed tables.
 */
export function packFrames(): Buffer {
  const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'frames-'));

  try {
    const packer = path.join(dir, 'pack');

    execFileSync(
      'cc',
      ['-std=c11', '-Wall', '-Wextra', '-Werror', '-O2', '-Isrc/c/frame', '-Isrc/frames', ...SOURCES, '-o', packer],
      { cwd: ROOT, stdio: ['ignore', 'inherit', 'inherit'] }
    );

    return execFileSync(packer, { cwd: ROOT, stdio: ['ignore', 'pipe', 'inherit'], maxBuffer: 1 << 20 });
  } finally {
    fs.rmSync(dir, { recursive: true, force: true });
  }
}

// every Node the face's engines allow has import.meta.main
if (import.meta.main) {
  fs.mkdirSync(path.dirname(FRAMES_RESOURCE), { recursive: true });
  fs.writeFileSync(FRAMES_RESOURCE, packFrames());
  console.log(`Packed the frame tables into ${path.relative(ROOT, FRAMES_RESOURCE)}`);
}
