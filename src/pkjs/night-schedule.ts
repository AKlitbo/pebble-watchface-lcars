/**
 * The Clay rows that set when the Night setup takes over, the framework's night schedule rows in LCARS's
 * keys, worded for setups.
 *
 * The two times double as the fixed schedule and as the stand-in before the weather has brought the
 * sun's times, so nobody has to be asked what happens before it arrives. The swap row always shows, as
 * Gridlock's does, and the times only while it is not Never.
 */

import type { ClayConfigItem } from '../../paf/ts/clay/types';
import { NIGHT_MODE, nightScheduleRows } from '../../paf/ts/clay/night-schedule-rows';

/**
 * The three rows, ready to go under the setups.
 *
 * @return The mode picker and the two times, in the order they appear.
 */
export function nightScheduleItems(): ClayConfigItem[] {
  return nightScheduleRows({
    keys: { mode: 'APPEARANCE_NIGHT_MODE', start: 'APPEARANCE_NIGHT_START', end: 'APPEARANCE_NIGHT_END' },
    noun: { one: 'Setup', many: 'Setups' },
    // Never is the default, as Gridlock's is, so a Night setup does nothing until the wearer says when.
    // 21:00 and 07:00
    defaults: { mode: NIGHT_MODE.never, start: 42, end: 14 },
  });
}
