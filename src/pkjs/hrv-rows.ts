/**
 * The Clay rows for the heart rate variability settings.
 *
 * The page sends each pick as its place in the list, and the watch keeps the numbers behind them in
 * settings_schema.c, so the lists here and the tables there have to match.
 *
 * The rows only matter while an HRV panel is on the face, and that changes as the wearer drags panels, so
 * slot-layout-fn.ts shows and hides them. It finds the subheading by HRV_HEADING_ID.
 */

// TODO: these rows and the watch's tables are copied from the mosaic family's core/pkjs/health-section.ts.
// lift both into the framework beside its goal rows

import type { ClayConfigItem } from '../../paf/ts/clay/types';
import { select, subheading } from '../../paf/ts/pkjs/config-rows';

/** The id the page finds the subheading by, since a heading has no message key. */
export const HRV_HEADING_ID = 'hrv-heading';

/** The most the wrist may move and still count as still, in milli-g a sample. */
export const HRV_STILL = [30, 40, 50, 60, 80, 100, 150, 200];

/** The steps through a reading that make it a walk. */
export const HRV_WALK = [5, 10, 15, 20, 30];

/** The gaps between heartbeats each reading leaves out at its start. */
export const HRV_SETTLE = [3, 5, 8, 10, 12, 15, 20];

/** A list of numbers as options, each valued by its place. */
function places(list: number[], unit: string): Array<{ label: string; value: number }> {
  return list.map((amount, place) => ({ label: amount + unit, value: place }));
}

/**
 * The subheading and the four settings, ready to go into the Health section.
 *
 * @return The rows, in the order they appear.
 */
export function hrvRows(): ClayConfigItem[] {
  return [
    { ...subheading('Heart Rate Variability'), id: HRV_HEADING_ID },
    select('HEALTH_HRV_COUNT', 'HRV Readings', [
      { label: 'Not While Walking', value: 0 },
      { label: 'Only When Still', value: 1 },
      { label: 'Any Time', value: 2 },
    ], 0, 'Which readings count toward your HRV. Walking makes it read high, so Not While Walking is a good place to start.'),
    select('HEALTH_HRV_STILL', 'Still Up To', places(HRV_STILL, ''), 3, 'How much your wrist can move and still count as still. A higher number lets more readings in. MOV on the HRV Tuning panel shows the movement in each of yours.'),
    select('HEALTH_HRV_WALK', 'Walking From', places(HRV_WALK, ' steps'), 1, 'How many steps during a reading count as walking, since typing moves your wrist too. STP on the HRV Tuning panel shows the steps in each of yours.'),
    select('HEALTH_HRV_SETTLE', 'Skip at Start', places(HRV_SETTLE, ' gaps'), 3, 'How many gaps between heartbeats to skip while the sensor settles. Raise it if your readings start out uneven. KEPT on the HRV Tuning panel shows how much of each reading counted, out of 100.'),
  ];
}
