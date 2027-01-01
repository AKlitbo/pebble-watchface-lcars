/**
 * The Clay rows that set when the Night setup takes over, the framework's night schedule rows in LCARS's
 * keys and words.
 *
 * The two times double as the fixed schedule and as the stand-in before the weather has brought the
 * sun's times, so nobody has to be asked what happens before it arrives. They only show while a Night
 * setup is picked, which the Night setup's store says.
 */

import type { ClayConfigItem } from '../../paf/ts/clay/types';
import { NIGHT_MODE, nightScheduleRows } from '../../paf/ts/clay/night-schedule-rows';

// every row shows only while a Night setup is picked. its store holds "0" for none
const NIGHT_PICKED = { key: 'APPEARANCE_NIGHT_SETUP', notIn: ['0'] };

/**
 * The three rows, ready to go under the setups.
 *
 * @return The mode picker and the two times, in the order they appear.
 */
export function nightScheduleItems(): ClayConfigItem[] {
  return nightScheduleRows({
    keys: { mode: 'APPEARANCE_NIGHT_MODE', start: 'APPEARANCE_NIGHT_START', end: 'APPEARANCE_NIGHT_END' },
    labels: { mode: 'Night Comes', start: 'Night Starts', end: 'Night Ends' },
    help: {
      mode: 'When the watch swaps to your Night setup and back. At Sunset & Sunrise uses the times from your weather source, and the times below until it has them.',
      start: 'When the Night setup takes over at custom times, and at sunset until the watch has a sunset time.',
      end: 'When the day look comes back at custom times, and at sunrise until the watch has a sunrise time.',
    },
    // there is no Never, since None for the Night setup already says it
    modes: { sun: 'At Sunset & Sunrise (Default)', custom: 'At Custom Times' },
    // 18:00 and 06:00
    defaults: { mode: NIGHT_MODE.sun, start: 36, end: 12 },
    visibleWhen: NIGHT_PICKED,
  });
}
