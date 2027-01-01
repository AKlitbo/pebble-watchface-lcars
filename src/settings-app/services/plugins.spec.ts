/**
 * Specs for the Plugin panel id rules in LCARS's part.
 *
 * A placed Plugin panel is only an id in a setup code or a panel list, 108 to 171, holding its shape and its
 * watch number, and READINGS_PANELS holds one record for each number. The watch draws whatever record the
 * number picks, so every rule here is about the page and the watch agreeing on which panel a cell is: a
 * place, a swap, and a clear in apply, the code a save writes, a code that leaves or enters the phone, a
 * 2.1.1 save with no library, a library rebuilt from what the watch kept, and a delete from the library.
 */

import { describe, expect, test } from 'vitest';
import type { LibraryPanel } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import { PANEL_FIELDS } from '../../../paf/ts/readings/plugin-panels';
import { readReadingsPanels } from '../../../paf/ts/pkjs/wire';
import { LIBRARY_KEY } from '../../../paf/plugins/settings/app/plugins/numbered-panels';
import { exportCode } from './apply';
import { hubPanel, loadExport } from '../testing/fixtures';
import { applyChange } from './apply';
import { convert } from './convert';
import type { LcarsChange, LcarsFace } from '../models/doc';
import { ID_EMPTY, ID_HEART, ID_STEPS, LAYOUT_TACTICAL, SLOT_LB, SLOT_LT, SLOT_RT } from '../models/geometry';
import type { Shape } from '../models/geometry';
import { lcarsModel } from './model';
import { PANELS, SHAPE_ROOM, SHAPE_SIZES } from './plugins';
import { codeOf } from './setup-look';

const MODEL = lcarsModel();

/** A plugin panel at a size, with no number yet. */
const panel = (id: string, size: LibraryPanel['size'] = '1x2') => hubPanel(id, size);

/** A fresh install's part, Setup 1 on Stardate doing Day, with plugin panels in its library. */
function withLibrary(...library: LibraryPanel[]): LcarsFace {
  return { ...convert(loadExport('synthetic-fresh-install')).face, library };
}

/** The part after a run of changes, each made on what the last left. */
function after(face: LcarsFace, ...changes: LcarsChange[]): LcarsFace {
  return changes.reduce((part, change) => applyChange(part, change).face, face);
}

/** A setup's cells. */
function cellsOf(face: LcarsFace, setup: number): number[] {
  const held = face.setups[setup];

  if (!held) {
    throw new Error('setup ' + setup + ' is empty');
  }

  return held.look.panels;
}

/** Everything the save writes, which a spec reads back. */
function written(face: LcarsFace): Record<string, unknown> {
  return MODEL.write(face, {}, null).values;
}

describe('the field room', () => {
  /** The editor sizes a panel's fields by PANEL_FIELDS and the watch draws by plugin_id_room, so a mismatch drops a field on the wrist. */
  test.each(['single', 'tall', 'wide', 'full'] as Shape[])('gives a %s panel the fields the watch draws', (shape) => {
    const result = PANEL_FIELDS[SHAPE_SIZES[shape]];

    expect(result).toBe(SHAPE_ROOM[shape]);
  });
});

describe('placing a plugin panel', () => {
  /** The id is the only thing the code keeps, so its shape and number have to be the panel's or the watch draws another. */
  test('writes the tall id for the panel\'s watch number', () => {
    const face = withLibrary(panel('p1'), panel('p2', '2x2'));

    const result = cellsOf(after(face, { type: 'placePanel', setup: 0, tile: { kind: 'plugin', panel: 'p1' }, cell: SLOT_RT }, { type: 'placePanel', setup: 0, tile: { kind: 'plugin', panel: 'p2' }, cell: SLOT_LT }), 0);

    expect(result).toEqual([125, ID_EMPTY, 108, ID_STEPS]);
  });

  /** Two copies of one panel on a setup read the same slots, so the second only shows the same reading twice. */
  test('turns away a second copy on the same setup', () => {
    const face = after(withLibrary(panel('p1')), { type: 'placePanel', setup: 0, tile: { kind: 'plugin', panel: 'p1' }, cell: SLOT_RT });

    const result = applyChange(face, { type: 'placePanel', setup: 0, tile: { kind: 'plugin', panel: 'p1' }, cell: SLOT_LB });

    expect(result).toEqual({ face, note: 'Already on this setup.' });
  });

  /** A panel on two setups is one record on the watch, so it has to keep one number on both. */
  test('keeps one watch number for a panel placed on two setups', () => {
    const face = after(withLibrary(panel('p1'), panel('p2')), { type: 'copySetup', setup: 1, from: 0 }, { type: 'placePanel', setup: 0, tile: { kind: 'plugin', panel: 'p2' }, cell: SLOT_RT }, { type: 'placePanel', setup: 1, tile: { kind: 'plugin', panel: 'p1' }, cell: SLOT_RT }, { type: 'placePanel', setup: 1, tile: { kind: 'plugin', panel: 'p2' }, cell: SLOT_LB });

    const result = [cellsOf(face, 0)[SLOT_RT], cellsOf(face, 1)[SLOT_RT], cellsOf(face, 1)[SLOT_LB]];

    expect(result).toEqual([108, 109, 108]);
  });

  /** A bare Plugin panel id names whatever panel holds its number, so only a tile, which numbers its panel, may place one. */
  test('refuses a bare plugin panel id', () => {
    const face = withLibrary(panel('p1'));

    const result = applyChange(face, { type: 'place', setup: 0, id: 108, cell: SLOT_RT }).face;

    expect(result).toBe(face);
  });

  /** The rails draw the face's own readouts, and a Plugin panel id there would draw nothing the page could show. */
  test('refuses a plugin panel id as a gauge', () => {
    const face = after(withLibrary(), { type: 'layout', setup: 0, layout: 3 });

    const result = applyChange(face, { type: 'gauge', setup: 0, side: 'left', id: 108 }).face;

    expect(result).toBe(face);
  });
});

describe('moving a plugin panel', () => {
  /** A swap moves the id, so the panel and the readout it traded with each keep their own number. */
  test('swaps a plugin panel with a built-in one', () => {
    const face = after(withLibrary(panel('p1')), { type: 'placePanel', setup: 0, tile: { kind: 'plugin', panel: 'p1' }, cell: SLOT_RT }, { type: 'place', setup: 0, id: ID_HEART, cell: SLOT_LT });

    const result = cellsOf(applyChange(face, { type: 'swap', setup: 0, from: SLOT_RT, to: SLOT_LT }).face, 0);

    expect([result[SLOT_LT], result[SLOT_RT]]).toEqual([108, ID_HEART]);
  });

  /** A clear has to empty a plugin panel's cells like any other, or the code keeps a number nothing shows. */
  test('clears a plugin panel off its cell', () => {
    const face = after(withLibrary(panel('p1')), { type: 'placePanel', setup: 0, tile: { kind: 'plugin', panel: 'p1' }, cell: SLOT_RT });

    const result = cellsOf(applyChange(face, { type: 'clear', setup: 0, cell: SLOT_RT }).face, 0)[SLOT_RT];

    expect(result).toBe(ID_EMPTY);
  });
});

describe('the save', () => {
  /** The Night code is what look.c reads, so its plugin id has to pick the record READINGS_PANELS holds for that panel. */
  test('writes a role\'s code under the number its record holds', () => {
    const face = after(withLibrary(panel('p1'), panel('p2', '2x2')), { type: 'copySetup', setup: 1, from: 0 }, { type: 'role', role: 'night', setup: 1 }, { type: 'placePanel', setup: 1, tile: { kind: 'plugin', panel: 'p2' }, cell: SLOT_LT });
    const values = written(face);

    const result = { night: values.APPEARANCE_NIGHT_SETUP, record: readReadingsPanels(values.READINGS_PANELS)[0] };

    expect(result).toEqual({ night: '0,0,0,72,64,72|124,20,0,1', record: expect.objectContaining({ fields: 1, firstSlot: 0 }) });
  });

  /** A setup with no job still names its panels by number, so they keep a record and count against the 16 readings. */
  test('counts the readings of a panel on a setup with no job', () => {
    const face = after(withLibrary(panel('p1')), { type: 'copySetup', setup: 2, from: 0 }, { type: 'placePanel', setup: 2, tile: { kind: 'plugin', panel: 'p1' }, cell: SLOT_RT });

    const result = MODEL.write(face, {}, null).readings;

    expect(result).toBe(1);
  });

  /**
   * A Plugin panel the Day setup wore on a family it moved off is nowhere the watch draws, so it takes no reading
   * and the family's key goes out as it came in.
   */
  test('counts no panel the Day setup left on another family', () => {
    const face = after(withLibrary(panel('p1')), { type: 'placePanel', setup: 0, tile: { kind: 'plugin', panel: 'p1' }, cell: SLOT_RT }, { type: 'layout', setup: 0, layout: LAYOUT_TACTICAL });

    const result = { readings: MODEL.write(face, {}, null).readings, stardate: written(face).APPEARANCE_SLOT_RIGHT_TOP };

    expect(result).toEqual({ readings: 0, stardate: '0' });
  });

  /** Seventeen panels need seventeen numbers, and the watch has sixteen, so the save is refused rather than drop one. */
  test('refuses a save past the 16 readings', () => {
    const library = [0, 1, 2, 3, 4, 5].map((index) => {
      const made = panel('t' + index, '2x2');

      return { ...made, from: { ...(made.from as NonNullable<LibraryPanel['from']>), fields: ['a', 'b', 'c'] } };
    });
    const place = (setup: number, index: number, cell: number): LcarsChange => ({ type: 'placePanel', setup, tile: { kind: 'plugin', panel: 't' + index }, cell });
    const face = after(withLibrary(...library), { type: 'layout', setup: 0, layout: LAYOUT_TACTICAL }, place(0, 0, 0), place(0, 1, 4), place(0, 2, 8), { type: 'copySetup', setup: 1, from: 0 }, place(1, 3, 2), place(1, 4, 6), place(1, 5, 10));

    const result = MODEL.write(face, {}, null);

    expect({ readings: result.readings, refused: result.refused }).toEqual({ readings: 18, refused: 'Too many readings to save. Remove a reading or a plugin panel.' });
  });

  /** A save read back has to give the same panels on the same cells, or the second open of the page moves them. */
  test('reads back the plugin panels it wrote', () => {
    const face = after(withLibrary(panel('p1'), panel('p2', '2x2')), { type: 'placePanel', setup: 0, tile: { kind: 'plugin', panel: 'p2' }, cell: SLOT_LT }, { type: 'placePanel', setup: 0, tile: { kind: 'plugin', panel: 'p1' }, cell: SLOT_RT });

    const result = MODEL.read(written(face), { sections: [], pluginKinds: {} } as never, 'emery', null).face;

    expect({ cells: cellsOf(result, 0), ids: PANELS.layoutIds(result)[0] }).toEqual({ cells: cellsOf(face, 0), ids: ['p2', 'p1'] });
  });
});

describe('a code leaving or entering the phone', () => {
  /** Another phone's library numbers its panels its own way, so an exported plugin id would draw a stranger's panel there. */
  test('leaves plugin panels out of a setup export', () => {
    const face = after(withLibrary(panel('p1')), { type: 'placePanel', setup: 0, tile: { kind: 'plugin', panel: 'p1' }, cell: SLOT_RT });

    const result = exportCode((face.setups[0] as NonNullable<LcarsFace['setups'][0]>).look);

    expect(result).toBe('0,0,0,72,64,72|23,20,20,1');
  });

  /** A pasted code's plugin ids name the other phone's numbers, so they read as empty rather than as one of this phone's panels. */
  test('reads a pasted code\'s plugin panels as empty', () => {
    const face = withLibrary({ ...panel('p1'), number: 1 });

    const result = cellsOf(applyChange(face, { type: 'importSetup', setup: 1, code: '0,1,0,72,64,72|108,20,0,1' }).face, 1);

    expect(result).toEqual([ID_EMPTY, ID_EMPTY, 0, 1]);
  });
});

describe('reading the saved settings', () => {
  /** A 2.1.1 Clay save holds no library, so the converter reads no plugin panels and the first save writes an empty library. */
  test('reads a 2.1.1 save with an empty library', () => {
    const result = MODEL.read(loadExport('synthetic-tactical-roles'), { sections: [], pluginKinds: {} } as never, 'emery', null).face;

    expect({ library: result.library, ids: PANELS.layoutIds(result).flat() }).toEqual({ library: [], ids: [] });
  });

  /**
   * A family key the Day setup does not use is only written back, and a Plugin panel left there would hold a watch
   * number and a reading for a list the watch never draws.
   */
  test('reads a Plugin panel on another family\'s key as empty', () => {
    const face = after(withLibrary(panel('p1')), { type: 'placePanel', setup: 0, tile: { kind: 'plugin', panel: 'p1' }, cell: SLOT_RT });
    const values = { ...written(face), APPEARANCE_SLOTS_TACTICAL: '84,20,20,20,108,20,0,1,85,20,20,20' };

    const result = MODEL.read(values, { sections: [], pluginKinds: {} } as never, 'emery', null).face;

    expect({ tactical: result.families.tactical[4], readings: MODEL.write(result, {}, null).readings }).toEqual({ tactical: ID_EMPTY, readings: 1 });
  });

  /** A number no library panel holds has no record on the watch, so the page shows the cell empty as the watch does. */
  test('reads a plugin id with no library panel as empty', () => {
    const values = { ...loadExport('synthetic-fresh-install'), APPEARANCE_SLOT_RIGHT_TOP: '108' };

    const result = cellsOf(MODEL.read(values, { sections: [], pluginKinds: {} } as never, 'emery', null).face, 0)[SLOT_RT];

    expect(result).toBe(ID_EMPTY);
  });
});

describe('a library rebuilt from what the watch kept', () => {
  /** A panel from before the controls went would keep a custom header and colours the watch never draws and the editor cannot reach. */
  test('brings each panel back at the header, border, and colours a new one starts with', () => {
    const own = { ...panel('p1'), header: 'own' as const, ownText: 'DEN', border: false, colours: { accent: '#00AA55', value: '#FF0000', icon: 'theme', sub: 'theme', background: '#000055' } };
    const face = after(withLibrary(own), { type: 'placePanel', setup: 0, tile: { kind: 'plugin', panel: 'p1' }, cell: SLOT_RT });
    const values = { ...written(face), [LIBRARY_KEY]: '' };

    const result = MODEL.read(values, { sections: [], pluginKinds: {} } as never, 'emery', null).face.library.map((each) => ({ header: each.header, ownText: each.ownText, border: each.border, colours: each.colours }));

    expect(result).toEqual([{ header: 'name', ownText: '', border: true, colours: { accent: 'theme', value: 'theme', icon: 'theme', sub: 'theme', background: 'theme' } }]);
  });
});

describe('deleting a library panel', () => {
  /** A deleted panel's number goes to the next panel placed, so a list still naming it would show that one instead. */
  test('takes it off every setup', () => {
    const face = after(withLibrary(panel('p1')), { type: 'placePanel', setup: 0, tile: { kind: 'plugin', panel: 'p1' }, cell: SLOT_RT }, { type: 'copySetup', setup: 1, from: 0 }, { type: 'layout', setup: 0, layout: LAYOUT_TACTICAL });

    const result = after(face, { type: 'deletePanel', id: 'p1' });

    expect({ setup: cellsOf(result, 1)[SLOT_RT], code: codeOf((result.setups[1] as NonNullable<LcarsFace['setups'][1]>).look) }).toEqual({ setup: ID_EMPTY, code: '0,0,0,72,64,72|23,20,20,1' });
  });
});

describe('saving into the library', () => {
  /** The cells find their panel by its number, so a save from a copy carrying none would take the panel off every setup. */
  test('keeps the page\'s number when the editor\'s copy carries none', () => {
    const face = after(withLibrary(panel('p1')), { type: 'placePanel', setup: 0, tile: { kind: 'plugin', panel: 'p1' }, cell: SLOT_RT });

    const result = after(face, { type: 'savePanel', panel: { ...panel('p1'), name: 'Den' } });

    expect({ name: result.library[0].name, cell: cellsOf(result, 0)[SLOT_RT], ids: PANELS.layoutIds(result)[0] }).toEqual({ name: 'Den', cell: 108, ids: ['p1'] });
  });

  /** An imported panel's number belongs to the library it left, so taking it would put it on a placed panel's cells. */
  test('brings a panel new to the library in with no number', () => {
    const face = after(withLibrary(panel('p1')), { type: 'placePanel', setup: 0, tile: { kind: 'plugin', panel: 'p1' }, cell: SLOT_RT });

    const result = after(face, { type: 'library', library: [...face.library, { ...panel('p2'), number: 1 }], note: 'Took 1 panel.' });

    expect({ cell: PANELS.layoutIds(result)[0], number: result.library[1].number }).toEqual({ cell: ['p1'], number: undefined });
  });

  /** A panel a new library leaves out would leave its number on the cells, to be drawn as the next panel numbered so. */
  test('takes a panel a new library leaves out off every setup', () => {
    const face = after(withLibrary(panel('p1')), { type: 'placePanel', setup: 0, tile: { kind: 'plugin', panel: 'p1' }, cell: SLOT_RT });

    const result = cellsOf(after(face, { type: 'library', library: [panel('p2')], note: '' }), 0)[SLOT_RT];

    expect(result).toBe(ID_EMPTY);
  });
});
