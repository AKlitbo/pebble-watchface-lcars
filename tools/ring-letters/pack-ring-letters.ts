/**
 * Packs Antonio's letter outlines into resources/data/ring-letters.g.bin, which a round watch reads to
 * bend its words around the ring.
 *
 * The watch's own fonts are pictures of letters that only sit level, so a word on the ring is drawn from
 * its outline instead. This reads the outlines straight from the font file, turns each curve into a few
 * short lines, and keeps the characters from space to Z, since every word on the ring is in capitals.
 *
 * The file opens with where each character starts, 16 bits each, low byte first. A character is its
 * width, how many outlines it has, how many points are in each, and then the points, a byte each way.
 * Lengths are in 1/200ths of the font's size, with ORIGIN_X and ORIGIN_Y added so none is negative.
 * src/c/draw/ring_words.c reads it, and has the same numbers.
 *
 * Run it through npm run gen:ring-letters. A spec packs it again and checks the committed file matches.
 */
import fs from 'node:fs';
import path from 'node:path';

/** The face's root, two folders up from this file. */
const ROOT = path.resolve(import.meta.dirname, '../..');

/** The resource the watch reads, committed beside the face's other resources. */
export const RING_LETTERS_RESOURCE = path.join(ROOT, 'resources/data/ring-letters.g.bin');

/** The font every word on the face is set in. */
const FONT = path.join(ROOT, 'resources/fonts/Antonio.ttf');

/** The first and last characters kept. */
const FIRST = ' '.charCodeAt(0);
const LAST = 'Z'.charCodeAt(0);

/** How finely a length is kept, as parts of the font's size. */
const UNITS = 200;

/** Added to each point, so one left of the letter's start or under its line still fits a byte. */
const ORIGIN_X = 20;
const ORIGIN_Y = 40;

/** How many lines each curve turns into. The words are at most 16 pixels tall, where more don't show. */
const CURVE_STEPS = 3;

/** A point on an outline, in the font's own units. */
interface FontPoint {
  x: number;
  y: number;
  /** Whether the outline passes through it, rather than bending toward it. */
  on: boolean;
}

/** The point halfway between two, which an outline passes through when two bends follow each other. */
function between(one: FontPoint, other: FontPoint): FontPoint {
  return { x: (one.x + other.x) / 2, y: (one.y + other.y) / 2, on: true };
}

/** Reads the few tables of a TrueType font the outlines need. */
class Font {
  private readonly data: Buffer;
  private readonly tables = new Map<string, number>();

  constructor(file: string) {
    this.data = fs.readFileSync(file);

    for (let index = 0; index < this.data.readUInt16BE(4); index++) {
      const entry = 12 + index * 16;

      this.tables.set(this.data.toString('latin1', entry, entry + 4), this.data.readUInt32BE(entry + 8));
    }
  }

  /** Where a table starts in the file. */
  private table(name: string): number {
    const at = this.tables.get(name);

    if (at === undefined) {
      throw new Error(`${FONT} has no ${name} table`);
    }

    return at;
  }

  /** The font's units to its size. */
  get unitsPerEm(): number {
    return this.data.readUInt16BE(this.table('head') + 18);
  }

  /** The glyph a character draws, from the format 4 map every font carries. */
  glyphFor(char: number): number {
    const cmap = this.table('cmap');
    const data = this.data;

    for (let index = 0; index < data.readUInt16BE(cmap + 2); index++) {
      const map = cmap + data.readUInt32BE(cmap + 4 + index * 8 + 4);

      if (data.readUInt16BE(map) !== 4) {
        continue;
      }

      const span = data.readUInt16BE(map + 6);
      const ends = map + 14;
      const starts = ends + span + 2;
      const deltas = starts + span;
      const offsets = deltas + span;

      for (let segment = 0; segment < span; segment += 2) {
        const start = data.readUInt16BE(starts + segment);

        if (char < start || char > data.readUInt16BE(ends + segment)) {
          continue;
        }

        const delta = data.readUInt16BE(deltas + segment);
        const offset = data.readUInt16BE(offsets + segment);

        return offset === 0
          ? (char + delta) & 0xffff
          : (data.readUInt16BE(offsets + segment + offset + (char - start) * 2) + delta) & 0xffff;
      }
    }

    throw new Error(`${FONT} has no ${String.fromCharCode(char)}`);
  }

  /** How far a glyph moves the next one along. */
  advance(glyph: number): number {
    const count = this.data.readUInt16BE(this.table('hhea') + 34);

    return this.data.readUInt16BE(this.table('hmtx') + Math.min(glyph, count - 1) * 4);
  }

  /** A glyph's outlines. One built from others, such as a colon from two dots, gathers theirs. */
  outlines(glyph: number): FontPoint[][] {
    const data = this.data;
    const long = data.readInt16BE(this.table('head') + 50) === 1;
    const loca = this.table('loca');
    const place = (index: number): number => (long ? data.readUInt32BE(loca + index * 4) : data.readUInt16BE(loca + index * 2) * 2);

    if (place(glyph) === place(glyph + 1)) {
      return [];
    }

    const at = this.table('glyf') + place(glyph);
    const count = data.readInt16BE(at);

    return count < 0 ? this.compound(at + 10) : this.simple(at + 10, count);
  }

  /** The outlines of a glyph made of other glyphs, each moved into place. */
  private compound(start: number): FontPoint[][] {
    const data = this.data;
    const out: FontPoint[][] = [];
    let at = start;
    let flags: number;

    do {
      flags = data.readUInt16BE(at);

      // 1 is for offsets of two bytes, 2 for offsets rather than points to match, and the rest scale
      if (!(flags & 2) || flags & (8 | 64 | 128)) {
        throw new Error('a compound letter is scaled or matched by points, which this does not read');
      }

      const part = data.readUInt16BE(at + 2);
      const wide = (flags & 1) !== 0;
      const dx = wide ? data.readInt16BE(at + 4) : data.readInt8(at + 4);
      const dy = wide ? data.readInt16BE(at + 6) : data.readInt8(at + 5);

      for (const outline of this.outlines(part)) {
        out.push(outline.map((point) => ({ ...point, x: point.x + dx, y: point.y + dy })));
      }

      at += wide ? 8 : 6;
    } while (flags & 32);

    return out;
  }

  /** The outlines of a glyph with points of its own. */
  private simple(start: number, count: number): FontPoint[][] {
    const data = this.data;
    const ends = Array.from({ length: count }, (_, index) => data.readUInt16BE(start + index * 2));
    const total = ends[count - 1] + 1;
    let at = start + count * 2;

    at += 2 + data.readUInt16BE(at);

    const flags: number[] = [];

    while (flags.length < total) {
      const flag = data[at++];
      const times = flag & 8 ? data[at++] + 1 : 1;

      for (let index = 0; index < times; index++) {
        flags.push(flag);
      }
    }

    // a step is a byte with its sign in the flag, two bytes, or left out when it is the same place
    const walk = (short: number, same: number): number[] => {
      let value = 0;

      return flags.map((flag) => {
        if (flag & short) {
          value += flag & same ? data[at++] : -data[at++];
        } else if (!(flag & same)) {
          value += data.readInt16BE(at);
          at += 2;
        }

        return value;
      });
    };

    const xs = walk(2, 16);
    const ys = walk(4, 32);
    const points = flags.map((flag, index) => ({ x: xs[index], y: ys[index], on: (flag & 1) === 1 }));

    return ends.map((end, index) => points.slice(index === 0 ? 0 : ends[index - 1] + 1, end + 1));
  }
}

/** Turns an outline's curves into short lines. */
function flatten(outline: FontPoint[]): FontPoint[] {
  // the points an outline only bends toward get the ones it passes through put in between them
  const full = outline.flatMap((point, index) => {
    const next = outline[(index + 1) % outline.length];

    return point.on || next.on ? [point] : [point, between(point, next)];
  });
  const first = full.findIndex((point) => point.on);
  const turned = [...full.slice(first), ...full.slice(0, first), full[first]];
  const out: FontPoint[] = [];

  for (let index = 0; index < turned.length - 1; index++) {
    const point = turned[index];

    if (point.on) {
      out.push(point);
      continue;
    }

    const from = turned[index - 1];
    const to = turned[index + 1];

    for (let step = 1; step < CURVE_STEPS; step++) {
      const t = step / CURVE_STEPS;
      const bend = (a: number, b: number, c: number): number => (1 - t) ** 2 * a + 2 * t * (1 - t) * b + t * t * c;

      out.push({ x: bend(from.x, point.x, to.x), y: bend(from.y, point.y, to.y), on: true });
    }
  }

  return out;
}

/**
 * Reads the font and packs its letters.
 *
 * @return The packed letters.
 */
export function packRingLetters(): Buffer {
  const font = new Font(FONT);
  const scale = UNITS / font.unitsPerEm;
  const letters: Buffer[] = [];

  for (let char = FIRST; char <= LAST; char++) {
    const glyph = font.glyphFor(char);
    const outlines = font.outlines(glyph).map(flatten);
    const points = outlines.flat().flatMap((point) => [Math.round(point.x * scale) + ORIGIN_X, Math.round(point.y * scale) + ORIGIN_Y]);
    const bytes = [Math.round(font.advance(glyph) * scale), outlines.length, ...outlines.map((outline) => outline.length), ...points];

    if (bytes.some((byte) => byte < 0 || byte > 255)) {
      throw new Error(`${String.fromCharCode(char)} has a number that doesn't fit a byte`);
    }

    letters.push(Buffer.from(bytes));
  }

  const starts = Buffer.alloc(letters.length * 2);
  let at = starts.length;

  letters.forEach((letter, index) => {
    starts.writeUInt16LE(at, index * 2);
    at += letter.length;
  });

  return Buffer.concat([starts, ...letters]);
}

// every Node the face's engines allow has import.meta.main
if (import.meta.main) {
  fs.writeFileSync(RING_LETTERS_RESOURCE, packRingLetters());
  console.log(`Packed the ring letters into ${path.relative(ROOT, RING_LETTERS_RESOURCE)}`);
}
