/**
 * The frame layers the masks paint over, built from the watch's own frame drawing on the computer.
 *
 * The watch draws its frame from the C tables in src/frames, so the frame under a picture never has to be
 * shot. frame-layers.c draws every frame in every theme, and this joins the themes that share one art into
 * one indexed picture, an index a pixel standing for the run of colours that pixel takes across them. Each
 * theme then has a colour list, its colour for each index. A Klingon or Romulan frame has a second set
 * drawn without the mesh behind its clock.
 *
 *   resources/masks/<watch>/frames/<frame>-<art>.png   one indexed picture an art, entry N the grey N
 *   resources/masks/<watch>/frames.json                each frame's layer and colour list in each theme
 *
 * An art is named by the first theme that draws it, so `starfleet-stardate-0.png` is the art Classic draws
 * and every theme that shares it. The frame render spec draws every frame again and checks these still paint
 * it pixel for pixel.
 */
import { execFileSync } from 'node:child_process';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import zlib from 'node:zlib';
import * as prettier from 'prettier';
import { buildFrameTool } from '../frame-render/pack-frames.ts';
import { maskPng } from '../../paf/plugins/thumbnails/masks/mask-file.ts';
import type { Watch } from '../../src/settings-app/models/settings-data.models.ts';

/** The face's root, two folders up from this file. */
const ROOT = path.resolve(import.meta.dirname, '../..');

/** How many themes each frame is drawn in. */
export const FRAME_THEMES = 15;

/** Where each watch's masks and frame layers are kept, from the face's root. */
export function masksDir(watch: Watch): string {
  return path.join(ROOT, 'resources', 'masks', watch);
}

/** One frame as the host drew it: each theme's art and pixels. */
export type DrawnFrame = {
  name: string;
  width: number;
  height: number;
  /** For each theme, the first theme that draws the same art. */
  arts: number[];
  /** For each theme, every pixel as a 6 bit colour. */
  pixels: Uint8Array[];
};

/**
 * The first pixel the round screen shows on each row, from the top. Each row is the same either side of the
 * middle, so its last is 259 less this. The frame tables draw out to the square's corners, and the watch
 * leaves out what falls past the round screen's edge, so the frame under a picture does too.
 *
 * The rows were measured off every gabbro mask shot, as the furthest pixel any of them lit. They come out the
 * same left to right and top to bottom, as the screen is, which says no row's edge went unlit in every shot.
 */
const ROUND_LEFT: number[] = JSON.parse(fs.readFileSync(path.join(import.meta.dirname, 'round-screen.json'), 'utf8')).left;

/** Blacks out every pixel of a round frame past the screen's edge. */
function clipRound(frame: DrawnFrame): DrawnFrame {
  for (const pixels of frame.pixels) {
    for (let y = 0; y < frame.height; y++) {
      for (let x = 0; x < frame.width; x++) {
        if (x < ROUND_LEFT[y] || x > frame.width - 1 - ROUND_LEFT[y]) {
          pixels[y * frame.width + x] = 0;
        }
      }
    }
  }

  return frame;
}

/**
 * Builds frame-layers.c and draws every frame of one watch in every theme, as the screen shows it.
 *
 * @param watch The watch, whose screen size and tables the tool is built with.
 * @return Every frame, in the order the tool prints them.
 */
export function drawFrames(watch: Watch): DrawnFrame[] {
  const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'frame-layers-'));

  try {
    const tool = path.join(dir, 'frame-layers');

    buildFrameTool('tools/masks/frame-layers.c', watch === 'gabbro', tool);

    const frames = readFrames(execFileSync(tool, { cwd: ROOT, stdio: ['ignore', 'pipe', 'inherit'], maxBuffer: 1 << 28 }));

    return watch === 'gabbro' ? frames.map(clipRound) : frames;
  } finally {
    fs.rmSync(dir, { recursive: true, force: true });
  }
}

/** Reads one line of the tool's output from a place in it, giving the line and where the next thing starts. */
function readLine(out: Buffer, at: number): [string, number] {
  const end = out.indexOf(0x0a, at);

  if (end < 0) {
    throw new Error('frame-layers stopped partway through a line');
  }

  return [out.toString('ascii', at, end), end + 1];
}

/** Reads what frame-layers.c prints back into frames. */
function readFrames(out: Buffer): DrawnFrame[] {
  const frames: DrawnFrame[] = [];
  let at = 0;

  while (at < out.length) {
    const [head, next] = readLine(out, at);
    const [, name, width, height] = /^frame (\S+) (\d+) (\d+)$/.exec(head) ?? [];

    if (!name) {
      throw new Error(`frame-layers printed "${head}" where a frame should start`);
    }

    const frame: DrawnFrame = { name, width: Number(width), height: Number(height), arts: [], pixels: [] };
    const size = frame.width * frame.height;

    at = next;

    for (let theme = 0; theme < FRAME_THEMES; theme++) {
      const [line, after] = readLine(out, at);
      const [, number, art] = /^theme (\d+) (\d+)$/.exec(line) ?? [];

      if (Number(number) !== theme) {
        throw new Error(`frame-layers printed "${line}" for theme ${theme} of ${name}`);
      }

      frame.arts.push(Number(art));
      frame.pixels.push(new Uint8Array(out.subarray(after, after + size)));
      at = after + size;
    }

    frames.push(frame);
  }

  return frames;
}

/** One frame's layer and colour list in one theme, as frames.json keeps it. */
export type FrameTheme = { layer: string; colours: number[] };

/** frames.json: each frame's layer and colour list in each theme, by theme number. */
export type FrameIndex = Record<string, FrameTheme[]>;

/** One frame layer's picture, its pixels as indices. */
export type FrameLayer = { file: string; width: number; height: number; indices: Uint8Array };

/** The layers and the index for every frame of one watch. */
export type FrameLayers = { layers: FrameLayer[]; index: FrameIndex };

/**
 * Joins each frame's themes into a layer for each art they draw.
 *
 * A frame drawn without its mesh that comes out the same as the frame with it, in every theme, is left out,
 * since nothing would tell the two apart.
 *
 * @param frames Every frame of one watch, as drawFrames gives them.
 * @return Each layer and the index.
 */
export function joinLayers(frames: DrawnFrame[]): FrameLayers {
  const layers: FrameLayer[] = [];
  const index: FrameIndex = {};
  const byName = new Map(frames.map((frame) => [frame.name, frame]));

  for (const frame of frames) {
    const meshed = frame.name.endsWith('-no-mesh') ? byName.get(frame.name.slice(0, -'-no-mesh'.length)) : undefined;

    if (meshed && meshed.pixels.every((pixels, theme) => Buffer.from(pixels).equals(frame.pixels[theme]))) {
      continue;
    }

    const themes: FrameTheme[] = [];

    for (const art of [...new Set(frame.arts)]) {
      const members = frame.arts.flatMap((each, theme) => (each === art ? [theme] : []));
      const tuples = new Map<string, number>();
      const indices = new Uint8Array(frame.width * frame.height);

      for (let pixel = 0; pixel < indices.length; pixel++) {
        const key = members.map((theme) => frame.pixels[theme][pixel]).join(',');
        let found = tuples.get(key);

        if (found === undefined) {
          found = tuples.size;
          tuples.set(key, found);
        }

        indices[pixel] = found;
      }

      if (tuples.size > 256) {
        throw new Error(`${frame.name} art ${art} needs ${tuples.size} colour runs, more than a layer holds`);
      }

      const file = `${frame.name}-${art}.png`;
      const runs = [...tuples.keys()].map((key) => key.split(',').map(Number));

      layers.push({ file, width: frame.width, height: frame.height, indices });
      members.forEach((theme, member) => {
        themes[theme] = { layer: file, colours: runs.map((run) => run[member]) };
      });
    }

    index[frame.name] = themes;
  }

  return { layers, index };
}

/**
 * A layer's picture file, the way a mask is kept, entry N the grey N.
 *
 * @param layer The layer.
 * @return The PNG's bytes.
 */
export function layerPng(layer: FrameLayer): Buffer {
  const count = Math.max(...layer.indices) + 1;

  return maskPng({ width: layer.width, height: layer.height, indices: layer.indices, formulas: Array.from({ length: count }, (_unused, at) => String(at)) });
}

/**
 * frames.json's text, laid out the way the unit's format check wants it.
 *
 * @param index The index.
 * @return The file's text.
 */
export async function frameIndexText(index: FrameIndex): Promise<string> {
  const options = JSON.parse(fs.readFileSync(path.join(ROOT, 'paf/plugins/code-style/prettier.config.json'), 'utf8'));

  return prettier.format(JSON.stringify(index), { ...options, parser: 'json' });
}

/**
 * Writes one watch's frame layers and frames.json, clearing out any layer no frame draws any more.
 *
 * @param watch The watch.
 * @param layers Its layers and index.
 */
export async function writeFrameLayers(watch: Watch, layers: FrameLayers): Promise<void> {
  const dir = path.join(masksDir(watch), 'frames');

  fs.rmSync(dir, { recursive: true, force: true });
  fs.mkdirSync(dir, { recursive: true });

  for (const layer of layers.layers) {
    fs.writeFileSync(path.join(dir, layer.file), layerPng(layer));
  }

  fs.writeFileSync(path.join(masksDir(watch), 'frames.json'), await frameIndexText(layers.index));
}

/**
 * Reads a mask-style palette PNG's indices back, as maskPng writes it with every row unfiltered.
 *
 * @param file The PNG.
 * @return Its size and each pixel's index.
 */
export function readIndexedPng(file: string): FrameLayer {
  const data = fs.readFileSync(file);
  const width = data.readUInt32BE(16);
  const height = data.readUInt32BE(20);
  const depth = data[24];
  const parts: Buffer[] = [];

  for (let at = 8; at < data.length; ) {
    const length = data.readUInt32BE(at);

    if (data.toString('ascii', at + 4, at + 8) === 'IDAT') {
      parts.push(data.subarray(at + 8, at + 8 + length));
    }

    at += 12 + length;
  }

  // maskPng writes every row with no filter, so each row is its filter byte then its packed indices
  const raw = zlib.inflateSync(Buffer.concat(parts));
  const rowBytes = Math.ceil((width * depth) / 8);
  const indices = new Uint8Array(width * height);

  for (let y = 0; y < height; y++) {
    for (let x = 0; x < width; x++) {
      const byte = raw[y * (rowBytes + 1) + 1 + (depth === 8 ? x : x >> 1)];

      indices[y * width + x] = depth === 8 ? byte : x % 2 === 0 ? byte >> 4 : byte & 15;
    }
  }

  return { file: path.basename(file), width, height, indices };
}

/** One watch's committed frame layers, read once. */
const committed = new Map<Watch, { index: FrameIndex; layers: Map<string, FrameLayer> }>();

/**
 * One frame in one theme, from the committed layers, as one 6 bit colour a pixel.
 *
 * @param watch The watch.
 * @param frame The frame's name, such as `klingon-stardate-mirrored` or `romulan-tactical-no-mesh`.
 * @param theme The theme, 0 to 14.
 * @return The frame's pixels, row by row. A frame the layers do not hold throws.
 */
export function framePixels(watch: Watch, frame: string, theme: number): { width: number; height: number; pixels: Uint8Array } {
  let kept = committed.get(watch);

  if (!kept) {
    kept = { index: JSON.parse(fs.readFileSync(path.join(masksDir(watch), 'frames.json'), 'utf8')), layers: new Map() };
    committed.set(watch, kept);
  }

  const themes = kept.index[frame];

  if (!themes || !themes[theme]) {
    throw new Error(`the ${watch} frame layers have no ${frame} in theme ${theme}. Run npm run gen:masks`);
  }

  const { layer: file, colours } = themes[theme];
  let layer = kept.layers.get(file);

  if (!layer) {
    layer = readIndexedPng(path.join(masksDir(watch), 'frames', file));
    kept.layers.set(file, layer);
  }

  return { width: layer.width, height: layer.height, pixels: layer.indices.map((at) => colours[at]) };
}
