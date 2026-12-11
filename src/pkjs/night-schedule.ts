/**
 * The Clay rows that set when the Night setup takes over.
 *
 * The two times double as the fixed schedule and as the stand-in before the weather has brought the
 * sun's times, so nobody has to be asked what happens before it arrives. They only show while a Night
 * setup is picked, which the setups component tells the page through the Night setup's store.
 */

// TODO: these rows are copied from the mosaic family's core/pkjs/night-schedule.ts. lift both into the
// framework once a third face wants them, as a nightScheduleRows taking its keys and labels

import type { ClayConfigItem } from '../../paf/ts/clay/types';

/** When night comes. The values line up with the watch's own NightSchedMode. There is no Never, since None for the Night setup already says it. */
const MODE_OPTIONS = [
  { label: 'At Sunset & Sunrise (Default)', value: 1 },
  { label: 'At Custom Times', value: 2 },
];

/**
 * Half-hour steps, matching the slot the watch stores and multiplies by 30. A free-text time would
 * need its own checks and would hit the loader's empty-string rule.
 */
export const HALF_HOURS = Array.from({ length: 48 }, (_, slot) => {
  const hour = Math.floor(slot / 2);
  const minute = slot % 2 ? '30' : '00';

  return { label: (hour < 10 ? '0' : '') + hour + ':' + minute, value: slot };
});

// every row shows only while a Night setup is picked. the setups component writes "0" to its store
// for none
const NIGHT_PICKED = { key: 'APPEARANCE_NIGHT_SETUP', notIn: ['0'] };

/**
 * The three rows, ready to go under the setups component.
 *
 * @return The mode picker and the two times, in the order they appear.
 */
export function nightScheduleItems(): ClayConfigItem[] {
  return [
    {
      type: 'select',
      messageKey: 'APPEARANCE_NIGHT_MODE',
      label: 'Night Comes',
      defaultValue: 1,
      options: MODE_OPTIONS,
      description: 'When the watch swaps to your Night setup and back. At Sunset & Sunrise uses the times from your weather source, and the times below until it has them.',
      visibleWhen: NIGHT_PICKED,
    },
    {
      type: 'select',
      messageKey: 'APPEARANCE_NIGHT_START',
      label: 'Night Starts',
      defaultValue: 36, // 18:00
      options: HALF_HOURS,
      description: 'When the Night setup takes over at custom times, and at sunset until the watch has a sunset time.',
      visibleWhen: NIGHT_PICKED,
    },
    {
      type: 'select',
      messageKey: 'APPEARANCE_NIGHT_END',
      label: 'Night Ends',
      defaultValue: 12, // 06:00
      options: HALF_HOURS,
      description: 'When the day look comes back at custom times, and at sunrise until the watch has a sunrise time.',
      visibleWhen: NIGHT_PICKED,
    },
  ];
}
