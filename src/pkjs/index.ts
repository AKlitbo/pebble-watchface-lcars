/**
 * PebbleKit JS entry point.
 *
 * Thin wrapper over the shared bootstrap (see paf/ts/pkjs/app.ts). This face
 * opts into weather with coordinates, formatted in LCARS dash style into separate
 * latitude/longitude keys. Everything else is shared.
 */
import app from '../../paf/ts/pkjs/app';
import weather from '../../paf/ts/weather/feature';
import calendar from '../../paf/ts/calendar/feature';
import music from '../../paf/ts/music/feature';
import phone from '../../paf/ts/phone/feature';
import stocks from '../../paf/ts/stock/feature';
import crypto from '../../paf/ts/crypto/feature';
import type { WeatherResult } from '../../paf/ts/weather/util';
import hiddenStoreComponent from '../../paf/ts/clay/hidden-store-component';
import settingsConfig from './config';
import slotComponent from './clay/slot-component.g';
import setupComponent from './clay/setup-component.g';
import slotLayout from './clay/slot-layout-fn';
import consolePicker from './clay/console-picker-component';
import themeGallery from './clay/theme-gallery-component';
import distanceUnit from './distance-unit';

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
  // the slot builder, the saved setups, the hidden stores holding the panels and setup codes neither
  // owns, and the Layout and Frame Theme pickers
  components: [slotComponent, setupComponent, hiddenStoreComponent, consolePicker, themeGallery],
  // tells the slot builder which layout the Layout picker holds
  customClay: slotLayout,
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
    // a Distance Unit never saved starts on the Steps Readout unit, so the Distance Goal Bar matches the steps
    distanceUnit,
  ],
  // the watchlist lives in the plugin, so the notes say where it comes from and which plugin does
  // both kinds. the crypto note for no plugin is left empty, since the stock one already covers it
  // the layout builder's warnings for both kinds end by linking Stocks + Crypto
  // the calendar comes from a plugin alone too, so its notes point a wearer with an iCal feed at
  // Calendar Enhanced + iCal, and its builder warning links it
  pluginTexts: {
    calendar: {
      source: "Calendar panels show the events from the Pebble app's calendar plugin. Calendar Enhanced + iCal adds your iCal feeds.",
      noPlugin: 'Calendar panels need a calendar plugin. The Pebble app has one built in, and Calendar Enhanced + iCal adds your iCal feeds. {panel} lists both.',
      suggested: 'calendar-ical',
    },
    stocks: {
      source: "Stock panels show the first four tickers of your stock plugin's watchlist. Stocks + Crypto adds crypto, your own Finnhub, Twelve Data, or Alpha Vantage key, and the market's state.",
      noPlugin: 'Stock and crypto panels need a stock plugin. Stocks + Crypto does both, and {panel} links it.',
      suggested: 'stocks-crypto',
    },
    crypto: {
      source: "Crypto panels show the first four crypto pairs of Stocks + Crypto's watchlist.",
      noPlugin: '',
      suggested: 'stocks-crypto',
    },
  },
});
