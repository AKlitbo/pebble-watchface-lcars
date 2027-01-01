/**
 * LCARS's answers to the plugin pages: the plugin editor, the Plugins & Complications page, and the picker ask
 * these rather than reading the setups, the cells, or the panel pictures themselves.
 *
 * A look the plugin pages count is a saved list of cells: the five setups, then the family lists the Day setup
 * does not write, since each names its panels by number and holds their readings. A spot is a cell of the
 * open setup, the one a panel starts from, and the picker opens on an open cell a tap on the watch asked to
 * fill.
 */

import type { ComponentChildren } from 'preact';
import { useMemo } from 'preact/hooks';
import { useShell } from '../../../paf/plugins/settings/app/context.tsx';
import type { ShellStore } from '../../../paf/plugins/settings/app/context.tsx';
import { PluginsProvider } from '../../../paf/plugins/settings/app/plugins/ports';
import type { PluginPorts, PluginStore } from '../../../paf/plugins/settings/app/plugins/ports';
import type { PanelDef, PanelSize } from '../../../paf/ts/readings/plugin-panels';
import type { LcarsAction, LcarsState, PickAt } from '../face';
import { MODEL } from '../face';
import { KEEPS_SIZE, firstOpenCell, noRoomText, setupLabel } from '../model/apply';
import type { LcarsChange, LcarsFace } from '../model/doc';
import { LAYOUT_STARDATE, shapeOf } from '../model/geometry';
import type { Family, Look } from '../model/look';
import { LCARS_CONTROLS, SHAPE_SIZES, layoutIds, placedIn, shapeOfSize, sparedFamilies } from '../model/plugins';
import { SETUP_NOUN } from '../setups/setups';
import { themeBox } from './panel-colours';
import { SHAPE_BOX, captionRoomOf } from './panel-preview';
import { pickChange, pickList, pickPicture } from './pick-list';
import { LCARS_CHARS, PluginPicture } from './plugin-picture';
import { lookAt, shapeId, spotOver } from './spots';

/** LCARS's answers, as the plugin pages type them. */
export type LcarsPorts = PluginPorts<LcarsFace, LcarsChange, number, PickAt>;

/**
 * The four shapes as sizes, in the palette's order, with the names and spans its size tabs give them. The
 * keys are the shared editor's grid, which counts a Single as 1x2, so each carries LCARS's own span for the
 * editor to print in their place.
 */
export const LCARS_SIZES: { key: PanelSize; label: string; span: string }[] = [
  { key: '1x2', label: 'Single', span: '1×1' },
  { key: '2x2', label: 'Tall', span: '1×2' },
  { key: '1x4', label: 'Wide', span: '2×1' },
  { key: '2x4', label: 'Full', span: '2×2' },
];

// the picker's spot while it is closed, which never changes so the rows it works out stay put
const NO_PICK: PickAt = { cell: -1 };

/** The look a panel is drawn on: the setup's, or the Day setup's for a list past the setups. */
function themeLook(face: LcarsFace, layout: number): Look | null {
  return lookAt(face, layout) || lookAt(face, face.day);
}

/**
 * What a saved list is called: a setup's name, or for a family list past the setups, the panels the watch keeps
 * on that family's key, such as `the watch's Tactical panels`.
 *
 * @param face The part.
 * @param index The list, as layoutIds counts them.
 * @return The name.
 */
export function listName(face: LcarsFace, index: number): string {
  if (index < face.setups.length) {
    return setupLabel(face, index);
  }

  return "the watch's " + FAMILY_NAMES[sparedFamilies(face)[index - face.setups.length]] + ' panels';
}

/** Each family's name, its own layout's. */
const FAMILY_NAMES: Record<Family, string> = { stardate: 'Stardate', tactical: 'Tactical', engineering: 'Engineering', transporter: 'Transporter', klingonTransporter: 'Klingon Transporter' };

/**
 * The plugin pages' Preview: a panel in the open setup's theme, at a size in px.
 *
 * @param props The panel and its box.
 * @return The picture.
 */
function LcarsPreview({ panel, width, height }: { panel: PanelDef; width: number; height: number }) {
  const { doc, state } = useShell<LcarsFace, LcarsChange, LcarsState, LcarsAction>();

  return (
    <span class="lp-picture" style={{ width: width + 'px', height: height + 'px' }}>
      <PluginPicture panel={panel} look={themeLook(doc.face, state.open)} />
    </span>
  );
}

/**
 * LCARS's answers to the plugin pages on one watch.
 *
 * @param platform The watch the page opened from.
 * @return The ports.
 */
export function lcarsPorts(platform: string): LcarsPorts {
  const round = platform === 'gabbro';

  return {
    sizes: LCARS_SIZES,
    hasPanels: true,
    round,
    chars: LCARS_CHARS,
    panelPx: (size) => SHAPE_BOX[shapeOfSize(size)],
    controls: LCARS_CONTROLS,
    library: (face) => face.library,
    layouts: layoutIds,
    noun: SETUP_NOUN,
    layoutName: listName,
    jobs: (face) => ({ day: face.day, night: face.night, quiet: face.quiet }),
    firstSpot: (face, layout, size) => {
      const look = lookAt(face, layout);
      const cell = look ? firstOpenCell(look, shapeId(size)) : -1;

      return cell < 0 ? null : cell;
    },
    spotFor: (face, layout, at, size) => {
      const look = lookAt(face, layout);

      return look ? spotOver(look, size, at) : null;
    },
    hasRoom: (face, layout, size) => {
      const look = lookAt(face, layout);

      return Boolean(look && firstOpenCell(look, shapeId(size)) >= 0);
    },
    noRoom: (size) => noRoomText(shapeOfSize(size)),
    sizeNote: () => KEEPS_SIZE,
    apply: (face, change) => MODEL.apply(face, change, {}),
    write: (face, last = null) => {
      const written = MODEL.write(face, {}, last);

      return { readings: written.readings, refused: written.refused };
    },
    savePanel: (panel) => ({ type: 'savePanel', panel }),
    savePlace: (panel, layout, at) => ({ type: 'savePlace', panel, setup: layout, cell: at }),
    add: (layout, tile, note) => ({ type: 'addPanel', setup: layout, tile, note }),
    takeOff: (face, layout, panel) => {
      const look = lookAt(face, layout);

      return look && placedIn(face.library, look.panels).includes(panel) ? { type: 'takeOff', setup: layout, panel } : null;
    },
    deletePanel: (id) => ({ type: 'deletePanel', id }),
    duplicatePanel: (id) => ({ type: 'duplicatePanel', id }),
    captionRoom: (view, panel) => captionRoomOf(view, shapeOfSize(panel.size), panel.style === 'rows'),
    // the watch draws every Plugin panel in the theme, whatever colours the panel names
    boxColours: (face, layout) => {
      const look = themeLook(face, layout);

      return themeBox(look ? look.theme : 0, look ? look.layout : LAYOUT_STARDATE);
    },
    Preview: LcarsPreview,
    pickList: (face, layout, at, catalogue, written) => pickList({ face, platform, catalogue, written, readingsOf: (part) => MODEL.write(part, {}, null).readings }, layout, at),
    isSwap: (at) => Boolean(at.swap),
    // a swap opens on the swapped panel's own size when anything fits at it, and an open cell on the smallest
    pickSize: (face, layout, at, sizes) => {
      const look = lookAt(face, layout);
      const own = at.swap && look ? SHAPE_SIZES[shapeOf(look.panels[at.cell])] : null;

      return own && sizes.includes(own) ? own : sizes[0] || null;
    },
    pickChange: (at, layout, row) => pickChange(at, layout, row),
    // a swap never offers New Plugin Panel Here, as on Gridlock
    pickSpot: (face, layout, at, size) => {
      const look = lookAt(face, layout);

      return look && !at.swap && at.cell >= 0 && look.panels[at.cell] !== undefined ? spotOver(look, size, at.cell) : null;
    },
    pickPicture,
  };
}

/**
 * What the plugin pages read, from the shell's store.
 *
 * @param store The shell's store as it stands.
 * @param ports LCARS's answers for the watch.
 * @return The plugin pages' store.
 */
export function pluginStoreOf(store: ShellStore<LcarsFace, LcarsChange, LcarsState, LcarsAction>, ports: LcarsPorts): PluginStore<LcarsFace, LcarsChange, number, PickAt> {
  const { state } = store;

  return {
    ports,
    face: store.doc.face,
    page: {
      open: state.open,
      editing: state.editing,
      editAt: state.editAt,
      pickAt: state.pickAt || NO_PICK,
      areaTab: state.areaTab,
      focusPanel: state.focusPanel,
      headerBefore: state.headerBefore,
      editorUndo: state.toast ? state.toast.editorUndo : undefined,
    },
    host: store.host,
    catalogue: store.catalogue,
    assignment: store.assignment,
    written: store.written,
    readPlugin: store.readPlugin,
    dispatch: store.dispatch,
    change: store.change,
  };
}

/**
 * Puts LCARS's answers on the page for the plugin pages under it.
 *
 * @param props What it holds.
 * @return The provider.
 */
export function LcarsPlugins({ children }: { children: ComponentChildren }) {
  const store = useShell<LcarsFace, LcarsChange, LcarsState, LcarsAction>();
  const ports = useMemo(() => lcarsPorts(store.platform), [store.platform]);

  return <PluginsProvider value={pluginStoreOf(store, ports) as unknown as PluginStore}>{children}</PluginsProvider>;
}
