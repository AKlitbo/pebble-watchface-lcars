/**
 * A Plugin panel as the page draws it on a look, for the watch, the palette, the picker, and the plugin pages.
 *
 * The readings go in as plain page text, as Gridlock's do, under the frame style's own header: the Starfleet bar
 * with its round ends, or the Klingon or Romulan rule and mark. Only the look follows the watch. The words and
 * the room they take are the page's, so a long reading can stop in a different place than on the wrist.
 */

import type { JSX } from 'preact';
import { useShell } from '../../../paf/plugins/settings/app/context.tsx';
import { panelView } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import type { PanelView, ReadingChars, ShownField } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import type { PanelCatalogue, PanelDef } from '../../../paf/ts/readings/plugin-panels';
import { PANEL_CHARS } from '../../pkjs/reading-chars';
import type { LcarsAction, LcarsState } from '../face';
import type { LcarsChange, LcarsFace } from '../model/doc';
import { LAYOUT_STARDATE, cultureOf } from '../model/geometry';
import type { Culture, Shape } from '../model/geometry';
import type { Look } from '../model/look';
import { SHAPE_ROOM, shapeOfSize } from '../model/plugins';
import type { PanelPlace } from '../build/pictures';
import { themeBox } from './panel-colours';
import type { ThemeBox } from './panel-colours';

/** The characters LCARS's panel fonts hold. It groups no digits, as the readings feature is started. */
export const LCARS_CHARS: ReadingChars = { label: PANEL_CHARS, digitGroup: '' };

/** A shape's box on the watch, in its pixels, the size its pictures are cut at. */
export const SHAPE_BOX: Record<Shape, { width: number; height: number }> = {
  single: { width: 69, height: 30 },
  tall: { width: 69, height: 61 },
  wide: { width: 143, height: 30 },
  full: { width: 143, height: 61 },
};

/** What the watch writes on a panel's bar when its plugin is missing, as readings_reason in the framework's readings_panels.c says it. */
export const NOT_AVAILABLE = 'NOT AVAILABLE';

/** What the watch writes on a complication's bar when the Pebble app has nothing picked for it, as plugin_word.c says it. */
export const UNASSIGNED = 'UNASSIGNED';

/**
 * Why the watch shows a panel's first field as a dash, as far as the page can tell: a plugin panel whose plugin
 * the phone does not have, or a complication the Pebble app has nothing picked for. A reading still waiting on a
 * permission only the phone knows about, so the page never says it.
 *
 * An empty catalogue reads the same before the phone has answered, in a browser, and on a phone with no plugins
 * at all, so it never gives a reason. Only the last would show one on the watch, and a name there costs less than
 * every panel reading NOT AVAILABLE while the page waits.
 *
 * @param panel The panel.
 * @param catalogue The phone's plugins and complications.
 * @return The bar's words, or null when the reading can show.
 */
export function dashReason(panel: PanelDef, catalogue: PanelCatalogue): string | null {
  if (panel.complication !== undefined) {
    const entry = catalogue.complications.find((each) => each.number === panel.complication);

    return !entry || entry.pick || entry.value ? null : UNASSIGNED;
  }

  if (!panel.from) {
    return null;
  }

  const uuid = String(panel.from.plugin.uuid).toLowerCase();
  const plugins = catalogue.plugins || [];

  return plugins.length === 0 || plugins.some((plugin) => typeof plugin.uuid === 'string' && plugin.uuid.toLowerCase() === uuid) ? null : NOT_AVAILABLE;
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
 * How many fields after the first a panel shows, as panel_plugin.c lays it out. A single shows only its first.
 * In Rows, a wide puts a second field beside the first, and a tall or a full gives every field a line. In Big
 * Value they go on caption lines: one on a wide unless a goal's note takes it, two on a tall but only one under
 * a bar, less one for a note, and every other field on a full, which lists them at its right.
 *
 * @param view What the panel shows.
 * @param shape The shape it is placed at.
 * @param rows Whether the panel is in the Rows style.
 * @return The fields after the first that show.
 */
export function captionRoomOf(view: PanelView, shape: Shape, rows: boolean): number {
  const first = view.fields[0];
  const others = Math.max(0, view.fields.length - 1);
  const note = first && first.note.length > 0 ? 1 : 0;
  const bar = first && first.bar !== null;

  if (shape === 'single') {
    return 0;
  }

  if (rows) {
    return Math.min(others, shape === 'wide' ? 1 : SHAPE_ROOM[shape] - 1);
  }

  if (shape === 'full') {
    return others;
  }

  const lines = shape === 'wide' ? 1 : bar ? 1 : 2;

  return Math.max(0, Math.min(others, lines - note));
}

/**
 * The pieces of a header from left to right. Bar Labels on the right turns a Klingon or Romulan header round and
 * moves a Starfleet bar's word to its right end, as mirrored_x in widgets.c does on the watch.
 *
 * @param culture The frame style, null for Starfleet.
 * @param right Whether Bar Labels is on the right.
 * @return The pieces, by their part names.
 */
export function headerPieces(culture: Culture, right: boolean): string[] {
  const left = culture === 'klingon' ? ['word', 'rule', 'mark'] : culture === 'romulan' ? ['tile', 'word', 'rule'] : ['cap', 'word', 'body', 'cap'];

  if (!right) {
    return left;
  }

  // a Starfleet bar keeps its round ends where they are and only trades its word and body
  return culture ? left.slice().reverse() : ['cap', 'body', 'word', 'cap'];
}

/** The frame style's header, with the bar's word in it. */
function Header({ word, culture, right }: { word: string; culture: Culture; right: boolean }) {
  return (
    <span class={'lp-head is-' + (culture || 'starfleet') + (right ? ' is-right' : '')}>
      {headerPieces(culture, right).map((piece, index) => (
        <span key={index} class={'lp-head-' + piece}>
          {piece === 'word' ? word : null}
        </span>
      ))}
    </span>
  );
}

/** A reading's number without the unit the phone writes after it, since the unit is drawn small beside it. */
function bare(field: ShownField): string {
  return field.unit && field.value.endsWith(' ' + field.unit) ? field.value.slice(0, -field.unit.length - 1) : field.value;
}

/** A reading with its unit small after it. */
function Reading({ field, kind }: { field: ShownField; kind: 'value' | 'row-value' }) {
  return (
    <span class={'lp-panel-' + kind}>
      {bare(field)}
      {field.unit && <span class="lp-panel-unit">{field.unit}</span>}
    </span>
  );
}

/** A gauge as full as its reading, lit in the theme's segment colour. */
function Gauge({ full }: { full: number }) {
  return (
    <span class="lp-panel-gauge">
      <span style={{ width: Math.round(Math.max(0, Math.min(1, full)) * 100) + '%' }} />
    </span>
  );
}

/** The theme's colours as the custom properties the picture's rules read. */
function colourProps(box: ThemeBox): Record<string, string> {
  return { '--lp-value': box.value, '--lp-sub': box.sub, '--lp-accent': box.accent, '--lp-bar': box.bar, '--lp-cap': box.cap, '--lp-word': box.word, '--lp-unlit': box.unlit };
}

/**
 * A Plugin panel as LCARS draws it on a look, in that look's theme and frame style. Placed on the Build watch it
 * covers the box the panel takes, with the frame showing through, and on its own it sits on black at its shape's
 * size. Its words scale with the box, counted in the watch's pixels.
 *
 * @param props The panel, the look it is drawn on, and where it sits on the watch, if it is placed.
 * @return The picture.
 */
export function PluginPicture({ panel, look, place }: { panel: PanelDef; look: Look | null; place?: PanelPlace }) {
  const { catalogue } = useShell<LcarsFace, LcarsChange, LcarsState, LcarsAction>();
  const layout = look ? look.layout : LAYOUT_STARDATE;
  const shape = shapeOfSize(panel.size);
  const reason = dashReason(panel, catalogue);
  const seen = panelView(panel, catalogue, LCARS_CHARS);
  const view = reason ? dashed(seen) : seen;
  const rowsStyle = panel.style === 'rows';
  const shown = view.fields.slice(0, 1 + captionRoomOf(view, shape, rowsStyle));
  const [first, ...rest] = shown;
  // Rows lists the fields one a line on a tall or full panel, and Big Value draws the first one large
  const rows = rowsStyle && (shape === 'tall' || shape === 'full') && shown.length > 1;
  const style = { ...colourProps(themeBox(look ? look.theme : 0, layout)), '--lp-w': String(place ? place.box.w : SHAPE_BOX[shape].width) } as JSX.CSSProperties;

  return (
    <span class={'lp-panel is-' + shape + (place ? ' is-placed' : '') + (reason ? ' is-missing' : '')} style={style} aria-hidden="true">
      <span class="lp-panel-in">
        <Header word={barWord(panel, view, reason)} culture={cultureOf(layout)} right={Boolean(look && look.labels === 1)} />
        {first && rows && (
          <span class="lp-panel-rows">
            {shown.map((field, index) => (
              <span key={index} class="lp-panel-row">
                <span class="lp-panel-label">{field.label}</span>
                <Reading field={field} kind="row-value" />
              </span>
            ))}
          </span>
        )}
        {first && !rows && (
          <span class="lp-panel-body">
            <span class="lp-panel-main">
              <Reading field={first} kind="value" />
              {first.bar !== null && <Gauge full={first.bar} />}
            </span>
            {(first.note.length > 0 || rest.length > 0) && (
              <span class="lp-panel-captions">
                {first.note.length > 0 && <span class="lp-panel-sub">{first.note.join(' ')}</span>}
                {rest.map((field, index) => (
                  <span key={index} class="lp-panel-sub">
                    <span class="lp-panel-sub-label">{field.label}</span>
                    {field.value}
                  </span>
                ))}
              </span>
            )}
          </span>
        )}
      </span>
    </span>
  );
}
