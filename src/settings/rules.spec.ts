/**
 * Specs for the Settings page's row rules.
 *
 * Each reads more than its own row, so a page that draws the rows as they come gets it wrong without a word.
 * Worth pinning are the HRV rows following the looks the watch wears rather than the setup open in the
 * builder, staying off a watch with no sensor, the Distance Unit opening on the Steps Readout's unit in a
 * browser as it does on the phone, and the Weather section reading as Gridlock's.
 */

import { describe, expect, test } from 'vitest';
import config from '../pkjs/config';
import { findRow } from '../../paf/ts/clay/rows';
import { readPage } from '../../paf/plugins/settings/app/rows/page';
import type { Section } from '../../paf/plugins/settings/app/rows/page';
import { applyChange } from './model/apply';
import { convert } from './model/convert';
import type { LcarsFace } from './model/doc';
import { ID_HRV } from './model/geometry';
import { loadExport } from './testing/fixtures';
import { KEPT_TYPES, settingsSections } from './sections';
import { HRV_KEYS, WEATHER_SOURCES, withDistanceUnit, withHrvRule } from './rules';

/** The Settings page's sections on a watch, as the phone folds the face's page. */
function sections(platform = 'emery'): Section[] {
  return settingsSections(readPage(config, platform, KEPT_TYPES).sections);
}

/** The Health section's row keys and headings, by what a wearer reads on each. */
function health(shown: Section[]): string[] {
  const section = shown.find((each) => each.id === 'health');

  return section ? section.rows.map((row) => row.key || String(row.value)) : [];
}

/** A fresh install's part, whose Day setup is Stardate with no HRV panel. */
function fresh(): LcarsFace {
  return convert(loadExport('synthetic-fresh-install')).face;
}

/** A fresh part with an HRV panel placed on one setup, and that setup given a job or none. */
function withHrvOn(setup: number, role: 'night' | 'quiet' | null): LcarsFace {
  let face = fresh();

  if (setup !== face.day) {
    face = applyChange(face, { type: 'copySetup', setup, from: face.day }).face;
  }

  face = applyChange(face, { type: 'place', setup, id: ID_HRV, cell: 2 }).face;

  return role ? applyChange(face, { type: 'role', role, setup }).face : face;
}

describe('withHrvRule', () => {
  /** An HRV panel on the Night setup is sampled at night, so its settings have to be in reach by day too. */
  test('shows the HRV rows while the Night setup holds an HRV panel', () => {
    const face = withHrvOn(1, 'night');

    const result = health(withHrvRule(sections(), face, 'emery'));

    expect(result).toEqual(expect.arrayContaining(['Heart Rate Variability', ...HRV_KEYS]));
  });

  /**
   * A setup with no job never reaches the watch, so an HRV panel there takes no readings. Showing the rows
   * for it, as for the setup open in the builder, offers settings that change nothing on the wrist.
   */
  test('hides the HRV rows and their subheading while only a setup with no job holds an HRV panel', () => {
    const face = withHrvOn(1, null);

    const result = health(withHrvRule(sections(), face, 'emery'));

    expect(result.filter((entry) => entry === 'Heart Rate Variability' || HRV_KEYS.includes(entry))).toEqual([]);
  });

  /** The Pebble Round 2 has no heart rate sensor, so it never takes a reading whatever the setups hold. */
  test('hides the HRV rows on a round watch with an HRV panel on the Day setup', () => {
    const face = withHrvOn(fresh().day, null);

    const result = health(withHrvRule(sections('gabbro'), face, 'gabbro'));

    expect(result.filter((entry) => HRV_KEYS.includes(entry))).toEqual([]);
  });

  /** The Goal Alerts subheading sits under the HRV rows, so taking the wrong heading would leave Goal Alerts headless. */
  test('keeps the Goal Alerts subheading while the HRV rows are hidden', () => {
    const face = fresh();

    const result = health(withHrvRule(sections(), face, 'emery'));

    expect(result).toContain('Goal Alerts');
  });
});

describe('withDistanceUnit', () => {
  /** A face's page in a browser has no distance-unit feature, so a wearer on miles saw kilometres on the Distance Goal Bar. */
  test('opens an unsaved Distance Unit on miles for a Steps Readout on miles', () => {
    const opened = { page: config, values: { HEALTH_STEPS_MODE: '1' }, platform: 'emery' };

    const result = readPage(withDistanceUnit(opened).page, 'emery').defaults.HEALTH_DISTANCE_UNIT;

    expect(result).toBe(1);
  });

  /** The face's own page is handed over on every open in a browser, so a change to it would follow into the next one. */
  test('leaves the face\'s own page as it was', () => {
    const opened = { page: config, values: { HEALTH_STEPS_MODE: '1' }, platform: 'emery' };

    withDistanceUnit(opened);

    const result = readPage(config, 'emery').defaults.HEALTH_DISTANCE_UNIT;

    expect(result).toBe(0);
  });
});

describe('the Weather section', () => {
  /**
   * The browser's page folds a select marked as a plugin source and as the Data Source both ways, so the
   * plugin choice showed twice, beside the two providers the phone drops for this face.
   */
  test('offers Open-Meteo alone on the face\'s own page, with no plugin source mark', () => {
    const found = findRow(config, (item) => item.messageKey === 'WEATHER_PROVIDER');

    const result = found ? { options: found.row.options, mark: found.row.pluginSource } : null;

    expect(result).toEqual({ options: WEATHER_SOURCES, mark: undefined });
  });

  /** Gridlock opens Weather on its Data Source with the help under it, so LCARS's units first read as a different page. */
  test('opens the section on the Data Source', () => {
    const weather = sections().find((section) => section.id === 'weather');

    const result = weather ? weather.rows.filter((row) => row.type !== 'heading').map((row) => row.key || row.type) : [];

    expect(result).toEqual(['WEATHER_PROVIDER', 'WEATHER_TEMPERATURE_UNIT', 'WEATHER_WIND_UNIT']);
  });
});
