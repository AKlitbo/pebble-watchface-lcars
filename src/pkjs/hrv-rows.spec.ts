/**
 * Specs for the HRV settings rows.
 *
 * The page sends each pick as its place in a list and the watch looks the number up in a table of its own.
 * Both sides build without the other, so a list changed on one side alone would have the watch measure by a
 * limit the wearer never picked.
 */

import { readFileSync } from 'node:fs';
import { describe, test, expect } from 'vitest';
import config from './config';
import { HRV_SETTLE, HRV_STILL, HRV_WALK } from './hrv-rows';
import { listHolding } from '../../paf/ts/clay/rows';

/** One of the watch's tables, read out of settings_schema.c. */
function watchTable(name: string): number[] {
  const source = readFileSync(new URL('../c/settings_schema.c', import.meta.url), 'utf8');
  const body = source.match(new RegExp(name + '\\[\\] = \\{([^}]*)\\}'));

  return body ? body[1].split(',').map(Number) : [];
}

describe('the HRV settings', () => {
  /** A limit moved or added on one side only would shift every pick after it to another number. */
  test.each([
    ['s_hrv_still_mg', HRV_STILL],
    ['s_hrv_walk_steps', HRV_WALK],
    ['s_hrv_settle_gaps', HRV_SETTLE],
  ])('offers the same numbers as %s on the watch', (name, list) => {
    const result = watchTable(name);

    expect(result).toEqual(list);
  });

  /** Placed one row off, the Goal Alerts subheading would end up over the HRV settings. */
  test('sit in Health right ahead of the Goal Alerts subheading', () => {
    const health = listHolding(config, (item) => item.messageKey === 'HEALTH_GOAL_VIBE') || [];
    const from = health.findIndex((item) => item.id === 'hrv-heading');

    const result = health.slice(from, from + 7).map((item) => item.messageKey || item.defaultValue);

    expect(result).toEqual(['Heart Rate Variability', 'HEALTH_HRV_COUNT', 'HEALTH_HRV_STILL', 'HEALTH_HRV_WALK', 'HEALTH_HRV_SETTLE', 'Goal Alerts', 'HEALTH_GOAL_VIBE']);
  });
});
