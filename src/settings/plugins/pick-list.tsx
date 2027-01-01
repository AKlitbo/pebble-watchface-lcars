/**
 * LCARS's rows for the picker: what fits over one open cell of the open setup, under the palette's chips in its
 * order, and the change a tap sends. The rows for the complications and the library's plugin panels come from
 * the picker's own builder, which this hands the cell each size would start from.
 */

import type { ComponentChild } from 'preact';
import { budgetOf } from '../../../paf/plugins/settings/app/plugins/budget';
import { fitBox } from '../../../paf/plugins/settings/app/plugins/fit-box';
import { showsComplication } from '../../../paf/plugins/settings/app/plugins/library-edits';
import { COMPLICATIONS_SECTION, PLUGINS_SECTION, panelPickRows } from '../../../paf/plugins/settings/app/plugins/pick-sheet/pick-sheet.ts';
import type { PanelTile } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import type { PickList, PickRow as ShownRow } from '../../../paf/plugins/settings/app/plugins/ports';
import type { Written } from '../../../paf/plugins/settings/app/types';
import type { PanelCatalogue, PanelSize } from '../../../paf/ts/readings/plugin-panels';
import { ALL, COMPLICATIONS, GROUPS, PLUGINS, offeredAt } from '../build/palette';
import { PanelPicture } from '../build/watch.tsx';
import type { PickAt } from '../face';
import type { LcarsChange, LcarsFace } from '../model/doc';
import { layoutIds, placedIn, shapeOfSize } from '../model/plugins';
import { SHAPE_BOX } from './panel-preview';
import { PluginPicture } from './plugin-picture';
import { spotOver, spotOverId } from './spots';

/** One row of the picker: one panel at one size, at the cell it would start from. */
export interface PickRow extends ShownRow {
  cell: number;
  /** The face's own readout it places, or undefined for a complication or a plugin panel. */
  readout?: number;
  tile: PanelTile | number | null;
  /** Draws its picture, which only the rows of the size showing need. */
  draw: () => ComponentChild;
}

/** What the picker's rows read. */
export interface PickInput {
  face: LcarsFace;
  platform: string;
  catalogue: PanelCatalogue;
  written: Written;
}

/** The face's sizes in its order. */
const ORDER: PanelSize[] = ['1x2', '2x2', '1x4', '2x4'];

/**
 * Everything that fits over an open cell, each panel at each size that fits there, under the palette's chips in
 * its order: Complications, Plugins, then the face's own groups. A row that fits but cannot go on says why, so the
 * picker never places what the palette would grey.
 *
 * @param input The part, the watch, the phone's readings, and what the part writes.
 * @param layout The open setup.
 * @param at The open cell.
 * @return The groups with rows, and the sizes that have any.
 */
export function pickList(input: PickInput, layout: number, at: PickAt): PickList<PickRow> {
  const { face, platform, catalogue, written } = input;
  const setup = face.setups[layout];

  if (!setup || at.cell < 0 || at.cell >= setup.look.panels.length) {
    return { sections: [], sizes: [] };
  }

  const look = setup.look;
  const placed = placedIn(face.library, look.panels);
  const rows = panelPickRows<{ cell: number }, ComponentChild>({
    library: face.library,
    catalogue,
    budget: budgetOf(face.library, layoutIds(face), written.readings),
    sizes: ORDER,
    spotFor: (size) => {
      const cell = spotOver(look, size, at.cell);

      return cell === null ? null : { cell };
    },
    swapped: undefined,
    showsComplication: (number) => showsComplication(face.library, placed, number),
    places: (id) => placed.includes(id),
    draw: (panel) => <PluginPicture panel={panel} look={look} />,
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

          // a setup can wear one of the face's own readouts twice, as the palette lets it, so none is held back
          shown.push({ key: 'r' + readout.id, title: readout.name, line: '', size, cell, readout: readout.id, draw: () => <PanelPicture id={readout.id} look={look} />, tile: readout.id });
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
 * panel placed there through its tile.
 *
 * @param layout The open setup.
 * @param shown The row tapped.
 * @return The change, or null for a row held back.
 */
export function pickChange(layout: number, shown: ShownRow): LcarsChange | null {
  const row = shown as PickRow;

  if (row.tile === null || row.tile === undefined) {
    return null;
  }

  if (typeof row.tile === 'number') {
    return { type: 'place', setup: layout, id: row.tile, cell: row.cell };
  }

  return { type: 'placePanel', setup: layout, tile: row.tile, cell: row.cell };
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

