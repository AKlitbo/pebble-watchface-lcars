/**
 * Specs for the Settings page's row rules, and the HRV rows' place on it.
 *
 * Worth pinning are the HRV rows showing on a watch with a heart rate sensor and staying off one without, the
 * Distance Unit opening on the Steps panel's unit in a browser as it does on the phone, and the Weather
 * section reading as Gridlock's.
 */

import { describe, expect, test } from 'vitest';
import config from '../pkjs/config';
import { readPage } from '../../paf/plugins/settings/app/rows/page';
import type { Section } from '../../paf/plugins/settings/app/rows/page';
import { KEPT_TYPES, settingsSections } from './app.sections';
import { withDistanceUnit } from './app.rules';

/** The four HRV rows' keys. */
const HRV_KEYS = ['HEALTH_HRV_COUNT', 'HEALTH_HRV_STILL', 'HEALTH_HRV_WALK', 'HEALTH_HRV_SETTLE'];

/** The Settings page's sections on a watch, as the phone folds the face's page. */
function sections(platform = 'emery'): Section[] {
  return settingsSections(readPage(config, platform, KEPT_TYPES).sections);
}

/** The Health section's row keys and headings, by what a wearer reads on each. */
function health(shown: Section[]): string[] {
  const section = shown.find((each) => each.id === 'health');

  return section ? section.rows.map((row) => row.key || String(row.value)) : [];
}

describe('the HRV rows', () => {
  /** The HRV Tuning panel reads these settings, so they have to be in reach on any watch with a heart rate sensor. */
  test('shows the HRV rows on a watch with a heart rate sensor', () => {
    const result = health(sections('emery'));

    expect(result).toEqual(expect.arrayContaining(['Heart Rate Variability', ...HRV_KEYS]));
  });

  /** The Pebble Round 2 has no heart rate sensor, so the rows would change nothing on the wrist. */
  test('leaves the HRV rows and their subheading off a round watch', () => {
    const result = health(sections('gabbro'));

    expect(result.filter((entry) => entry === 'Heart Rate Variability' || HRV_KEYS.includes(entry))).toEqual([]);
  });
});

describe('withDistanceUnit', () => {
  /** A face's page in a browser has no distance-unit feature, so a wearer on miles saw kilometres on the Distance Goal Bar. */
  test('opens an unsaved Distance Unit on miles for a Steps panel showing miles', () => {
    const opened = { page: config, values: { HEALTH_STEPS_MODE: '1' }, platform: 'emery' };

    const result = readPage(withDistanceUnit(opened).page, 'emery').defaults.HEALTH_DISTANCE_UNIT;

    expect(result).toBe(1);
  });

  /** The face's own page is handed over on every open in a browser, so a change to it would follow into the next one. */
  test('leaves the face\'s own page as it was', () => {
    const opened = { page: config, values: { HEALTH_STEPS_MODE: '1' }, platform: 'emery' };

    withDistanceUnit(opened);

    const result = readPage(config, 'emery', KEPT_TYPES).defaults.HEALTH_DISTANCE_UNIT;

    expect(result).toBe(0);
  });
});

describe('the Weather section', () => {
  /** Gridlock opens Weather on its Data Source with the help under it, so LCARS's units first read as a different page. */
  test('opens the section on the Data Source', () => {
    const weather = sections().find((section) => section.id === 'weather');

    const result = weather ? weather.rows.filter((row) => row.type !== 'heading').map((row) => row.key || row.type) : [];

    expect(result).toEqual(['WEATHER_PROVIDER', 'WEATHER_TEMPERATURE_UNIT', 'WEATHER_WIND_UNIT']);
  });
});
