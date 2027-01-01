/**
 * Specs for the settings data generator.
 *
 * The colour table and the settings data are both committed, so the stale checks make them again and
 * compare, which stops a change to theme.c or the theme previews reaching the watch while the page still paints
 * the old colours. Past those, what is worth pinning is that a colour lookup the table cannot call is refused
 * rather than left out, and that a colour byte reads back as the SDK's colour.
 *
 * The colour table builds theme.c with the computer's C compiler, so these run on Linux and in CI, as the frame
 * specs do.
 */
import fs from 'node:fs';
import { beforeAll, describe, expect, test } from 'vitest';
import { readManifest } from '../../paf/plugins/thumbnails/embed-theme-previews.ts';
import { THEME_COLOURS } from '../../src/settings-app/data/theme-colours.g.ts';
import { COLOURS_FILE, DATA_FILE, generate, readPreviews } from './generate-settings-data.ts';
import type { Generated } from './generate-settings-data.ts';
import { readThemeHeader, rgbOf } from './theme-colours.ts';

/** Long enough for a slow machine to compile theme.c, which takes a few seconds. */
const BUILD_TIMEOUT_MS = 60000;

describe('stale check', () => {
  let generated: Generated;

  beforeAll(async () => {
    generated = await generate();
  }, BUILD_TIMEOUT_MS);

  /** A theme.c edit without gen:settings-data would leave the page painting the colours from before it. */
  test('theme-colours.g.ts is not stale', () => {
    const result = generated.colours;

    expect(result).toBe(fs.readFileSync(COLOURS_FILE, 'utf8'));
  });

  /** A theme preview added or renamed without the gen would leave the page asking for a picture by its old name. */
  test('settings-data.g.ts is not stale', () => {
    const result = generated.data;

    expect(result).toBe(fs.readFileSync(DATA_FILE, 'utf8'));
  });
});

describe('the colour table', () => {
  /** A shim header whose colours drifted from the SDK's would paint every page colour wrong. Classic's labels are Chrome Yellow. */
  test('reads Classic\'s label colour back as the SDK\'s Chrome Yellow', () => {
    const result = THEME_COLOURS[0].theme.label_color;

    expect(result).toBe(0xffaa00);
  });
});

describe('readThemeHeader', () => {
  /** A lookup the printer skipped would leave its role out of the table, and the page would paint it in another role's colour. */
  test('refuses a colour lookup it cannot call', () => {
    const header = 'GColor rail_for_theme(uint8_t theme, bool night);\n';

    const result = () => readThemeHeader(header);

    expect(result).toThrow(/rail_for_theme/);
  });
});

describe('rgbOf', () => {
  /** Each two bit channel stands for a quarter step, so a wrong shift would swap red and blue on every painted picture. */
  test('reads a GColor8 byte as its 0xRRGGBB colour', () => {
    const result = [0b11000000, 0b11110000, 0b11000011, 0b11111001].map(rgbOf);

    expect(result).toEqual([0x000000, 0xff0000, 0x0000ff, 0xffaa55]);
  });
});

describe('readPreviews', () => {
  /** The theme picker's maps, cut to two themes: Stardate on both watches and Orbit on the round one only. */
  const manifest = {
    mapsByKey: {
      'layout-theme': {
        keys: { 0: 'stardate' },
        previews: {
          0: { emery: 'p/{key}/classic.png', gabbro: 'r/{key}/classic.png' },
          1: { emery: 'p/{key}/lower-decks.png', gabbro: 'r/{key}/lower-decks.png' },
        },
      },
      'orbit-theme': {
        keys: { 24: 'orbit' },
        previews: {
          0: { emery: 'r/blank.png', gabbro: 'r/{key}/classic.png' },
          1: { emery: 'r/blank.png', gabbro: 'r/{key}/lower-decks.png' },
        },
      },
    },
  };
  const maps = readManifest(JSON.stringify(manifest), 'theme-previews.json');

  /** Emery's Orbit template is one blank picture, which the page would otherwise offer as a folder of previews. */
  test('gives emery no Orbit folder', () => {
    const result = readPreviews(maps, 2).folders;

    expect([result.emery[0], result.emery[12], result.gabbro[12]]).toEqual(['p/stardate', null, 'r/orbit']);
  });
});
