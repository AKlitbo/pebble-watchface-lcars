/**
 * What the Build page's palette offers for the open setup: the size tabs, the group chips, the tiles under a
 * chip, and the Presets tab. The shared tile palette view draws them.
 *
 * A tile is a readout in one shape. The palette leaves out what the watch would never draw here: the heart
 * rate and HRV readouts on a watch with no heart rate sensor. It greys what cannot go on the open layout,
 * the clock and the date anywhere but Tactical, and a shape the layout's grid has no room for, such as a
 * wide panel on Engineering's single column.
 */

import { ID_EMPTY, cellCount, gridFor, onceGroup, panelsOf, spanOf } from '../model/geometry';
import type { Shape } from '../model/geometry';
import type { LcarsChange } from '../model/doc';
import type { Look } from '../model/look';
import { sanitize } from '../model/panels';
import { presetFor } from '../model/presets';
import { hasHeartSensor, needsHeartSensor } from '../model/watch';
import { READOUTS } from './catalogue';
import type { Readout } from './catalogue';

/** A tab over the palette: one for each shape, then Presets. */
export type Tab = Shape | 'presets';

/** The Presets tab, whose tiles each fill the whole layout rather than one spot on it. */
export const PRESETS = 'presets';

/** The tabs in order. Each size reads its span under it, width by height, and Presets has none. */
export const SIZES: { key: Tab; label: string; span?: string }[] = [
  { key: 'single', label: 'Single', span: '1×1' },
  { key: 'tall', label: 'Tall', span: '1×2' },
  { key: 'wide', label: 'Wide', span: '2×1' },
  { key: 'full', label: 'Full', span: '2×2' },
  { key: PRESETS, label: 'Presets' },
];

/** Each shape's picture, width over height, the size its panel shot is cut at. */
export const ASPECTS: Record<Shape, string> = { single: '69 / 30', tall: '69 / 61', wide: '143 / 30', full: '143 / 61' };

/** A group chip: its name and its drawing, in the group's colour. */
export interface Group {
  name: string;
  iconSvg: string;
  iconColor: string;
}

/** The chip holding the five complications, which LCARS fills once it has plugin panels. */
export const COMPLICATIONS = 'Complications';

/** The chip holding the wearer's own plugin panels. */
export const PLUGINS = 'Plugins';

/** The chip holding every tile at a size. */
export const ALL = 'All';

/**
 * Each chip's drawing, drawn in the group's colour while not picked. The Health pulse is cut out of the
 * heart in the chip's own fill.
 */
export const GROUPS: Group[] = [
  {
    name: COMPLICATIONS,
    iconColor: '#ffaa00',
    iconSvg: '<path fill="currentColor" d="M10 2h4v6h8v4h-4v4h2v6h-5v-6h-6v6H4v-6h2v-4H2V8h8z"/>',
  },
  {
    name: PLUGINS,
    iconColor: '#99ccff',
    iconSvg: '<path fill="currentColor" d="M9 2h2v5h2V2h2v5h2v5a5 5 0 0 1-4 4.9V22h-2v-5.1A5 5 0 0 1 7 12V7h2z"/>',
  },
  {
    name: 'Health',
    iconColor: '#ff7766',
    iconSvg: '<path fill="currentColor" d="M12 21.2s-7.6-4.7-9.7-9.5C.8 8.3 2.9 4.3 6.7 4.3c2.2 0 3.7 1.2 4.6 2.6.9-1.4 2.4-2.6 4.6-2.6 3.8 0 5.9 4 4.4 7.4-2.1 4.8-8.3 9.5-8.3 9.5z"/><path fill="none" stroke="var(--pf-icon-cut)" stroke-width="1.9" stroke-linecap="round" stroke-linejoin="round" d="M2.6 12.2h4.3l1.6-3.2 2.6 6.2 2-4.1h8.3"/>',
  },
  {
    name: 'Weather',
    iconColor: '#99ccff',
    iconSvg: '<circle fill="currentColor" cx="16.4" cy="7.4" r="3.6" opacity=".55"/><path fill="currentColor" d="M6.2 20.2a4.2 4.2 0 0 1-.6-8.4 5.6 5.6 0 0 1 10.6-1.6 4.9 4.9 0 0 1 2.2 9.9l-.4.1z"/>',
  },
  {
    name: 'Sky',
    iconColor: '#ffcc66',
    iconSvg: '<path fill="currentColor" d="M5 15.4a7 7 0 0 1 14 0z"/><rect fill="currentColor" x="2" y="17.2" width="20" height="3.2" rx="1.6"/><g stroke="currentColor" stroke-width="2.2" stroke-linecap="round"><path d="M12 3.2v3"/><path d="M5.2 6.2l2 2"/><path d="M18.8 6.2l-2 2"/><path d="M2.4 12.2h2.2"/><path d="M19.4 12.2h2.2"/></g>',
  },
  {
    name: 'Clock',
    iconColor: '#cc99cc',
    iconSvg: '<circle cx="12" cy="12" r="8.6" fill="none" stroke="currentColor" stroke-width="3"/><path d="M12 12V6.8M12 12l3.6 2.4" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round"/>',
  },
  {
    name: 'Date',
    iconColor: '#ff9900',
    iconSvg: '<rect fill="currentColor" x="2" y="5" width="4" height="6" rx="2" ry="2"/><rect fill="currentColor" x="7.4" y="5" width="3.4" height="6" rx="1"/><rect fill="currentColor" x="12.2" y="5" width="3.4" height="6" rx="1"/><rect fill="currentColor" x="17" y="5" width="5" height="6" rx="1" opacity=".35"/><rect fill="currentColor" x="2" y="13" width="4" height="6" rx="2" ry="2"/><rect fill="currentColor" x="7.4" y="13" width="3.4" height="6" rx="1"/><rect fill="currentColor" x="12.2" y="13" width="3.4" height="6" rx="1" opacity=".35"/><rect fill="currentColor" x="17" y="13" width="5" height="6" rx="1" opacity=".35"/>',
  },
  {
    name: 'Calendar',
    iconColor: '#ffcc99',
    iconSvg: '<rect x="3" y="5.2" width="18" height="15.8" rx="3" fill="none" stroke="currentColor" stroke-width="2.2"/><path fill="currentColor" d="M3 8.2a3 3 0 0 1 3-3h12a3 3 0 0 1 3 3v2.2H3z"/><rect fill="currentColor" x="6.6" y="2.6" width="2.6" height="5" rx="1.3"/><rect fill="currentColor" x="14.8" y="2.6" width="2.6" height="5" rx="1.3"/><rect fill="currentColor" x="6.4" y="13" width="3.2" height="3" rx=".8" opacity=".45"/><rect fill="currentColor" x="10.4" y="13" width="3.2" height="3" rx=".8"/><rect fill="currentColor" x="14.4" y="13" width="3.2" height="3" rx=".8" opacity=".45"/>',
  },
  {
    name: 'Finance',
    iconColor: '#99dd66',
    iconSvg: '<path fill="currentColor" d="M4.4 3.6 8.2 10H.6z"/><rect fill="currentColor" x="2.2" y="12.4" width="4.4" height="8.6" rx="1.4"/><rect fill="currentColor" x="9.8" y="8.6" width="4.4" height="12.4" rx="1.4"/><rect fill="currentColor" x="17.4" y="4.2" width="4.4" height="16.8" rx="1.4"/>',
  },
  {
    name: 'Music',
    iconColor: '#cc6699',
    iconSvg: '<rect fill="currentColor" x="7.8" y="5.6" width="2.4" height="11" rx="1.2"/><rect fill="currentColor" x="16.6" y="3.8" width="2.4" height="11" rx="1.2"/><path fill="currentColor" d="M7.8 5.6 19 3.8v3.4L7.8 9z"/><ellipse fill="currentColor" cx="6.4" cy="17" rx="3.4" ry="2.7"/><ellipse fill="currentColor" cx="15.2" cy="15.2" rx="3.4" ry="2.7"/>',
  },
  {
    name: 'Status',
    iconColor: '#66ccaa',
    iconSvg: '<rect x="2" y="7" width="17.4" height="10" rx="3" fill="none" stroke="currentColor" stroke-width="2.2"/><rect fill="currentColor" x="20.2" y="9.8" width="2.2" height="4.4" rx="1.1"/><rect fill="currentColor" x="4.6" y="9.6" width="3.2" height="4.8" rx="1"/><rect fill="currentColor" x="8.6" y="9.6" width="3.2" height="4.8" rx="1"/><rect fill="currentColor" x="12.6" y="9.6" width="3.2" height="4.8" rx="1" opacity=".35"/>',
  },
  {
    name: ALL,
    iconColor: '#ffcc99',
    iconSvg: '<rect fill="currentColor" x="3" y="3" width="8" height="8" rx="1.5"/><rect fill="currentColor" x="13" y="3" width="8" height="8" rx="1.5"/><rect fill="currentColor" x="3" y="13" width="8" height="8" rx="1.5"/><rect fill="currentColor" x="13" y="13" width="8" height="8" rx="1.5"/>',
  },
];

/** One tile: the readout it places, and why it cannot go on the open layout when it cannot. */
export interface Tile {
  readout: Readout;
  /** Whether the open setup already wears it. */
  placed: boolean;
  /** Why it is greyed, or undefined for a tile that places. */
  reason?: string;
}

/** What a greyed clock or date tile says, since only Tactical draws them as panels. */
export const ONLY_TACTICAL = 'Only on Tactical layouts.';

/** What a greyed tile too big for the layout's grid says. */
export const NO_ROOM = 'This layout has no room for it.';

/**
 * Every readout the palette offers at a shape on a watch: all of them but the heart rate and HRV ones on a
 * watch with no sensor.
 *
 * @param shape The shape.
 * @param platform The watch the page opened from.
 * @return The readouts, in catalogue order.
 */
export function offeredAt(shape: Shape, platform: string): Readout[] {
  const sensor = hasHeartSensor(platform);

  return READOUTS.filter((readout) => readout.shape === shape && (sensor || !needsHeartSensor(readout.id)));
}

/**
 * Why a readout cannot go on a look's layout.
 *
 * @param look The open setup's look.
 * @param readout The readout.
 * @return The reason, or undefined when it can go on.
 */
export function reasonFor(look: Look, readout: Readout): string | undefined {
  const grid = gridFor(panelsOf(look.layout));
  const span = spanOf(readout.shape);

  if (onceGroup(readout.id) >= 0 && !grid.placesClock) {
    return ONLY_TACTICAL;
  }

  return span.cols > grid.cols || span.rows > grid.rows ? NO_ROOM : undefined;
}

/**
 * The chips a size offers: Complications and Plugins first, then each group with a readout at the size, then All.
 *
 * @param shape The shape.
 * @param platform The watch the page opened from.
 * @return The chips, in order.
 */
export function chipsAt(shape: Shape, platform: string): Group[] {
  const offered = offeredAt(shape, platform);

  return GROUPS.filter((group) => group.name === COMPLICATIONS || group.name === PLUGINS || group.name === ALL || offered.some((readout) => readout.group === group.name));
}

/**
 * The chip a size opens on: the first group holding readouts, since the complications and plugin panels
 * come later.
 *
 * @param shape The shape.
 * @param platform The watch the page opened from.
 * @return The chip's name.
 */
export function defaultChip(shape: Shape, platform: string): string {
  const groups = chipsAt(shape, platform).filter((group) => group.name !== COMPLICATIONS && group.name !== PLUGINS);

  return groups.length > 0 ? groups[0].name : ALL;
}

/**
 * The chip a size shows: the one picked for it while the size still offers it, or the size's own first.
 *
 * @param picked The chip picked for the size, or undefined for none yet.
 * @param shape The shape.
 * @param platform The watch the page opened from.
 * @return The chip's name.
 */
export function chipFor(picked: string | undefined, shape: Shape, platform: string): string {
  return picked && chipsAt(shape, platform).some((group) => group.name === picked) ? picked : defaultChip(shape, platform);
}

/**
 * The tiles under a chip at a size.
 *
 * The Complications and Plugins chips hold none until LCARS draws plugin panels.
 *
 * @param look The open setup's look.
 * @param shape The shape.
 * @param chip The chip's name.
 * @param platform The watch the page opened from.
 * @return The tiles, in catalogue order.
 */
export function tilesFor(look: Look, shape: Shape, chip: string, platform: string): Tile[] {
  // TODO: fill the Complications and Plugins chips from the panel library once LCARS has plugin panels
  if (chip === COMPLICATIONS || chip === PLUGINS) {
    return [];
  }

  return offeredAt(shape, platform)
    .filter((readout) => chip === ALL || readout.group === chip)
    .map((readout) => {
      const tile: Tile = { readout, placed: look.panels.indexOf(readout.id) >= 0 };
      const reason = reasonFor(look, readout);

      if (reason) {
        tile.reason = reason;
      }

      return tile;
    });
}

/** The presets, by id, in the order the Presets tab and an empty layout's start card offer them. */
const PRESET_NAMES: { id: string; name: string }[] = [
  { id: 'default', name: 'Default' },
  { id: 'activity', name: 'Activity' },
  { id: 'weather', name: 'Weather' },
  { id: 'data', name: 'Data' },
  { id: 'sleep', name: 'Sleep' },
  { id: 'creator', name: 'Creator' },
];

/** One preset the open layout has an arrangement for. */
export interface Preset {
  id: string;
  name: string;
  panels: number[];
}

/**
 * The presets the open layout has an arrangement for, each with its panels.
 *
 * @param look The open setup's look.
 * @return The presets, in order.
 */
export function presetsFor(look: Look): Preset[] {
  const family = panelsOf(look.layout);
  const grid = gridFor(family);
  const count = cellCount(grid);

  return PRESET_NAMES.flatMap((preset) => {
    const panels = presetFor(family, preset.id);

    // corrected as the preset change corrects them, so the tile and its picked mark show what the setup wears after
    return panels && panels.length === count ? [{ id: preset.id, name: preset.name, panels: sanitize(panels.slice(), grid) }] : [];
  });
}

/**
 * Whether a look has no panel in any cell, which is when the palette offers the layout's presets to start
 * from. A look with even one panel left keeps them out of the way, since a preset would replace it.
 *
 * @param look The open setup's look.
 * @return True when every cell is empty.
 */
export function isBlank(look: Look): boolean {
  return look.panels.every((id) => id === ID_EMPTY);
}

/**
 * Whether a preset is what the look wears now, every cell holding the panel the preset puts there, which the
 * Presets tab marks as picked.
 *
 * @param look The open setup's look.
 * @param preset One of presetsFor's presets.
 * @return True when the look's panels are the preset's.
 */
export function wearsPreset(look: Look, preset: Preset): boolean {
  return preset.panels.length === look.panels.length && preset.panels.every((id, cell) => id === look.panels[cell]);
}

/**
 * The change a tap on a preset makes, or null for the preset the look already wears. Putting a preset on
 * again changes nothing, which the Build page reads as a change the model turned away, so the tap does
 * nothing rather than say the panel has no room.
 *
 * @param look The open setup's look.
 * @param setup The open setup.
 * @param id The preset's id.
 * @return The preset change, or null.
 */
export function presetPick(look: Look, setup: number, id: string): LcarsChange | null {
  const preset = presetsFor(look).find((each) => each.id === id);

  return preset && wearsPreset(look, preset) ? null : { type: 'preset', setup, preset: id };
}
