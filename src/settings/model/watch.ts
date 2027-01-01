/**
 * What the builder does differently for the watch the page was opened from: whether its sketch is round,
 * and the heart rate and HRV panels on a watch with no heart rate sensor.
 *
 * The Pebble Round 2 has no sensor, so its palette leaves those panels out and each pick of
 * one shows as another panel of the same shape. ops_on_this_watch in src/c/ops/ops.c makes the same
 * swaps on the watch, so the builder never shows a different face from the one on the wrist.
 */

import { HEART_STAND_INS } from './geometry';

/**
 * Whether a watch is round, so the sketch takes a rail down each side with its corners cut.
 *
 * @param platform The watch's platform, such as emery, or empty when it is not known.
 * @return True on gabbro, the Pebble Round 2.
 */
export function isRound(platform: string): boolean {
  return platform === 'gabbro';
}

/**
 * Whether a watch has a heart rate sensor. One the page does not know is taken to have it, so a
 * wearer's heart rate panels are never swapped on a guess.
 *
 * @param platform The watch's platform, such as emery, or empty when it is not known.
 * @return False on gabbro, the Pebble Round 2.
 */
export function hasHeartSensor(platform: string): boolean {
  return platform !== 'gabbro';
}

/** Whether a panel reads the heart rate sensor, for the rate or for HRV. */
export function needsHeartSensor(id: number): boolean {
  return HEART_STAND_INS.some(function (pair) { return pair[0] === id; });
}

/**
 * The panel a watch with no sensor shows for a pick: a stand-in for a heart rate panel, and any other
 * pick as it is.
 *
 * Only the drawing asks. The phone keeps one set of settings for every watch it is paired with, so the
 * saved pick stays a heart rate panel for a watch that has the sensor.
 *
 * @param id The pick.
 * @return The catalogue id to show.
 */
export function standInFor(id: number): number {
  const pair = HEART_STAND_INS.filter(function (candidate) { return candidate[0] === id; })[0];

  return pair ? pair[1] : id;
}
