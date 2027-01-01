/**
 * What the mask shoot shoots: every picture, the walk step that draws it, and where it sits on the screen.
 *
 * A watch picture is the whole face on one layout, mirrored or not, with every cell empty: the frame, the
 * bars, the gauges, and the LINK and QUIET blocks, on the pinned clock. There is one for each layout and
 * mirror on each watch. Tactical has no clock of its own, since its clock is a panel.
 *
 * A panel picture is one panel in its shape in one frame style. Each style's panels are shot on its Tactical
 * layout, whose twelve cells hold the most panels a screen and place the clock and the date, so every panel
 * has a cell to be shot in. A panel is shot once a style rather than once for every cell size a layout gives
 * it, and the page lays the picture into whichever cell holds the panel. The cells differ by at most a few
 * pixels from layout to layout, and shooting each panel at every size would multiply the shoot by every box
 * the layouts have.
 *
 * The round watch shoots its panels on its own Tactical, since it draws the clock and date, the full panels,
 * the tall charts and bars, and the weekday dots with geometry of its own, and its rows are 30 pixels apart
 * rather than 31. It skips the heart rate and HRV panels, which it has no sensor for. It draws a stand-in in
 * their place, and the page asks for the stand-in's picture there.
 *
 * Bar Labels set to Right moves each panel's word to the right end of its bar, and on Klingon and Romulan flips
 * the whole header, so the pictures with a bar word are shot a second time that way, filed under the same names
 * ending in `-labels-right`. That is every panel with a bar in every style, Starfleet's Stardate watch picture,
 * whose STARDATE bar is the only word of its own a Starfleet layout's chrome draws with the labels, and every
 * Klingon and Romulan watch picture, whose empty cells each draw a header with no word that flips too.
 *
 * Each step is shot once under each value of the walk's `each`: three probe themes and six real themes. A
 * probe theme is a real theme the step's layout string names, which the dev build paints in that probe's
 * colours over the theme's own frame, as src/c/dev/dev_probes.c says.
 */
import fs from 'node:fs';
import path from 'node:path';
import { HEART_STAND_INS, ID_CLOCK, ID_CLOCK_COMPACT, ID_EMPTY, LAYOUT_STARDATE, SHAPE_FULL, SHAPE_SINGLE, SHAPE_TALL, SHAPE_WIDE, onceGroup, shapeOf } from '../../src/settings-app/models/geometry.ts';
import type { Shape } from '../../src/settings-app/models/geometry.ts';
import type { Watch } from '../../src/settings-app/models/settings-data.models.ts';
import moduleMeta from '../../src/settings-app/data/module-meta.ts';
import { BIG_PANELS, GAUGE_OPTIONS, OPS_OPTIONS } from '../../src/settings-app/models/readouts.ts';
import { LABELS_RIGHT, MASK_LAYOUTS, layoutName, type Style } from './layouts.ts';

export type { Style };

export const STYLES: Style[] = ['starfleet', 'klingon', 'romulan'];

/** The themes the dev build paints in its three probes, over each theme's own frame. */
export const PROBE_THEMES = [10, 9, 11];

/** The real themes every picture is shot in for the check: Classic, Nemesis Blue, Classic Mono, Lower Decks, Klingon, and Romulan. */
export const REFERENCE_THEMES = [0, 3, 4, 1, 12, 14];

/** Every look a step is shot in, in shot order. */
export const SHOT_THEMES = [...PROBE_THEMES, ...REFERENCE_THEMES];

/** The name of each look a step is shot in, as the crops folder's variant folders end. */
export const LOOK_NAMES = ['probe-a', 'probe-b', 'probe-c', 'classic', 'nemesis-blue', 'mono', 'lower-decks', 'klingon', 'romulan'];

/** The layout string each step carries, which makes the probe themes paint in probe colours. */
export const PROBE_LAYOUT = 'probes:' + PROBE_THEMES.join(',');

/**
 * The nine themes the watch pictures are also shot in, so a watch mask is checked against every theme. The
 * frame under a watch picture comes from the computer, but a few things the watch draws over it read the
 * frame's colour back off the screen, such as a Klingon lamp dimming its block, so only a shot in each theme
 * shows those are right.
 */
export const EXTRA_THEMES = [2, 5, 6, 7, 8, 9, 10, 11, 13];

/** The name of each extra theme's look. */
export const EXTRA_NAMES = ['padd', 'lower-decks-mono', 'padd-mono', 'voyager', 'voyager-mono', 'deep-space-nine', 'defiant', 'borg', 'cardassian'];

/**
 * The two extra themes the panel pictures are also shot in, PADD and Voyager. With Classic and Lower Decks
 * they cover all four of Starfleet's frame arts, so a panel that reads the frame where only one art colours it
 * is caught.
 */
export const PANEL_EXTRA_THEMES = [2, 7];

/** The name of each of those looks. */
export const PANEL_EXTRA_NAMES = ['padd', 'voyager'];

/** The layout string the extra walk's steps carry, which names no probes, so every theme shows as it ships. */
export const PLAIN_LAYOUT = 'plain';

/** A box on the screen, in pixels. */
export type Box = { x: number; y: number; w: number; h: number };

/** One picture the shoot cuts from a screen. */
export type Picture = {
  /** The set it belongs to, which is the folder its mask goes in: watch or panel. */
  set: string;
  /**
   * Its file name inside the set, such as `klingon-stardate-mirrored.png` or `romulan-heart-slot.png`. Every
   * name starts with its style, so a name is unique across the sets, which is all the machinery hands the
   * scheme.
   */
  file: string;
  /** The culture its layout draws in. */
  style: Style;
  /** The frame its layout draws, as the frame layers name it. */
  frame: string;
  /** Where it sits on the screen. */
  box: Box;
};

/** One screen of a walk and the pictures cut from it. */
export type Screen = { settings: Record<string, number | string | boolean>; pictures: Picture[] };

/** One walk of the shoot, by the name paf.dev.config.json lists it under. */
export type Walk = {
  name: string;
  watch: Watch;
  screens: Screen[];
  /** The themes each screen is shown in, in shot order. */
  themes: number[];
  /** The name of each of those looks, which the crops folder's variant folders end in. */
  looks: string[];
  /** The layout string every step carries. */
  layout: string;
};

/** Each watch's screen. */
export const SCREENS: Record<Watch, { w: number; h: number }> = { emery: { w: 200, h: 228 }, gabbro: { w: 260, h: 260 } };

/** Each style's Tactical layout, the one its panels are shot on. */
const TACTICAL_OF: Record<Style, number> = { starfleet: 1, klingon: 10, romulan: 11 };

/**
 * The areas of Tactical each style's panels are shot in. Klingon Tactical's QUIET lamp reaches a pixel or two
 * into the band's left cells, and a dark lamp repaints whatever touches it in its own dark colour when the
 * colours happen to match, which differs from theme to theme. So Klingon's panels skip the band, and are shot
 * where nothing reads them back. Starfleet Tactical's bottom frame has a strip along its first row that only
 * Voyager colours in, and a panel's black label box over it reads as the frame in every other theme, so
 * Starfleet's panels skip the bottom frame.
 */
const AREAS_OF: Record<Style, number[]> = { starfleet: [0, 1], klingon: [0, 2], romulan: [0, 1, 2] };

/**
 * The areas of the round Tactical each style's panels are shot in. Every round frame keeps its lamps and its
 * strips clear of the cells, so all three areas take panels.
 */
const ROUND_AREAS_OF: Record<Style, number[]> = { starfleet: [0, 1, 2], klingon: [0, 1, 2], romulan: [0, 1, 2] };

/** Every cell empty, on every layout's own key. */
const EMPTY_CELLS = {
  APPEARANCE_SLOT_LEFT_TOP: ID_EMPTY,
  APPEARANCE_SLOT_LEFT_BOTTOM: ID_EMPTY,
  APPEARANCE_SLOT_RIGHT_TOP: ID_EMPTY,
  APPEARANCE_SLOT_RIGHT_BOTTOM: ID_EMPTY,
  APPEARANCE_SLOTS_TACTICAL: Array(12).fill(ID_EMPTY).join(','),
  APPEARANCE_SLOTS_ENGINEERING: Array(6).fill(ID_EMPTY).join(','),
  APPEARANCE_SLOTS_TRANSPORTER: Array(8).fill(ID_EMPTY).join(','),
  APPEARANCE_SLOTS_KLINGON_TRANSPORTER: Array(6).fill(ID_EMPTY).join(','),
};

/** What every step pins besides its layout and its cells, so no step takes anything from the one before. */
const PINNED = {
  APPEARANCE_MIRROR_STARDATE: false,
  APPEARANCE_MIRROR_TACTICAL: false,
  APPEARANCE_MIRROR_ENGINEERING: false,
  APPEARANCE_BAR_LABELS: 0,
  APPEARANCE_GAUGE_LEFT: 72,
  APPEARANCE_GAUGE_RIGHT: 64,
  APPEARANCE_ENGINEERING_CORE: 72,
  APPEARANCE_CLOCK_MESH: true,
  CLOCK_TIME_FORMAT: 0,
  CLOCK_DATE_FORMAT: '%Y.%m%d',
};

/** What a step pins with Bar Labels set to Right, over PINNED. */
const LABELS_RIGHT_SETTINGS = { APPEARANCE_BAR_LABELS: 1 };

/**
 * Whether a layout's chrome draws something Bar Labels moves. Starfleet's Stardate draws STARDATE on a bar of
 * its own on both watches, and every other Starfleet layout's empty cells carry a bar with no word, which reads
 * the same either way. A Klingon or Romulan empty cell draws its header's rule and mark with no word, and those
 * flip with the labels on the right.
 */
function movesWithLabels(number: number): boolean {
  return number === LAYOUT_STARDATE || MASK_LAYOUTS[number].style !== 'starfleet';
}

/** The panels with no bar, the clock in both its sizes, which draw the same with the labels either way. */
const BARE_PANELS = [ID_CLOCK, ID_CLOCK_COMPACT];

/**
 * Every watch picture on a watch, one a layout and mirror, each its own screen.
 *
 * @param watch The watch.
 * @param labelsRight Whether to shoot only the layouts whose chrome has a bar word, with Bar Labels set to Right.
 * @return The screens, in layout order with each mirrored one after its layout.
 */
export function watchScreens(watch: Watch, labelsRight = false): Screen[] {
  const screens: Screen[] = [];
  const { w, h } = SCREENS[watch];

  MASK_LAYOUTS.forEach((layout, number) => {
    if ((layout.round && watch !== 'gabbro') || (labelsRight && !movesWithLabels(number))) {
      return;
    }

    for (const mirrored of layout.mirrors ? [false, true] : [false]) {
      const name = layoutName(number, mirrored);
      const file = name + (labelsRight ? LABELS_RIGHT : '') + '.png';

      screens.push({
        settings: { ...PINNED, ...(labelsRight ? LABELS_RIGHT_SETTINGS : {}), ...EMPTY_CELLS, APPEARANCE_LAYOUT: number * 2 + (mirrored ? 1 : 0) },
        pictures: [{ set: 'watch', file, style: layout.style, frame: name, box: { x: 0, y: 0, w, h } }],
      });
    }
  });

  return screens;
}

/** A panel the shoot takes a picture of. */
export type Panel = { id: number; slug: string; shape: Shape };

/** The size a shape's pictures are filed under, as the panel thumbnails are. */
const SIZE_OF: Record<Shape, string> = { [SHAPE_SINGLE]: 'slot', [SHAPE_TALL]: 'tall', [SHAPE_WIDE]: 'wide', [SHAPE_FULL]: 'full' };

/**
 * Every panel the builder offers on a watch, with its catalogue id and its thumbnail's name.
 *
 * The ids are the OpsIds readouts.ts lists each readout under, and the names are module-meta's. The round watch
 * has no heart rate sensor, so its list leaves out every panel that reads one.
 *
 * @param watch The watch.
 * @return The panels, in module-meta's order.
 */
export function panels(watch: Watch): Panel[] {
  const ids = new Map<string, number>();

  // a gauge's label can match a panel's, so the panel lists come first and the first id seen is kept
  for (const { label, value } of [...OPS_OPTIONS, ...BIG_PANELS, ...GAUGE_OPTIONS]) {
    if (!ids.has(label)) {
      ids.set(label, value);
    }
  }

  const all = Object.entries(moduleMeta).map(([label, meta]) => {
    const id = ids.get(label);

    if (id === undefined || !meta.slug) {
      throw new Error(`module-meta has "${label}", which readouts.ts gives no value or which has no slug`);
    }

    return { id, slug: meta.slug, shape: shapeOf(id) };
  });

  const heart = new Set(HEART_STAND_INS.map(([id]) => id));

  return watch === 'gabbro' ? all.filter((panel) => !heart.has(panel.id)) : all;
}

/**
 * Where each shape's picture is cut from a Tactical cell, by the cell's place in its area. Every cell of
 * Tactical's three areas is the same size, so a box only needs the area's top and the column.
 */
export type PanelBoxes = Record<Style, Record<Shape, { w: number; h: number }> & { x: [number, number]; y: [number, number, number]; row: number }>;

/**
 * The shoot's panel boxes on each watch, kept in panel-boxes.json and round-panel-boxes.json beside this file.
 * They were measured off the Classic shots against the empty Tactical: a panel draws from a pixel left of its
 * column to 69 pixels right of it, or 142 for one two columns wide, and inside its rows. So a box starts a
 * pixel left of its column, and stops short of the next column and the next row. A round tall panel's hourly
 * chart ends its last bar a pixel past that, so the round tall box is a pixel wider.
 */
export const BOXES_JSON: Record<Watch, string> = {
  emery: path.join(import.meta.dirname, 'panel-boxes.json'),
  gabbro: path.join(import.meta.dirname, 'round-panel-boxes.json'),
};

/**
 * Lays out every panel of a style on its Tactical layout, an area at a time: a full panel, then two tall
 * panels side by side, then two wide panels one over the other, then four single ones. A screen holds the
 * clock and the date once each at most, so a second of either waits for the next screen.
 *
 * @param watch The watch.
 * @param style The style.
 * @param boxes Where each shape sits, or null to leave the boxes empty for a first shoot.
 * @param labelsRight Whether to shoot only the panels with a bar, with Bar Labels set to Right.
 * @return The screens.
 */
export function panelScreens(watch: Watch, style: Style, boxes: PanelBoxes | null, labelsRight = false): Screen[] {
  const queue: Record<Shape, Panel[]> = { [SHAPE_FULL]: [], [SHAPE_TALL]: [], [SHAPE_WIDE]: [], [SHAPE_SINGLE]: [] };

  for (const panel of panels(watch)) {
    if (!labelsRight || !BARE_PANELS.includes(panel.id)) {
      queue[panel.shape].push(panel);
    }
  }

  const order: Shape[] = [SHAPE_FULL, SHAPE_TALL, SHAPE_WIDE, SHAPE_SINGLE];
  const perArea: Record<Shape, number> = { [SHAPE_FULL]: 1, [SHAPE_TALL]: 2, [SHAPE_WIDE]: 2, [SHAPE_SINGLE]: 4 };
  const screens: Screen[] = [];

  while (order.some((shape) => queue[shape].length > 0)) {
    const cells = Array(12).fill(ID_EMPTY);
    const pictures: Picture[] = [];
    const groups = new Set<number>();

    for (const area of (watch === 'gabbro' ? ROUND_AREAS_OF : AREAS_OF)[style]) {
      const shape = order.find((each) => queue[each].some((panel) => !groups.has(onceGroup(panel.id)) || onceGroup(panel.id) < 0));

      if (!shape) {
        break;
      }

      for (let place = 0; place < perArea[shape]; place++) {
        const at = queue[shape].findIndex((panel) => onceGroup(panel.id) < 0 || !groups.has(onceGroup(panel.id)));

        if (at < 0) {
          break;
        }

        const [panel] = queue[shape].splice(at, 1);

        groups.add(onceGroup(panel.id));

        // cells run down each column of an area, so a wide panel starts each row of the left column
        const column = shape === SHAPE_TALL ? place : shape === SHAPE_SINGLE ? Math.floor(place / 2) : 0;
        const row = shape === SHAPE_WIDE ? place : shape === SHAPE_SINGLE ? place % 2 : 0;

        cells[area * 4 + column * 2 + row] = panel.id;
        pictures.push({
          set: 'panel',
          file: `${style}-${panel.slug}-${SIZE_OF[shape]}${labelsRight ? LABELS_RIGHT : ''}.png`,
          style,
          frame: layoutName(TACTICAL_OF[style], false),
          box: boxes ? boxOf(boxes[style], shape, area, column, row) : { x: 0, y: 0, w: 0, h: 0 },
        });
      }
    }

    screens.push({
      settings: { ...PINNED, ...(labelsRight ? LABELS_RIGHT_SETTINGS : {}), ...EMPTY_CELLS, APPEARANCE_LAYOUT: TACTICAL_OF[style] * 2, APPEARANCE_SLOTS_TACTICAL: cells.join(',') },
      pictures,
    });
  }

  return screens;
}

/** Where a shape sits when it starts from a cell of an area. */
function boxOf(boxes: PanelBoxes[Style], shape: Shape, area: number, column: number, row: number): Box {
  const size = boxes[shape];

  return { x: boxes.x[column], y: boxes.y[area] + row * boxes.row, w: size.w, h: size.h };
}

/**
 * A watch's committed panel boxes, or null before the first shoot has measured them.
 *
 * @param watch The watch.
 * @return The boxes.
 */
export function readBoxes(watch: Watch): PanelBoxes | null {
  return fs.existsSync(BOXES_JSON[watch]) ? JSON.parse(fs.readFileSync(BOXES_JSON[watch], 'utf8')) : null;
}

/** The most steps one walk carries, since the dev build keeps every step in a table on the watch's heap. */
export const MOST_STEPS = 40;

/**
 * Every walk of the shoot on a watch: the watch pictures, then each style's panels and again in the two panel
 * extra themes, then the watch pictures again in the nine extra themes. After them come the same walks for the
 * pictures with Bar Labels set to Right, named with `right`, such as `masksrightemery` and `masksrightklingon`. The round
 * watch's panel walks carry `round` in their names, such as `masksroundklingon`, since each watch shoots its
 * panels on its own Tactical.
 *
 * @param watch The watch.
 * @return The walks, each under MOST_STEPS steps, named as paf.dev.config.json lists them.
 */
export function walks(watch: Watch): Walk[] {
  const boxes = readBoxes(watch);
  const shot = { themes: SHOT_THEMES, looks: LOOK_NAMES, layout: PROBE_LAYOUT };
  const list: Walk[] = [{ name: `masks${watch}`, watch, screens: watchScreens(watch), ...shot }];
  const tag = watch === 'gabbro' ? 'round' : '';

  for (const style of STYLES) {
    list.push({ name: `masks${tag}${style}`, watch, screens: panelScreens(watch, style, boxes), ...shot });
  }

  for (const style of STYLES) {
    list.push({ name: `maskscheck${tag}${style}`, watch, screens: panelScreens(watch, style, boxes), themes: PANEL_EXTRA_THEMES, looks: PANEL_EXTRA_NAMES, layout: PLAIN_LAYOUT });
  }

  list.push({ name: `maskscheck${watch}`, watch, screens: watchScreens(watch), themes: EXTRA_THEMES, looks: EXTRA_NAMES, layout: PLAIN_LAYOUT });
  list.push({ name: `masksright${watch}`, watch, screens: watchScreens(watch, true), ...shot });
  list.push({ name: `masks${tag}rightstarfleet`, watch, screens: panelScreens(watch, 'starfleet', boxes, true), ...shot });
  list.push({ name: `maskscheck${tag}rightstarfleet`, watch, screens: panelScreens(watch, 'starfleet', boxes, true), themes: PANEL_EXTRA_THEMES, looks: PANEL_EXTRA_NAMES, layout: PLAIN_LAYOUT });
  list.push({ name: `maskscheckright${watch}`, watch, screens: watchScreens(watch, true), themes: EXTRA_THEMES, looks: EXTRA_NAMES, layout: PLAIN_LAYOUT });

  // the Klingon and Romulan walks come after Starfleet's, so the walks already shot keep their names
  for (const style of STYLES.filter((each) => each !== 'starfleet')) {
    list.push({ name: `masks${tag}right${style}`, watch, screens: panelScreens(watch, style, boxes, true), ...shot });
    list.push({ name: `maskscheck${tag}right${style}`, watch, screens: panelScreens(watch, style, boxes, true), themes: PANEL_EXTRA_THEMES, looks: PANEL_EXTRA_NAMES, layout: PLAIN_LAYOUT });
  }

  for (const walk of list) {
    if (walk.screens.length > MOST_STEPS) {
      throw new Error(`${walk.name} has ${walk.screens.length} screens, more than the ${MOST_STEPS} a walk holds`);
    }
  }

  return list;
}

/** Every picture a walk's screens cut, each with the step it is cut from. */
export function picturesOf(walk: Walk): Array<Picture & { step: number }> {
  return walk.screens.flatMap((screen, step) => screen.pictures.map((picture) => ({ ...picture, step })));
}

/**
 * Finds a picture by its set and file across every walk, for the scheme to know where it sits.
 *
 * @param watch The watch.
 * @param set The set.
 * @param file The file.
 * @return The picture, or undefined for one the shoot does not take.
 */
export function findPicture(watch: Watch, set: string, file: string): Picture | undefined {
  for (const walk of walks(watch)) {
    const found = picturesOf(walk).find((picture) => picture.set === set && picture.file === file);

    if (found) {
      return found;
    }
  }

  return undefined;
}
