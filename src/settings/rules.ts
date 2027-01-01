/**
 * The rules for the Settings page's rows that read more than the row itself: the HRV rows, which follow the
 * panels on the looks the watch wears, the Distance Unit a wearer never saved, and the Weather section's rows.
 *
 * Each works on the page as the phone folds it, so config.ts stays the one list of rows and keys.
 */

import type { ClayConfigItem } from '../../paf/ts/clay/types';
import { allItems, findRow } from '../../paf/ts/clay/rows';
import type { Opened } from '../../paf/plugins/settings/app/host/host';
import type { Section } from '../../paf/plugins/settings/app/rows/page';
import { openOn, unsavedDistanceUnit } from '../pkjs/distance-unit';
import { ID_FULL_HRV_TUNING, ID_HRV } from './model/geometry';
import { hasHeartSensor } from './model/watch';

/** The four HRV rows, which only matter while the watch samples for an HRV panel. */
export const HRV_KEYS = ['HEALTH_HRV_COUNT', 'HEALTH_HRV_STILL', 'HEALTH_HRV_WALK', 'HEALTH_HRV_SETTLE'];

/**
 * The parts of LCARS's part the HRV rule reads. The phone's config bundle reaches this file, so it names the
 * shape it reads rather than importing the Doc, whose plugin panel types would bring the settings app's files
 * into the phone build.
 */
interface WornLooks {
  setups: ({ look: { panels: number[] } } | null)[];
  day: number;
  night: number;
  quiet: number;
}

/** Whether a readout is one of the HRV panels, 97 to 107. */
function isHrv(id: number): boolean {
  return id >= ID_HRV && id <= ID_FULL_HRV_TUNING;
}

/**
 * Whether an HRV panel is on a look the watch wears: the Day, Night, or Quiet Time setup. A setup with no
 * job never reaches the watch, so an HRV panel there takes no readings.
 *
 * @param face LCARS's part.
 * @return True when one of the three holds an HRV panel.
 */
export function wearsHrv(face: WornLooks): boolean {
  return [face.day, face.night, face.quiet].some((index) => {
    const setup = index >= 0 ? face.setups[index] : null;

    return Boolean(setup && setup.look.panels.some(isHrv));
  });
}

/**
 * The sections with the HRV rows and their subheading taken out while they do nothing: on a watch with no
 * heart rate sensor, and while no look the watch wears holds an HRV panel. Their values stay as they are, so
 * they come back with the rows.
 *
 * @param sections The sections the Settings page draws.
 * @param face LCARS's part.
 * @param platform The watch the page opened from.
 * @return The sections, the same ones while the rows show.
 */
export function withHrvRule(sections: Section[], face: WornLooks, platform: string): Section[] {
  if (hasHeartSensor(platform) && wearsHrv(face)) {
    return sections;
  }

  return sections.map((section) => {
    const first = section.rows.findIndex((row) => row.key !== undefined && HRV_KEYS.includes(row.key));

    if (first < 0) {
      return section;
    }

    // the subheading carries no key, so it is found as the heading right over the first HRV row
    const heading = first > 0 && section.rows[first - 1].type === 'heading' ? first - 1 : -1;
    const rows = section.rows.filter((row, index) => index !== heading && !(row.key !== undefined && HRV_KEYS.includes(row.key)));

    return { ...section, rows };
  });
}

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

/** The Data Source's one provider of its own, worded as Gridlock's is. The phone adds the plugin choice beside it. */
export const WEATHER_SOURCES = [{ 'label': 'Open-Meteo (Free, No Key)', 'value': 'openmeteo' }];

/** What the Data Source says under it, the same as Gridlock's. */
export const WEATHER_HELP =
  "Where the weather comes from. Pebble App: Preferred Source uses the first location in the Pebble app's weather settings. " +
  'For OpenWeatherMap or WeatherAPI.com, install the Weather Enhanced plugin and pick Preferred Source.';

/**
 * Lays the Weather section out as Gridlock's: the Data Source first, offering Open-Meteo with its help under
 * it, then the units. The face lists Open-Meteo and the plugin as its weather providers, so the phone
 * already narrows the framework's picker to those two and drops the API key row. Doing it on the face's
 * own page as well keeps the settings page in a browser the same as the phone's.
 *
 * The select also loses its plugin source mark. The phone finds the select by its key without it, and a
 * page that folds a marked select as both a plugin source and the weather's Data Source lists the plugin
 * choice twice.
 *
 * @param items The page's rows, changed in place.
 */
export function weatherAsGridlock(items: ClayConfigItem[]): void {
  const found = findRow(items, (item) => item.messageKey === 'WEATHER_PROVIDER');

  if (!found) {
    return;
  }

  const { row, list } = found;

  row.options = WEATHER_SOURCES.slice();
  row.description = WEATHER_HELP;
  delete row.pluginSource;

  const kept = list.filter((item) => item !== row && item.pluginSourceLead !== 'WEATHER_PROVIDER' && item.messageKey !== 'WEATHER_API_KEY');
  const heading = kept.findIndex((item) => item.type === 'heading');

  kept.splice(heading + 1, 0, row);
  list.splice(0, list.length, ...kept);
}
