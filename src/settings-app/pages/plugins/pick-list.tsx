/**
 * LCARS's rows for the picker: what fits over one open cell of the open setup, or in a placed panel's place for
 * its Swap Panel, under the palette's chips in its order, and the change a tap sends. The rows for the
 * complications and the library's plugin panels come from the picker's own builder, which this hands the cell
 * each size would start from.
 */

import type { ComponentChild } from 'preact';
import { budgetOf } from '../../../../paf/plugins/settings/app/plugins/budget';
import { fitBox } from '../../../../paf/plugins/settings/app/plugins/fit-box';
import { showsComplication } from '../../../../paf/plugins/settings/app/plugins/library-edits';
import { COMPLICATIONS_SECTION, IN_SPOT, PLUGINS_SECTION, panelPickRows } from '../../../../paf/plugins/settings/app/plugins/pick-sheet/pick-sheet.ts';
import { onThisLook } from '../../../../paf/plugins/settings/app/plugins/ports';
import type { PanelTile } from '../../../../paf/plugins/settings/app/plugins/plugin-view';
import type { PickList, PickRow as ShownRow } from '../../../../paf/plugins/settings/app/plugins/ports';
import type { Written } from '../../../../paf/plugins/settings/app/app.models';
import type { PanelCatalogue, PanelSize } from '../../../../paf/ts/readings/plugin-panels';
import { ALL, COMPLICATIONS, GROUPS, PLUGINS, offeredAt } from '../build/palette';
import { PanelPicture } from '../build/watch.component.tsx';
import type { PickAt } from '../../face';
import { SETUP_NOTES } from '../../services/apply';
import type { LcarsChange, LcarsFace } from '../../models/doc';
import { ID_EMPTY, cellsFor, gridFor, owners, panelsOf } from '../../models/geometry';
import type { Look } from '../../services/setup-look';
import { PANELS, shapeOfSize } from '../../services/plugins';
import { SETUP_NOUN } from '../../../../paf/plugins/settings/app/library/setups';
import { PluginPicture, SHAPE_BOX } from '../../components/plugin-picture/plugin-picture.component';
import { spotOver, spotOverId } from './spots';

/**
 * The face's own readout a row places, wrapped so the sheet sees a tile even for Heart Rate, whose id is 0 and
 * would read as held back.
 */
export interface ReadoutTile {
  kind: 'readout';
  id: number;
}

/** One row of the picker: one panel at one size, at the cell it would start from. */
export interface PickRow extends ShownRow {
  cell: number;
  /** The face's own readout it places, or undefined for a complication or a plugin panel. */
  readout?: number;
  tile: PanelTile | ReadoutTile | null;
  /** Draws its picture, which only the rows of the size showing need. */
  draw: () => ComponentChild;
}

/** What the picker's rows read. */
export interface PickInput {
  face: LcarsFace;
  platform: string;
  catalogue: PanelCatalogue;
  written: Written;
  /** How many readings a part would take from the watch, for the part with a swapped panel gone. */
  readingsOf: (face: LcarsFace) => number;
}

/** A look with the panel starting at a cell taken off, every cell it covers opened. */
function without(look: Look, cell: number): Look {
  const covered = cellsFor(look.panels[cell], cell, gridFor(panelsOf(look.layout))) || [cell];

  return { ...look, panels: look.panels.map((id, each) => (covered.includes(each) ? ID_EMPTY : id)) };
}

/** The face's sizes in its order. */
const ORDER: PanelSize[] = ['1x2', '2x2', '1x4', '2x4'];

/**
 * Everything that fits over an open cell, each panel at each size that fits there, under the palette's chips in
 * its order: Complications, Plugins, then the face's own groups. A row that fits but cannot go on says why, so the
 * picker never places what the palette would grey. For a swap the panel being swapped is gone from the setup
 * first, and the same panel is held back, since swapping it for itself changes nothing.
 *
 * @param input The part, the watch, the phone's readings, and what the part writes.
 * @param layout The open setup.
 * @param at The open cell, or the cell the panel being swapped starts from.
 * @return The groups with rows, and the sizes that have any.
 */
export function pickList(input: PickInput, layout: number, at: PickAt): PickList<PickRow> {
  const { face, platform, catalogue, written } = input;
  const setup = face.setups[layout];
  const swapping = Boolean(at.swap);

  if (!setup || at.cell < 0 || at.cell >= setup.look.panels.length) {
    return { sections: [], sizes: [] };
  }

  const old = setup.look.panels[at.cell];

  // a swap names the cell its panel starts from, so a cell another panel covers, or an empty one, has nothing to swap
  if (swapping && (old === ID_EMPTY || owners(setup.look.panels, gridFor(panelsOf(setup.look.layout)))[at.cell] !== at.cell)) {
    return { sections: [], sizes: [] };
  }

  const look = swapping ? without(setup.look, at.cell) : setup.look;
  // a swap frees what the old panel alone held, a reading or a watch number, so the budget is the one the setup
  // has with it gone
  const freed = swapping ? { ...face, setups: face.setups.map((each, index) => (index === layout && each ? { ...each, look } : each)) } : face;
  const oldPanel = swapping ? PANELS.panelOf(face.library, old) : undefined;
  const placed = PANELS.placedIn(face.library, look.panels);
  const onLook = onThisLook({ noun: SETUP_NOUN });
  const rows = panelPickRows<{ cell: number }, ComponentChild>({
    library: face.library,
    catalogue,
    budget: budgetOf(face.library, PANELS.layoutIds(freed), swapping ? input.readingsOf(freed) : written.readings),
    sizes: ORDER,
    spotFor: (size) => {
      const cell = spotOver(look, size, at.cell);

      return cell === null ? null : { cell };
    },
    swapped: swapping ? { plugin: oldPanel ? (oldPanel.id as string) : undefined } : undefined,
    showsComplication: (number) => showsComplication(face.library, placed, number),
    places: (id) => placed.includes(id),
    draw: (panel) => <PluginPicture panel={panel} look={look} />,
    onLook,
  });

  const builtIn = GROUPS.filter((group) => group.name !== COMPLICATIONS && group.name !== PLUGINS && group.name !== ALL).map((group) => {
    const shown: PickRow[] = [];

    ORDER.forEach((size) => {
      offeredAt(shapeOfSize(size), platform)
        .filter((readout) => readout.group === group.name)
        .forEach((readout) => {
          const cell = spotOverId(look, readout.id, at.cell);

          if (cell === null) {
            return;
          }

          // a setup takes one of the face's own readouts once, so one already on is held back the way a plugin
          // panel already on is, and wears the On badge. the panel being swapped is held back as in this slot now
          const own = swapping && readout.id === old;
          const on = look.panels.includes(readout.id);
          const reason = own ? IN_SPOT : on ? onLook : undefined;

          shown.push({ key: 'r' + readout.id, title: readout.name, line: '', size, cell, readout: readout.id, draw: () => <PanelPicture id={readout.id} look={look} />, tile: reason ? null : { kind: 'readout', id: readout.id }, reason });
        });
    });

    return { name: group.name, rows: shown };
  });

  const sections = [{ name: COMPLICATIONS_SECTION, rows: rows.complications as PickRow[] }, { name: PLUGINS_SECTION, rows: rows.plugins as PickRow[] }, ...builtIn];
  const sizes = ORDER.filter((size) => sections.some((section) => section.rows.some((row) => row.size === size)));

  return { sections: sections.filter((section) => section.rows.length > 0), sizes };
}

/**
 * The change a tap on a row sends: the face's own readout placed at its cell, or a complication or a plugin
 * panel placed there through its tile. A placed panel's Swap Panel swaps the old panel for the row's.
 *
 * @param at The cell the picker opened on, and whether it swaps the panel there.
 * @param layout The open setup.
 * @param shown The row tapped.
 * @return The change, or null for a row held back.
 */
export function pickChange(at: PickAt, layout: number, shown: ShownRow): LcarsChange | null {
  const row = shown as PickRow;

  if (!row.tile) {
    return null;
  }

  const what = row.tile.kind === 'readout' ? row.tile.id : row.tile;

  if (at.swap) {
    return { type: 'replace', setup: layout, from: at.cell, cell: row.cell, what, note: SETUP_NOTES.swapped(row.title) };
  }

  if (typeof what === 'number') {
    return { type: 'place', setup: layout, id: what, cell: row.cell };
  }

  return { type: 'placePanel', setup: layout, tile: what, cell: row.cell };
}

// the box each row's picture fits in, in the page's pixels, and the most it is scaled up
const PICTURE_ROOM = { width: 180, height: 64 };
const PICTURE_MOST = 1.5;

/**
 * The picture a row draws, at the watch's proportions for its size, so the rows of a size line up.
 *
 * @param shown The row.
 * @return The picture.
 */
export function pickPicture(shown: ShownRow): ComponentChild {
  const row = shown as PickRow;
  const box = fitBox(SHAPE_BOX[shapeOfSize(row.size)], PICTURE_ROOM, PICTURE_MOST, Math.round);

  return (
    <span class="lp-pick-picture" style={{ width: box.width + 'px', height: box.height + 'px' }}>
      {row.draw()}
    </span>
  );
}

