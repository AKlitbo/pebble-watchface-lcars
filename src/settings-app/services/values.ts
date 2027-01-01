/**
 * Reads the look's switches out of the settings the phone keeps, the way the watch reads them.
 *
 * The Clay page keeps a switch as a boolean. A value the watch seeded back can arrive as a number, and an
 * older save can still be wrapped as `{ value }`. The reader here takes every one of those forms, so a
 * wearer moving from the Clay page opens on the face their watch draws. The choices and the text keys read
 * through the settings plugin's `readChoice` and `readText`.
 */

import { unwrap } from '../../../paf/plugins/settings/app/store/values';

export type { SettingValue, Settings } from '../../../paf/plugins/settings/app/store/values';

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
