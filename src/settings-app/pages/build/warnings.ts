/**
 * The warnings under the Build watch about panels on the open setup that read a Pebble app plugin the phone
 * cannot serve, so the wearer hears what to turn on before the panel sits empty on the watch.
 *
 * Which plugins the phone has comes from its plugin list, the one the shell reads as the page opens. A list
 * the page never read counts every kind as served, so a phone the page could not ask never shows a warning
 * it may not need. The warnings and their words are the framework's, and the store plugin each ends by
 * linking is the one the face's plugin texts suggest.
 */

import { pluginWarnings } from '../../../../paf/ts/plugin-sources/warnings';
import type { KindState, PluginWarning, SuggestedPlugins } from '../../../../paf/ts/plugin-sources/warnings';
import { suggestedPlugin } from '../../../../paf/ts/plugin-sources/page';
import { servesItem } from '../../../../paf/ts/plugin-sources/standard';
import type { PluginSummary } from '../../../../paf/ts/plugin-sources/types';
import { ID_EMPTY } from '../../models/geometry';
import type { Look } from '../../services/setup-look';
import { hasHeartSensor, standInFor } from '../../models/watch';
import { readoutOf } from '../../models/catalogue';
import type { PluginKind } from '../../models/catalogue';
import { PLUGIN_TEXTS } from '../../../pkjs/plugin-texts';

/** The category and item each kind reads, as the Pebble app names them. */
const KIND_ITEMS: Record<PluginKind, [string, string]> = {
  weather: ['weather', 'location'],
  calendar: ['calendar', 'event'],
  stocks: ['finance', 'stock'],
  crypto: ['finance', 'crypto'],
  music: ['music', 'track'],
  phone: ['phone', 'phone_state'],
};

/** The weather's Data Source key, and the value that picks the Pebble app plugin. */
const WEATHER_SOURCE = 'WEATHER_PROVIDER';
const PLUGIN_SOURCE = 'plugin';

/**
 * The store plugin each kind's warnings suggest, from the face's plugin texts, named and linked as the
 * Pebble app store lists it.
 *
 * @return Each kind's suggested plugin. A kind the face suggests none for is left out.
 */
export function suggestions(): SuggestedPlugins {
  const suggested: SuggestedPlugins = {};

  (Object.keys(KIND_ITEMS) as PluginKind[]).forEach((kind) => {
    const plugin = suggestedPlugin(PLUGIN_TEXTS[kind]?.suggested);

    if (plugin) {
      suggested[kind] = plugin;
    }
  });

  return suggested;
}

// worked out once, since the texts and the store table are fixed for the build
const SUGGESTIONS = suggestions();

/**
 * Where each kind's plugins stand on this phone.
 *
 * @param plugins The phone's plugin list, or null when the page never read it.
 * @return Each kind's state. Empty for a list never read, which reads as every kind served.
 */
export function kindStates(plugins: PluginSummary[] | null): Partial<Record<string, KindState>> {
  const states: Partial<Record<string, KindState>> = {};

  if (plugins === null) {
    return states;
  }

  (Object.keys(KIND_ITEMS) as PluginKind[]).forEach((kind) => {
    const [category, item] = KIND_ITEMS[kind];

    states[kind] = plugins.length === 0 ? 'off' : servesItem(plugins, category, item) ? 'served' : 'missing';
  });

  return states;
}

/**
 * The warnings for the open setup's panels.
 *
 * Each panel is the one this watch draws, so a heart rate panel's stand-in on the round watch is what
 * counts. A weather panel only reads the plugin while the weather's Data Source is the plugin.
 *
 * @param look The open setup's look.
 * @param platform The watch the page opened from.
 * @param plugins The phone's plugin list, or null when the page never read it.
 * @param settings The settings as they stand, for the weather's Data Source.
 * @return The warnings, empty when every panel can fill.
 */
export function buildWarnings(look: Look, platform: string, plugins: PluginSummary[] | null, settings: Record<string, unknown>): PluginWarning[] {
  const names: string[] = [];
  const kinds: Partial<Record<string, PluginKind>> = {};
  const sensor = hasHeartSensor(platform);

  look.panels.forEach((id) => {
    const readout = id === ID_EMPTY ? null : readoutOf(sensor ? id : standInFor(id));

    if (readout && readout.plugin) {
      names.push(readout.name);
      kinds[readout.name] = readout.plugin;
    }
  });

  return pluginWarnings(names, kinds, kindStates(plugins), { weather: String(settings[WEATHER_SOURCE]) === PLUGIN_SOURCE }, SUGGESTIONS);
}
