/**
 * LCARS's own wording for its plugin rows, and the store plugin each kind's warnings suggest. The phone
 * reads it through startPebbleApp, and the settings app's Build page reads the suggestions from here too.
 */

import type { PluginTextOverrides } from '../../paf/ts/plugin-sources/page';

// the watchlist lives in the plugin, so the notes say where it comes from and which plugin does
// both kinds. the crypto note for no plugin is left empty, since the stock one already covers it
// the layout builder's warnings for both kinds end by linking Stocks + Crypto
// the calendar comes from a plugin alone too, so its notes point a wearer with an iCal feed at
// Calendar Enhanced + iCal, and its builder warning links it
// each suggested plugin gets a button under its kind's row on the settings page, in our plugins' words
export const PLUGIN_TEXTS: PluginTextOverrides = {
  pluginLink: 'Get Our {plugin} Plugin',
  weather: { suggested: 'weather-enhanced' },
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
};
