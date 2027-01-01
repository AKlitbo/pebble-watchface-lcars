/** A Plugin panel as LCARS draws it on a look, for the watch, the palette, the picker, and the plugin pages. */

import { useShell } from '../../../paf/plugins/settings/app/context.tsx';
import { panelView } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import type { PanelView, ReadingChars } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import type { PanelCatalogue, PanelDef } from '../../../paf/ts/readings/plugin-panels';
import { PANEL_CHARS } from '../../pkjs/reading-chars';
import type { LcarsAction, LcarsState } from '../face';
import type { LcarsChange, LcarsFace } from '../model/doc';
import { LAYOUT_STARDATE, cultureOf } from '../model/geometry';
import type { Look } from '../model/look';
import { SHAPE_ROOM, shapeOfSize } from '../model/plugins';
import { isRound } from '../model/watch';
import { TILE_FIT, panelFit } from '../build/cells';
import type { PanelPlace } from '../build/pictures';
import { themeBox } from './panel-colours';
import { PanelPreview, SHAPE_BOX } from './panel-preview';

/** The characters LCARS's panel fonts hold. It groups no digits, as the readings feature is started. */
export const LCARS_CHARS: ReadingChars = { label: PANEL_CHARS, digitGroup: '' };

/**
 * Whether a panel's first field comes with an icon, which the watch draws beside its value: the plugin's source
 * offers the property as an icon or an image. A complication names no plugin, so any plugin's source of its
 * category and item counts.
 *
 * @param panel The panel.
 * @param catalogue The phone's plugins and complications.
 * @return True when the watch would keep room for an icon.
 */
export function offersIcon(panel: PanelDef, catalogue: PanelCatalogue): boolean {
  const pick = panel.complication !== undefined ? catalogue.complications.find((each) => each.number === panel.complication)?.pick : undefined;
  const from = panel.from;
  const [category, item] = pick ? [pick.category, pick.item] : from ? from.source.split('/') : [];
  const property = pick ? pick.property : from ? from.fields[0] : undefined;

  if (!category || !property) {
    return false;
  }

  // the phone hands the plugins over as each one declares itself, so a uuid can come in capitals and a plugin with
  // no sources or a gap in its list reads as offering nothing, rather than stopping the picture
  const uuid = from ? String(from.plugin.uuid).toLowerCase() : '';

  return (catalogue.plugins || [])
    .filter((plugin) => !from || pick || (typeof plugin.uuid === 'string' && plugin.uuid.toLowerCase() === uuid))
    .some((plugin) => (plugin.sources || []).some((source) => Boolean(source) && source.category === category && (!item || (source.items || []).includes(item)) && (source.properties?.[property] || []).some((shape) => shape === 'icon' || shape === 'image')));
}

/** What the watch writes on a panel's bar when its first field has no reading, as plugin_word.c says it. */
export const NO_SOURCE = 'NO SOURCE';
export const NOT_AVAILABLE = 'NOT AVAILABLE';

/**
 * Why the watch shows a panel's first field as a dash, as far as the page can tell: a plugin panel whose plugin
 * the phone does not have, or a complication the Pebble app has nothing picked for. A reading still waiting on a
 * permission only the phone knows about, so the page never says it.
 *
 * An empty catalogue reads the same before the phone has answered, in a browser, and on a phone with no plugins
 * at all, so it never gives a reason. Only the last would show one on the watch, and a name there costs less than
 * every panel reading NO SOURCE while the page waits.
 *
 * @param panel The panel.
 * @param catalogue The phone's plugins and complications.
 * @return The bar's words, or null when the reading can show.
 */
export function dashReason(panel: PanelDef, catalogue: PanelCatalogue): string | null {
  if (panel.complication !== undefined) {
    const entry = catalogue.complications.find((each) => each.number === panel.complication);

    return !entry || entry.pick || entry.value ? null : NOT_AVAILABLE;
  }

  if (!panel.from) {
    return null;
  }

  const uuid = String(panel.from.plugin.uuid).toLowerCase();
  const plugins = catalogue.plugins || [];

  return plugins.length === 0 || plugins.some((plugin) => typeof plugin.uuid === 'string' && plugin.uuid.toLowerCase() === uuid) ? null : NO_SOURCE;
}

/**
 * The word on a panel's bar, as the watch writes it whatever header the panel names: why its reading is missing,
 * a complication's reading, or the name the phone writes for a plugin panel's first field, the reading when it has
 * none. The view already fits that name as the phone does, its own header text for a panel still saved with one.
 *
 * @param panel The panel.
 * @param view What it shows.
 * @param reason Why its first field has no reading, or null.
 * @return The word.
 */
export function barWord(panel: PanelDef, view: PanelView, reason: string | null): string {
  const label = view.fields[0] ? view.fields[0].label : '';

  if (reason) {
    return reason;
  }

  if (panel.complication !== undefined) {
    return label;
  }

  return view.named || label;
}

/**
 * What a panel shows when its first field has no reading: a dash in every field, with no unit, gauge, or note, as
 * read_field gives the watch. The phone's copy can still hold a plugin's last values after the plugin has gone.
 *
 * @param view What the panel would show.
 * @return The view with its fields as dashes.
 */
export function dashed(view: PanelView): PanelView {
  return { ...view, fields: view.fields.map((field) => ({ ...field, value: '--', unit: undefined, bar: null, note: [] })) };
}

/**
 * A Plugin panel as LCARS draws it on a look, in that look's theme and frame style. Placed on the Build watch it
 * is drawn one to one over the box it covers, with the frame under it, and on its own it sits on black at its
 * shape's size.
 *
 * @param props The panel, the look it is drawn on, and where it sits on the watch, if it is placed.
 * @return The picture.
 */
export function PluginPicture({ panel, look, place }: { panel: PanelDef; look: Look | null; place?: PanelPlace }) {
  const { catalogue, platform } = useShell<LcarsFace, LcarsChange, LcarsState, LcarsAction>();
  const layout = look ? look.layout : LAYOUT_STARDATE;
  const theme = look ? look.theme : 0;
  const shape = shapeOfSize(panel.size);
  const spans = shape === 'wide' || shape === 'full';
  const reason = dashReason(panel, catalogue);
  const seen = panelView(panel, catalogue, LCARS_CHARS);
  const view = reason ? dashed(seen) : seen;
  const own = TILE_FIT[spans ? 'span' : 'cell'];
  const cellFit = place && place.cell !== undefined ? panelFit(layout, platform, place.cell, spans) : own;
  const fit = place ? { width: place.box.w, height: place.box.h, ...cellFit, onFrame: true } : { ...SHAPE_BOX[shape], ...own, onFrame: false };

  return <PanelPreview view={view} shape={shape} rows={panel.style === 'rows'} box={themeBox(theme, layout)} culture={cultureOf(layout)} room={SHAPE_ROOM[shape]} word={barWord(panel, view, reason)} missing={reason !== null} labelsRight={Boolean(look && look.labels === 1)} round={isRound(platform)} icon={offersIcon(panel, catalogue)} fit={fit} />;
}
