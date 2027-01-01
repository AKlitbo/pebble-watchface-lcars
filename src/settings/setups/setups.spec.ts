/**
 * Specs for the Setups sheet and pill.
 *
 * The sheet is the plugin's, so what is worth pinning is what LCARS hands it. The names have to say which
 * setup the wearer is editing and what it does on the watch, or they edit the Night setup thinking it is
 * the Day one. A control the model would refuse has to say why rather than do nothing. An export has to
 * leave the Plugin panels out, since their numbers name panels in this phone's library. And each control
 * has to make exactly one undo step, so Undo never takes back two things or nothing.
 */

import { describe, expect, test } from 'vitest';
import config from '../../pkjs/config';
import { applyChange } from '../model/apply';
import { LAYOUT_TACTICAL } from '../model/geometry';
import { convert } from '../model/convert';
import type { LcarsChange, LcarsFace } from '../model/doc';
import { NONE } from '../model/library';
import { lcarsModel } from '../model/model';
import { codeOf } from '../model/write';
import { NIGHT_MODE } from '../../../paf/ts/clay/night-schedule-rows';
import { switcherOf } from '../../../paf/plugins/settings/app/library/role-library';
import { readPage } from '../../../paf/plugins/settings/app/rows/page';
import { rowsShown } from '../../../paf/plugins/settings/app/rows/settings-rows/settings-rows';
import { writeDoc } from '../../../paf/plugins/settings/app/store/doc';
import { makeShellReducer, startShell } from '../../../paf/plugins/settings/app/store/shell';
import type { ShellAction, ShellState, Toast } from '../../../paf/plugins/settings/app/store/shell';
import { loadExport } from '../testing/fixtures';
import type { OpenAction } from './open';
import { NOT_A_CODE, SETUP_NOUN, entriesOf, exportCode, pillLabel, readImport, setupName, setupRows, setupsView, STARTER_CHOICES } from './setups';

/** The everyday phone: Bridge on Setup 1 by day, the Classic Stardate on Setup 2 at night, the rest empty. */
function daily(): LcarsFace {
  return convert(loadExport('synthetic-daily')).face;
}

/** The setups' view over a part, with every change and action it makes written down. */
function viewOf(face: LcarsFace, open: number) {
  const changes: LcarsChange[] = [];
  const actions: (ShellAction<LcarsFace, LcarsChange> | OpenAction)[] = [];
  const view = setupsView({ face, open, change: (change) => changes.push(change), dispatch: (action) => actions.push(action) });

  return { view, changes, actions };
}

/** The shell's reducer over LCARS's model, with no page state of its own. */
const reduce = makeShellReducer(lcarsModel(), { reduce: (state: ShellState<LcarsFace, LcarsChange>) => state });

describe('the names', () => {
  /** An unnamed setup is called by its look, which is how the Clay page named it and how the watch shows it. */
  test('calls an unnamed setup by its look', () => {
    const face = daily();

    const result = setupName(face, 1);

    expect(result).toBe('Stardate, Classic');
  });

  /** The pill is the one place on Build that says which setup is open and what it does on the watch. */
  test('puts the open setup and its jobs on the pill', () => {
    const face = { ...daily(), quiet: 1 };

    const result = pillLabel(face, 1);

    expect(result).toEqual({ name: 'Stardate, Classic', roles: 'Night, Quiet' });
  });

  /** A setup with a look but no job and no name is not empty, so calling it Empty would hide a setup the wearer built. */
  test('tags an unnamed setup with no job Spare and one with nothing in it Empty', () => {
    const face = applyChange(daily(), { type: 'start', setup: 2, starter: 'klingon' }).face;

    const result = switcherOf(face, entriesOf(face), SETUP_NOUN, 0).map((item) => item.tags);

    expect(result).toEqual([['Day'], ['Night'], ['Spare'], ['Empty'], ['Empty']]);
  });

  /** Building another setup starts from the Day one, so that is what Replace With offers to copy, by its name. */
  test('offers a copy of the Day setup by its name', () => {
    const { view } = viewOf(daily(), 3);

    const result = view.copyName;

    expect(result).toBe('Bridge');
  });

  /** The Name box shows what an unnamed setup goes by, its look's name, rather than a number the wearer never sees. */
  test('shows an unnamed setup by its look in the Name box', () => {
    const { view } = viewOf(daily(), 1);

    const result = view.placeholder;

    expect(result).toBe('Stardate, Classic');
  });
});

describe('Replace With', () => {
  /**
   * Replace With swaps the whole setup, so it lists whole looks by name. A bare Klingon read as a frame style
   * to pick, and Tactical's six presets under it buried the starters, so the presets sit on the Presets tab.
   */
  test('offers a full setup the frame style starters by their whole look alone', () => {
    const face = applyChange(daily(), { type: 'layout', setup: 1, layout: LAYOUT_TACTICAL }).face;
    const { view } = viewOf(face, 1);

    const result = (view.starterGroups || []).flatMap((group) => group.starters);

    expect(result).toEqual([
      { id: 'starfleet', name: 'Starfleet Stardate' },
      { id: 'klingon', name: 'Klingon Stardate' },
      { id: 'romulan', name: 'Romulan Stardate' },
    ]);
  });

  /** The names are LCARS's own, so each id under them still has to be a starter the model takes, or the button does nothing. */
  test.each(STARTER_CHOICES.map((choice) => choice.id))('makes %s a starter the model takes', (id) => {
    const face = daily();

    const result = applyChange(face, { type: 'start', setup: 3, starter: id }).face;

    expect(result).not.toBe(face);
  });

  /** A starter replaces the whole setup in one change, so one Undo puts the old setup back. */
  test('replaces the open setup with a starter', () => {
    const { view, changes } = viewOf(daily(), 1);

    view.start('klingon');

    expect(changes).toEqual([{ type: 'start', setup: 1, starter: 'klingon' }]);
  });
});

describe('the controls', () => {
  /** Opening a setup is page state, so it must not reach the model as a change and take an undo step. */
  test('opens a setup without changing anything', () => {
    const { view, changes, actions } = viewOf(daily(), 0);

    view.openEntry(2);

    expect([changes, actions]).toEqual([[], [{ type: 'openSetup', setup: 2 }]]);
  });

  /**
   * The model refuses a name or a job on an empty setup and Clear on the Day one, so without the flag the sheet's
   * Name, Night, and Clear would look live and then do nothing.
   */
  test('has the sheet hold back what an empty setup and the Day setup cannot take', () => {
    const { view } = viewOf(daily(), 3);

    const result = view.emptyHoldsNothing;

    expect(result).toBe(true);
  });

  /** Taking Night off is a job given to none, which an empty open setup must not stand in the way of. */
  test('takes Night off from an empty setup', () => {
    const { view, changes } = viewOf(daily(), 3);

    view.setRole('night', NONE);

    expect(changes).toEqual([{ type: 'role', role: 'night', setup: NONE }]);
  });

  /** The setup's sharing opens in the sheet's place and comes back to it, holding the open setup's code. */
  test('opens the export with the open setup code and the sheet to come back to', () => {
    const face = daily();
    const { view, actions } = viewOf(face, 1);

    view.exportEntry();

    expect(actions).toEqual([{ type: 'sheet', sheet: 'setup-export', exportText: '0,0,0,72,64,72|23,20,0,1', back: 'setups' }]);
  });
});

describe('sharing', () => {
  /** A Plugin panel's number names a panel in this phone's library, so on another phone it would show the wrong one. */
  test('leaves Plugin panels out of an export', () => {
    const look = { ...daily().setups[1].look, panels: [23, 20, 120, 1] };

    const result = exportCode(look);

    expect(result).toBe('0,0,0,72,64,72|23,20,20,1');
  });

  /** A paste that is not a code has to say so, or the sheet closes and the wearer thinks it went in. */
  test('turns away text that is not a setup code', () => {
    const result = readImport(daily(), 2, 'Bridge');

    expect(result).toEqual({ change: null, words: NOT_A_CODE });
  });

  /** A good code lands on the open setup, the one the wearer is looking at. */
  test('puts a pasted code on the open setup', () => {
    const face = daily();
    const read = readImport(face, 3, ' 0,9,0,72,64,72|23,20,0,1 ');

    const result = codeOf(applyChange(face, read.change).face.setups[3].look);

    expect(result).toBe('0,9,0,72,64,72|23,20,0,1');
  });
});

describe('one undo step', () => {
  /** A job change is one step, so one Undo puts the job back where it was and nothing else. */
  test('takes back a job change with one undo', () => {
    const start = startShell<LcarsFace, LcarsChange, Toast<LcarsChange>>({ settings: {}, face: daily() });
    const moved = reduce(start, { type: 'change', change: { type: 'role', role: 'quiet', setup: 1 } });

    const result = reduce(moved, { type: 'undo' });

    expect([moved.history.past.length, result.history.now]).toEqual([1, start.history.now]);
  });

  /** A space typed after a name trims back to the same name, which would leave an undo step that does nothing. */
  test('takes no step for a name that trims back to the one it has', () => {
    const face = daily();

    const result = applyChange(face, { type: 'rename', setup: 0, name: 'Bridge ' });

    expect(result.face).toBe(face);
  });

  /** Giving Night to the setup that already has it would leave an undo step that does nothing. */
  test('takes no step for a job given to the setup that has it', () => {
    const face = daily();

    const result = applyChange(face, { type: 'role', role: 'night', setup: 1 });

    expect(result.face).toBe(face);
  });
});

describe('the rows under Use For', () => {
  /** The page as the phone folds it on emery, with the model's builders kept off the rows. */
  function page() {
    return readPage(config, 'emery', ['consolePicker', 'slotBuilder', 'setupLibrary', 'themePreview']);
  }

  /** The night schedule sits with the job it decides, so the sheet has to find it on the folded page. */
  test('takes the night schedule from the Saved Setups section', () => {
    const result = setupRows(page().sections).rows.map((row) => row.key);

    expect(result).toEqual(['APPEARANCE_NIGHT_MODE', 'APPEARANCE_NIGHT_START', 'APPEARANCE_NIGHT_END']);
  });

  /**
   * The swap row always shows, as Gridlock's does, so a wearer sees when Night would come before picking a Night
   * setup. It starts on Never, so the two times wait until the wearer picks when night comes.
   */
  test('always shows the swap row, and its times only once night comes', () => {
    const rows = setupRows(page().sections);
    const face = daily();
    const off = applyChange(face, { type: 'role', role: 'night', setup: NONE }).face;
    const shownFor = (part: LcarsFace, mode: number) => rowsShown(rows, writeDoc(lcarsModel(), { settings: { APPEARANCE_NIGHT_MODE: mode }, face: part }).values).length;

    const result = [shownFor(face, NIGHT_MODE.never), shownFor(face, NIGHT_MODE.sun), shownFor(off, NIGHT_MODE.never), shownFor(off, NIGHT_MODE.sun)];

    expect(result).toEqual([1, 3, 1, 3]);
  });
});
