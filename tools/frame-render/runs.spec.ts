/**
 * Specs for the runs the watch keeps a drawn frame in, and the draw that falls back to a frame without its
 * clock mesh.
 *
 * The runs are plain C, so this builds tools/frame-render/check-runs.c with the computer's C compiler and
 * reads what it prints. What is worth pinning is that a repeat reads back as exactly the pixels it stands
 * for on every look, that a bad entry never reads past its block, that the heaviest frame stays inside the
 * blocks it was measured at, and that a short heap leaves the frame without its mesh rather than black.
 *
 * The harness makes the heap run short by wrapping malloc at link time, which needs the GNU linker, so
 * these run on Linux and in CI.
 */
import { execFileSync } from 'node:child_process';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { afterAll, beforeAll, describe, expect, test } from 'vitest';
import { buildFrameTool } from './pack-frames.ts';

/** Long enough for a slow machine to compile the tables and draw every look, which takes a few seconds. */
const BUILD_TIMEOUT_MS = 60000;

/** The linker flags that hand every malloc, calloc, and free to the harness. */
const WRAP = ['-Wl,--wrap=malloc', '-Wl,--wrap=calloc', '-Wl,--wrap=free'];

/** Klingon Engineering's place among the looks in the packed tables, on the first theme. */
const KLINGON_ENGINEERING_LOOK = 75;

/** The blocks Klingon Engineering takes on its own Klingon Replica theme, and on Lower Decks, the heaviest. */
const KLINGON_ENGINEERING_BLOCKS = 12;

let dir: string;

/** Builds one copy of the harness, flat or round. */
function harness(round: boolean): string {
  const out = path.join(dir, round ? 'check-round' : 'check-flat');

  if (!fs.existsSync(out)) {
    buildFrameTool('tools/frame-render/check-runs.c', round, out, WRAP);
  }

  return out;
}

/** What each check printed, kept so two specs reading one check only run it once. */
const printed = new Map<string, Map<string, string>>();

/** Runs one check and returns its lines as a map from everything before the last word to the last word. */
function run(round: boolean, check: string): Map<string, string> {
  const key = `${round} ${check}`;

  if (!printed.has(key)) {
    const output = execFileSync(harness(round), [check], { encoding: 'utf8', maxBuffer: 1 << 22 });
    const lines = output.trim().split('\n');

    printed.set(key, new Map(lines.map((line) => [line.slice(0, line.lastIndexOf(' ')), line.slice(line.lastIndexOf(' ') + 1)])));
  }

  return printed.get(key)!;
}

beforeAll(() => {
  dir = fs.mkdtempSync(path.join(os.tmpdir(), 'frame-runs-'));
});

afterAll(() => {
  fs.rmSync(dir, { recursive: true, force: true });
});

describe('frame runs', () => {
  /** A repeat that played a byte too many or too few would shift the rest of a mesh row on the watch. */
  test.each([
    { screen: 'emery', round: false },
    { screen: 'gabbro', round: true },
  ])('read back as the rows they were packed from on every $screen look', ({ round }) => {
    const lines = run(round, 'lossless');

    const result = lines.get('wrong');

    expect(Number(lines.get('looks'))).toBeGreaterThan(1000);
    expect(result).toBe('0');
  }, BUILD_TIMEOUT_MS);

  /** A row shape no look has yet, such as a run past 255 inside a cell, must still read back as it went in. */
  test('read back as the made up rows they were packed from', () => {
    const lines = run(false, 'writer');

    const result = lines.get('wrong');

    expect(Number(lines.get('rows'))).toBeGreaterThan(50000);
    expect(result).toBe('0');
  }, BUILD_TIMEOUT_MS);

  /** Klingon Engineering is the heaviest frame, and its blocks are what the heap gate on the watch was measured at. */
  test('keep Klingon Engineering to 12 blocks on every theme', () => {
    const lines = run(false, 'lossless');
    const counts = [...lines].filter(([key]) => key.startsWith('blocks ')).map(([, count]) => Number(count));

    const replica = lines.get('blocks klingon 1 12 mesh plain');
    const lowerDecks = lines.get('blocks klingon 1 1 mesh plain');

    expect(Number(replica)).toBe(KLINGON_ENGINEERING_BLOCKS);
    expect(Number(lowerDecks)).toBe(KLINGON_ENGINEERING_BLOCKS);
    expect(Math.max(...counts)).toBe(KLINGON_ENGINEERING_BLOCKS);
  }, BUILD_TIMEOUT_MS);

  /**
   * A bad entry is a read past the block, which on the watch is a crash or garbage on screen. The harness
   * keeps no memory either side of the block, so such a read stops it and the spec fails.
   */
  test('end a row in black at a bad entry rather than reading past its block', () => {
    const lines = run(false, 'malformed');
    const cases = [...lines].filter(([key]) => key.startsWith('case '));

    const result = cases.filter(([, ok]) => ok !== '1').map(([name]) => name);

    expect(cases.length).toBeGreaterThan(5);
    expect(result).toEqual([]);
    expect(lines.get('malformed')).toBe('200000');
  }, BUILD_TIMEOUT_MS);
});

describe('frame draw', () => {
  /** Without the retry, a heap too short for the mesh leaves the wearer black under the panels until the next load. */
  test('draws the frame without its clock mesh when the heap runs short', () => {
    const lines = run(false, 'fallback');

    const result = lines.get('short matches');

    expect(Number(lines.get('mesh peak'))).toBeGreaterThan(Number(lines.get('plain peak')));
    expect(Number(lines.get('short refused'))).toBeGreaterThan(0);
    expect(lines.get('short drawn')).toBe('1');
    expect(result).toBe('1');
  }, BUILD_TIMEOUT_MS);

  /** A frame that fits nowhere has to give back what it took, or every later load has less heap. */
  test('gives back all it took when even the frame without its mesh does not fit', () => {
    const lines = run(false, 'fallback');

    const result = lines.get('left held');

    expect(lines.get('shorter drawn')).toBe('0');
    expect(result).toBe('0');
  }, BUILD_TIMEOUT_MS);
});

describe('frame packer', () => {
  /** A frame whose runs need more blocks than the watch allows would only fail on someone's wrist. */
  test('turns away a look whose runs need more blocks than a frame can take', () => {
    const packer = path.join(dir, 'pack-short');

    buildFrameTool('tools/frame-render/pack.c', false, packer, [`-DFRAME_RUNS_BLOCKS=${KLINGON_ENGINEERING_BLOCKS - 1}`]);

    const result = () => execFileSync(packer, { stdio: ['ignore', 'ignore', 'pipe'], encoding: 'utf8' });

    expect(result).toThrow(`look ${KLINGON_ENGINEERING_LOOK}, layout 5 in theme 0, needs more than ${KLINGON_ENGINEERING_BLOCKS - 1} blocks of runs`);
  }, BUILD_TIMEOUT_MS);
});
