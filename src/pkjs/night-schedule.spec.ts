/**
 * Specs for the night rows.
 *
 * The rows are static config, so the one thing worth pinning is that a time's label matches the slot
 * the watch stores. The watch multiplies the slot by 30, so a label off by one would start night half
 * an hour away from the time the wearer picked.
 */

import { test, expect } from 'vitest';
import { HALF_HOURS } from './night-schedule';

/** Slot 36 is 36 half hours from midnight, which the watch reads as 18:00. */
test('labels slot 36 as 18:00', () => {
  const result = HALF_HOURS.find((option) => option.value === 36);

  expect(result?.label).toBe('18:00');
});
