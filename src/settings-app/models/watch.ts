/**
 * What the builder does differently for the watch the page was opened from: whether its sketch is round,
 * and the heart rate and HRV panels on a watch with no heart rate sensor.
 *
 * The Pebble Round 2 has no sensor, so its palette leaves those panels out and each pick of
 * one shows as another panel of the same shape. ops_on_this_watch in src/c/ops/ops.c makes the same
 * swaps on the watch, so the builder never shows a different face from the one on the wrist.
 */

import { HEART_STAND_INS, LAYOUT_KLINGON_ORBIT, LAYOUT_KLINGON_STARDATE, LAYOUT_ORBIT, LAYOUT_ROMULAN_ORBIT, LAYOUT_ROMULAN_STARDATE, LAYOUT_STARDATE } from './geometry';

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
 * The watch whose pictures a platform shows: the round one's on gabbro, and the square one's on every other.
 *
 * @param platform The watch's platform.
 * @return `emery` or `gabbro`.
 */
export function pictureWatch(platform: string): 'emery' | 'gabbro' {
  return isRound(platform) ? 'gabbro' : 'emery';
}

// a square watch has no Orbit and draws an Orbit look as its frame style's Stardate
const SQUARE_ORBITS: Record<number, number> = {
  [LAYOUT_ORBIT]: LAYOUT_STARDATE,
  [LAYOUT_KLINGON_ORBIT]: LAYOUT_KLINGON_STARDATE,
  [LAYOUT_ROMULAN_ORBIT]: LAYOUT_ROMULAN_STARDATE,
};

/**
 * The layout a watch draws for a look's layout. The phone keeps one set of settings for both watches, so a
 * setup on Orbit opened from a square watch shows its frame style's Stardate there.
 *
 * @param layout The layout, 0 to 14, without its mirror.
 * @param platform The watch's platform.
 * @return The layout the watch draws.
 */
export function drawnLayout(layout: number, platform: string): number {
  return isRound(platform) ? layout : (SQUARE_ORBITS[layout] ?? layout);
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
