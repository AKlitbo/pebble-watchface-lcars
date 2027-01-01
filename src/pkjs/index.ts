/**
 * PebbleKit JS entry point.
 *
 * Thin wrapper over the shared bootstrap (see paf/ts/pkjs/app.ts). This face
 * opts into weather with coordinates, formatted in LCARS dash style into separate
 * latitude/longitude keys. The settings page is the face's own app in src/settings-app, which the build makes
 * from settingsPage in the appinfo, so no Clay components register here. config.ts stays the list of
 * settings, their keys, and their defaults, which the phone reads for the save and the restore.
 */
import app from '../../paf/ts/pkjs/app';
import weather from '../../paf/ts/weather/feature';
import calendar from '../../paf/ts/calendar/feature';
import music from '../../paf/ts/music/feature';
import phone from '../../paf/ts/phone/feature';
import stocks from '../../paf/ts/stock/feature';
import crypto from '../../paf/ts/crypto/feature';
import readings from '../../paf/ts/readings/feature';
import type { WeatherResult } from '../../paf/ts/weather/util';
import settingsConfig from './config';
import { phoneOnlyKeys } from '../../paf/ts/pkjs/phone-only-keys';
import distanceUnit from './distance-unit';
import { PLUGIN_TEXTS } from './plugin-texts';
import { PANEL_CHARS } from './reading-chars';

/**
 * Formats a decimal coordinate in LCARS dash style.
 * E.g. 33.448376 -> "33-448", -112.074036 -> "-112-074". Missing -> "".
 */
function fmtCoord(v: number | undefined): string {
  if (typeof v !== 'number' || Number.isNaN(v)) {
    return '';
  }

  const prefix = v < 0 ? '-' : '';

  return prefix + Math.abs(v).toFixed(3).replace('.', '-');
}

app.startPebbleApp({
  settingsConfig,
  // dash style into two keys. fmtCoord yields '' for a missing coordinate
  features: [
    weather.withCoords((messageKeys: Record<string, number>, result: WeatherResult) => ({
      [messageKeys.LOCATION_LATITUDE]: fmtCoord(result.lat),
      [messageKeys.LOCATION_LONGITUDE]: fmtCoord(result.lon),
    })),
    calendar,
    // the art fills the full Now Playing panel's square
    music.withArtwork({ w: 48, h: 48 }),
    // the phone's battery, for its panel and the rail gauges
    phone,
    // the stock and crypto panels, read from a stock plugin alone
    stocks,
    crypto,
    // the Plugin panels, with each one's first icon at the 14px the panel glyphs take
    readings.with({ pluginPanels: true, iconSize: { w: 14, h: 14 }, labelChars: PANEL_CHARS, valueChars: PANEL_CHARS }),
    // a Distance Unit never saved starts on the Steps panel's unit, so the Distance Goal Bar matches the steps
    distanceUnit,
    // the five saved setups are the settings page's own. the watch wears its three looks from their own keys,
    // so the library would spend about 600 bytes of every save and preview for nothing. the watch pin is
    // how the page looks, which the watch has no use for
    phoneOnlyKeys(['APPEARANCE_SETUPS', 'LAYOUT_PIN']),
  ],
  pluginTexts: PLUGIN_TEXTS,
});
