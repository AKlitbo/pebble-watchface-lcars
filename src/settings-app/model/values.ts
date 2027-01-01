/**
 * Reads the look's keys out of the settings the phone keeps, the way the watch reads them.
 *
 * The Clay page keeps a select as its text, such as "2", and a switch as a boolean. A value the
 * watch seeded back can arrive as a number, and an older save can still be wrapped as `{ value }`.
 * Each reader here takes every one of those forms, so a wearer moving from the Clay page opens on the
 * face their watch draws.
 *
 * A choice the watch cannot take reads as the key's default, which is what settings.c stores for a
 * choice out of range. Text that is not a number keeps whatever the watch held, which the phone
 * cannot know, so it reads as the default too.
 */

import { unwrap } from '../../../paf/plugins/settings/app/store/values';

export { unwrap } from '../../../paf/plugins/settings/app/store/values';
export type { SettingValue, Settings } from '../../../paf/plugins/settings/app/store/values';

/**
 * A choice key as the watch stores it: a whole number from 0 up to the count, or the default.
 *
 * @param values The settings the phone keeps.
 * @param key The key.
 * @param count How many choices the watch takes, so the highest is one less.
 * @param fallback The watch's default for the key.
 * @return The choice.
 */
export function readChoice(values: Record<string, unknown>, key: string, count: number, fallback: number): number {
  const value = unwrap(values[key]);
  const text = value === undefined || typeof value === 'boolean' ? '' : String(value).trim();

  if (!/^[0-9]+$/.test(text)) {
    return fallback;
  }

  const number = parseInt(text, 10);

  return number < count ? number : fallback;
}

/**
 * A switch as the watch stores it: on for true or 1, off for false or any other whole number, and the
 * default for anything else.
 *
 * @param values The settings the phone keeps.
 * @param key The key.
 * @param fallback The watch's default for the key.
 * @return Whether it is on.
 */
export function readSwitch(values: Record<string, unknown>, key: string, fallback: boolean): boolean {
  const value = unwrap(values[key]);
  const text = value === undefined ? '' : String(value).trim();

  if (text === 'true' || text === 'false') {
    return text === 'true';
  }

  return /^[0-9]+$/.test(text) ? parseInt(text, 10) === 1 : fallback;
}

/**
 * A text key as the phone keeps it, or the default for one it has nothing for.
 *
 * @param values The settings the phone keeps.
 * @param key The key.
 * @param fallback What a key never saved reads as.
 * @return The text.
 */
export function readText(values: Record<string, unknown>, key: string, fallback: string): string {
  const value = unwrap(values[key]);

  return value === undefined ? fallback : String(value);
}
