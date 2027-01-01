/**
 * Specs for the plugin warnings under the Build watch.
 *
 * A panel reading a plugin the phone lacks sits empty on the watch, so the warning is the wearer's only
 * hint. What is pinned is when one shows: a phone with plugins but none for the kind, a phone listing none,
 * a weather panel only while the weather comes from the plugin, and never when the page could not read the
 * phone's list.
 */

import { describe, expect, test } from 'vitest';
import type { PluginWarning } from '../../../../paf/ts/plugin-sources/warnings';
import type { PluginSummary } from '../../../../paf/ts/plugin-sources/types';
import { ID_EMPTY, ID_HUMIDITY, ID_STEPS } from '../../models/geometry';
import type { Look } from '../../services/setup-look';
import { buildWarnings } from './warnings';

/** The Stock readout's id, as readouts.ts lists it. */
const ID_STOCK = 89;

/** A Stardate look with the given panels. */
function lookWith(panels: number[]): Look {
  return { layout: 0, mirrored: false, theme: 0, labels: 0, gaugeLeft: 72, gaugeRight: 64, core: 72, panels };
}

/** A plugin that serves one category and item. */
function plugin(category: string, item: string): PluginSummary {
  return { uuid: category + '-' + item, name: category, sources: [{ category, items: [item] }] };
}

/** A warning without the plugin it suggests, which the suggestion specs pin on their own. */
function withoutSuggested(warning: PluginWarning): Omit<PluginWarning, 'suggested'> {
  return { state: warning.state, kind: warning.kind, panels: warning.panels };
}

describe('buildWarnings', () => {
  /** A stock panel on a phone with plugins but none serving stocks says what it needs. */
  test('warns for a stock panel with no stock plugin', () => {
    const result = buildWarnings(lookWith([ID_STOCK, ID_EMPTY, ID_STEPS, ID_EMPTY]), 'emery', [plugin('music', 'track')], {});

    expect(result.map(withoutSuggested)).toEqual([{ state: 'missing', kind: 'stocks', panels: ['Stock'] }]);
  });

  /** A phone that lists no plugins at all has them all turned off, so one warning covers every kind. */
  test('warns once for a phone listing no plugins', () => {
    const result = buildWarnings(lookWith([ID_STOCK, ID_EMPTY, ID_STEPS, ID_EMPTY]), 'emery', [], {});

    expect(result.map(withoutSuggested)).toEqual([{ state: 'off', kind: null, panels: ['Stock'] }]);
  });

  /** A plugin serving stocks fills the panel, so nothing warns. */
  test('stays quiet when a plugin serves the panel', () => {
    const result = buildWarnings(lookWith([ID_STOCK, ID_EMPTY, ID_STEPS, ID_EMPTY]), 'emery', [plugin('finance', 'stock')], {});

    expect(result).toEqual([]);
  });

  /** A page that never read the phone's list cannot know, so it never warns on a guess. */
  test('stays quiet when the plugin list was never read', () => {
    const result = buildWarnings(lookWith([ID_STOCK, ID_EMPTY, ID_STEPS, ID_EMPTY]), 'emery', null, {});

    expect(result).toEqual([]);
  });

  /** Weather comes from Open-Meteo unless the wearer picks the plugin, so a weather panel only warns then. */
  test('warns for a weather panel only while the weather comes from the plugin', () => {
    const look = lookWith([ID_HUMIDITY, ID_EMPTY, ID_STEPS, ID_EMPTY]);

    const result = [buildWarnings(look, 'emery', [plugin('music', 'track')], { WEATHER_PROVIDER: 'openmeteo' }).length, buildWarnings(look, 'emery', [plugin('music', 'track')], { WEATHER_PROVIDER: 'plugin' }).length];

    expect(result).toEqual([0, 1]);
  });
});

describe('the suggested plugins', () => {
  /**
   * The Clay page's warning ended by linking Stocks + Crypto for a stock panel. Left without the face's
   * suggestions, the warning named no plugin and the wearer had nothing to tap.
   */
  test('ends a stock panel\'s warning by suggesting Stocks + Crypto', () => {
    const result = buildWarnings(lookWith([ID_STOCK, ID_EMPTY, ID_STEPS, ID_EMPTY]), 'emery', [plugin('music', 'track')], {});

    expect((result[0].suggested || []).map((suggested) => suggested.name)).toEqual(['Stocks + Crypto']);
  });
});
