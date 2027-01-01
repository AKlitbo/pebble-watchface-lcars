/**
 * Writes what the mask shoot and the settings page's masks are built from.
 *
 *   resources/masks/<watch>/frames/ and frames.json   each watch's frame layers, as frame-layers.ts explains
 *   src/c/dev/mask_probes.g.h                          the probe colours the dev build paints, from
 *                                                      src/data/mask-probes.json
 *   the mask walks in paf.dev.config.json              one walk for each watch's watch pictures, one for
 *                                                      each style's panels, and one for the watch pictures
 *                                                      in the extra themes, as plan.ts lays them out
 *
 * Run it through npm run gen:masks after changing a frame, theme.c, the palettes, or the panel catalogue. A
 * spec makes everything again and checks the committed files match. The walks pin the clock, the date, and
 * the readings, and every step sets every setting it shows, so a walk draws the same screens on every run.
 */
import fs from 'node:fs';
import path from 'node:path';
import * as prettier from 'prettier';
import type { Watch } from '../../src/settings-app/models/settings-data.models.ts';
import { drawFrames, joinLayers, writeFrameLayers } from './frame-layers.ts';
import { walks, type Walk } from './plan.ts';
import { PROBES_H, PROBES_JSON, readPalettes, renderHeader } from './probes.ts';

/** The face's root, two folders up from this file. */
const ROOT = path.resolve(import.meta.dirname, '../..');

/** The dev harness file the walks go in. */
export const DEV_CONFIG = path.join(ROOT, 'paf.dev.config.json');

/** The watches the face is built for. */
const WATCHES: Watch[] = ['emery', 'gabbro'];

/** The pinned clock and date every mask walk shows. */
const CLOCK = '14:25';
const DATE = '2026-10-28';

/**
 * The readings every mask walk pins over the top of the file's, so every panel has something to show: the
 * weather with its hourly and daily boards, the watch and phone batteries, the link, and the watchlists.
 */
const STORES = {
  weather: {
    temp: 18,
    cond: 'CLEAR',
    humidity: 41,
    windKmh: 12,
    windDir: 'NW',
    sunrise: '06:31',
    sunset: '19:42',
    uv: 5,
    tempMax: 24,
    tempMin: 12,
    precipChance: 40,
    feelsLike: 16,
    pressure: 1016,
    dewPoint: 9,
    hourly: {
      from: 16,
      every: 1,
      columns: [['PCLDY', 18], ['CLDY', 17], ['SHWR', 15], ['RAIN', 14], ['RAIN_NIGHT', 12], ['CLDY_NIGHT', 11], ['PCLDY_NIGHT', 10], ['CLEAR_NIGHT', 9]],
    },
    daily: {
      from: 'wed',
      columns: [['SHWR', 18, 9], ['CLEAR', 21, 8], ['PCLDY', 16, 7], ['SNOW', 2, -6], ['STRM', 19, 12], ['FOGGY', 11, 4], ['CLDY', 13, 5]],
    },
  },
  system: { battery: 80, charging: false, bluetooth: true },
  phone: { battery: 84 },
  stocks: [
    { symbol: 'AAPL', price: 187.42, change: 1.25 },
    { symbol: 'NVDA', price: 1180.5, change: -3.4 },
    { symbol: 'TSLA', price: 251.3, change: 0 },
    { symbol: 'BRK.A', price: 612345.67, change: 0.82 },
  ],
  crypto: [
    { symbol: 'BTC', price: 98123.45, change: 2.1 },
    { symbol: 'SHIB', price: 0.00001234, change: -1.5 },
    { symbol: 'ETH', price: 3456.78, change: -1.2 },
    { symbol: 'DOGE', price: 0.51234567, change: 4.2 },
  ],
};

/**
 * One mask walk as paf.dev.config.json lays it out: each screen a step, shown once in each look.
 *
 * @param walk The walk.
 * @return Its entry.
 */
export function walkEntry(walk: Walk): Record<string, unknown> {
  return {
    clock: CLOCK,
    date: DATE,
    stores: STORES,
    each: { APPEARANCE_THEME: walk.themes },
    steps: walk.screens.map((screen) => ({ layout: walk.layout, settings: screen.settings })),
  };
}

/**
 * paf.dev.config.json with every mask walk written in, the rest of it as it was.
 *
 * @param text The file's text now.
 * @return The file's text with the walks.
 */
export async function withWalks(text: string): Promise<string> {
  const config = JSON.parse(text);

  for (const watch of WATCHES) {
    for (const walk of walks(watch)) {
      config.walks[walk.name] = walkEntry(walk);
    }
  }

  const options = JSON.parse(fs.readFileSync(path.join(ROOT, 'paf/plugins/code-style/prettier.config.json'), 'utf8'));

  return prettier.format(JSON.stringify(config, null, 2), { ...options, parser: 'json' });
}

/** Writes the frame layers, the header, and the walks. */
async function main(): Promise<void> {
  for (const watch of WATCHES) {
    await writeFrameLayers(watch, joinLayers(drawFrames(watch)));
    console.log(`Wrote the ${watch} frame layers`);
  }

  if (fs.existsSync(PROBES_JSON)) {
    fs.writeFileSync(PROBES_H, renderHeader(readPalettes()));
    console.log(`Wrote ${path.relative(ROOT, PROBES_H)}`);
  } else {
    console.log(`No ${path.relative(ROOT, PROBES_JSON)} yet. Run paf tool lcars-stardate masks --search, then this again`);
  }

  fs.writeFileSync(DEV_CONFIG, await withWalks(fs.readFileSync(DEV_CONFIG, 'utf8')));
  console.log(`Wrote the mask walks into ${path.relative(ROOT, DEV_CONFIG)}`);
}

// every Node the face's engines allow has import.meta.main
if (import.meta.main) {
  main().catch((error: Error) => {
    console.error(error.message);
    process.exit(1);
  });
}
