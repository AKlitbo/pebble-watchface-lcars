/**
 * Specs for where each row of the folded page is drawn.
 *
 * The settings app draws config.ts's rows across four places: the Settings page, the Look page's Rail, the
 * Setups sheet, and the Build and Look pages for the keys the model writes. A row in none of them can never
 * be changed, and a row in two shows twice with one value. Both happen without a word, since every page
 * still draws, so the split is pinned against the real page on both watches.
 */

import { describe, expect, test } from 'vitest';
import config from '../pkjs/config';
import { readPage } from '../../paf/plugins/settings/app/rows/page';
import { checkPageKeys } from '../../paf/plugins/settings/app/testing/page-keys';
import { RAIL_KEYS } from './pages/look/rail';
import { MODEL_KEYS } from './services/model';
import { KEPT_TYPES, settingsSections } from './app.sections';
import { setupRows } from '../../paf/plugins/settings/app/library/setups';
import { inSettingsOrder } from '../../paf/plugins/settings/app/rows/settings-page/settings-order';

/** Every keyed row on one watch's page, by where the app draws it. */
function drawnIn(platform: string): Record<string, string[]> {
  const page = readPage(config, platform, KEPT_TYPES);
  const keysOf = (rows: { key?: string }[]) => rows.map((row) => row.key).filter((key): key is string => key !== undefined);
  const setups = setupRows(page.sections);

  return {
    settings: keysOf(settingsSections(page.sections).flatMap((section) => section.rows)),
    rail: keysOf(page.sections.flatMap((section) => section.rows)).filter((key) => RAIL_KEYS.includes(key)),
    setups: setups ? keysOf(setups.rows) : [],
    model: keysOf(page.sections.flatMap((section) => section.rows)).filter((key) => MODEL_KEYS.includes(key)),
  };
}

describe('the folded page', () => {
  /** A row nobody draws or writes can never be changed, and a backup has no group to carry it in. */
  test.each(['emery', 'gabbro'])('gives every row an owner on %s', (platform) => {
    const result = checkPageKeys(config, platform, { keptTypes: KEPT_TYPES, keys: MODEL_KEYS });

    expect(result).toEqual([]);
  });

  /** A row drawn on two pages shows the same value twice, and the Settings page would offer keys the model writes over. */
  test.each(['emery', 'gabbro'])('draws each row in one place on %s', (platform) => {
    const drawn = drawnIn(platform);
    const all = [...drawn.settings, ...drawn.rail, ...drawn.setups, ...drawn.model];

    const result = all.filter((key, index) => all.indexOf(key) !== index);

    expect(result).toEqual([]);
  });
});

describe('settingsSections', () => {
  /**
   * The Settings page sorts the sections it is handed, and LCARS's land in Gridlock's order, so a wearer who knows
   * Gridlock finds each section where they look. Bluetooth sat right after Stocks, and Weather Location above the
   * Weather it serves.
   */
  test.each(['emery', 'gabbro'])('draws the sections in Gridlock\'s order on %s', (platform) => {
    const shown = settingsSections(readPage(config, platform, KEPT_TYPES).sections);

    const result = inSettingsOrder(shown).map((section) => section.id);

    expect(result).toEqual(['clock', 'weather', 'weather-location', 'calendar', 'stocks', 'health', 'animations', 'bluetooth']);
  });

  /** The crypto mark under the stocks line has no words, and a page read in a browser drew it as an empty row under the plugin button. */
  test('leaves out a text row with no words', () => {
    const shown = settingsSections(readPage(config, 'emery', KEPT_TYPES).sections);

    const result = shown.flatMap((section) => section.rows).filter((row) => row.type === 'text' && !row.value);

    expect(result).toEqual([]);
  });
});
