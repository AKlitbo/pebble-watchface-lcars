/**
 * The rules for the Settings page's rows that read more than the row itself: the Distance Unit a wearer never
 * saved, and the Weather section's help.
 *
 * Each works on the page as the phone folds it, so config.ts stays the one list of rows and keys.
 */

import type { ClayConfigItem } from '../../paf/ts/clay/types';
import { allItems } from '../../paf/ts/clay/rows';
import type { Opened } from '../../paf/plugins/settings/app/host/host';
import { openOn, unsavedDistanceUnit } from '../pkjs/distance-unit';

/**
 * The page opened with an unsaved Distance Unit on the Steps Readout's unit, as the phone's distance-unit
 * feature opens it. A browser host folds the page with no features, so the app runs the same rule itself.
 *
 * @param opened What the host opened with.
 * @return The same, with the Distance Unit row's default set on a copy of the page while none is saved.
 */
export function withDistanceUnit(opened: Opened): Opened {
  const steps = allItems(opened.page).find((item) => item.messageKey === 'HEALTH_STEPS_MODE');
  const unit = unsavedDistanceUnit(opened.values, { HEALTH_STEPS_MODE: steps ? steps.defaultValue : undefined });

  if (unit === null) {
    return opened;
  }

  // a browser host hands over the face's own page each time, so the copy keeps a pick off the next open
  const page = JSON.parse(JSON.stringify(opened.page)) as ClayConfigItem[];

  openOn(page, unit);

  return { ...opened, page };
}

/** What the Data Source says under it, the same as Gridlock's. */
export const WEATHER_HELP =
  "Where the weather comes from. Pebble App: Preferred Source uses the first location in the Pebble app's weather settings. " +
  'For OpenWeatherMap or WeatherAPI.com, install the Weather Enhanced plugin and pick Preferred Source.';
