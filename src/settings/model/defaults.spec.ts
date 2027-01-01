/**
 * Specs for the look's defaults.
 *
 * The defaults are written as plain numbers so the phone's code needs no panel catalogue, which leaves
 * nothing but this to catch one drifting from the panel it names. A gauge default on the wrong panel
 * would open a fresh watch's Transporter on a reading it never showed.
 */

import { describe, test, expect } from 'vitest';
import { DEFAULT_CORE, DEFAULT_GAUGE_LEFT, DEFAULT_GAUGE_RIGHT, DEFAULT_SLOTS } from './defaults';
import { ID_EMPTY, ID_HEART, ID_SENSORS, ID_STEPS, ID_TALL_BATTERY, ID_TALL_STEP_GOAL } from './geometry';

describe('the look defaults', () => {
  /** The gauges and the core start on the panels settings_schema.c starts them on. */
  test('start the gauges and the core on the battery and the step goal', () => {
    const result = [DEFAULT_GAUGE_LEFT, DEFAULT_GAUGE_RIGHT, DEFAULT_CORE];

    expect(result).toEqual([ID_TALL_BATTERY, ID_TALL_STEP_GOAL, ID_TALL_BATTERY]);
  });

  /** The Stardate panels start as the watch draws a fresh install: the sensors block, then heart rate over steps. */
  test('start the Stardate panels on the sensors block, the heart rate, and the steps', () => {
    const result = DEFAULT_SLOTS;

    expect(result).toEqual([ID_SENSORS, ID_EMPTY, ID_HEART, ID_STEPS]);
  });
});
