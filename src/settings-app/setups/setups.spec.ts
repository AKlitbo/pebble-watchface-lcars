/**
 * Specs for the setups LCARS hands the settings plugin's Setups sheet and pill.
 *
 * The sheet and its changes are the plugin's, so what is worth pinning is LCARS's rules. The names have to say
 * which setup the wearer is editing, or they edit the Night setup thinking it is the Day one. Each starter has to
 * be one the model takes, or Replace With does nothing. An export has to leave the Plugin panels out, since their
 * numbers name panels in this phone's library, and an import has to say when a paste is not an LCARS code.
 */

import { describe, expect, test } from 'vitest';
import config from '../../pkjs/config';
import { SETUP_RULES, applyChange, exportCode } from '../model/apply';
import { LAYOUT_TACTICAL } from '../model/geometry';
import { convert } from '../model/convert';
import type { LcarsChange, LcarsFace } from '../model/doc';
import { ROLE_NONE } from '../../../paf/plugins/settings/app/library/role-library';
import { lcarsModel } from '../model/model';
import { codeOf } from '../model/look';
import { NIGHT_MODE } from '../../../paf/ts/clay/night-schedule-rows';
import { fullSetupName, readSetupImport, setupName, setupRows, setupsView } from '../../../paf/plugins/settings/app/library/setups';
import type { SetupChange } from '../../../paf/plugins/settings/app/library/setups';
import { readPage } from '../../../paf/plugins/settings/app/rows/page';
import { rowsShown } from '../../../paf/plugins/settings/app/rows/settings-rows/settings-rows';
import { writeDoc } from '../../../paf/plugins/settings/app/store/doc';
import type { ShellAction } from '../../../paf/plugins/settings/app/store/shell';
import { loadExport } from '../testing/fixtures';
import type { OpenAction } from '../../../paf/plugins/settings/app/library/open-setup';
import { KEPT_TYPES } from '../sections';

/** The everyday phone: Bridge on Setup 1 by day, the Classic Stardate on Setup 2 at night, the rest empty. */
function daily(): LcarsFace {
  return convert(loadExport('synthetic-daily')).face;
}

/** The setups' view over a part, with every action it makes written down. */
function viewOf(face: LcarsFace, open: number) {
  const actions: (ShellAction<LcarsFace, SetupChange> | OpenAction)[] = [];
  const view = setupsView(SETUP_RULES, { face, open, change: () => undefined, dispatch: (action) => actions.push(action) });

  return { view, actions };
}

describe('the names', () => {
  /**
   * An unnamed setup is called by its layout. The pill has room for about one word on a 360 px phone, so a
   * longer name shows as its first word and three dots.
   */
  test('calls an unnamed setup by its layout', () => {
    const face = daily();

    const result = setupName(SETUP_RULES, face, 1);

    expect(result).toBe('Stardate');
  });

  /**
   * A plugin page's list and the placed toast name an unnamed setup in full. Two unnamed setups on one layout
   * share the pill's short name, so the list would read Stardate twice and the wearer could not tell them apart.
   */
  test('names an unnamed setup in full for lists and toasts', () => {
    const face = daily();

    const result = fullSetupName(SETUP_RULES, face, 1);

    expect(result).toBe('Stardate, Classic');
  });

  /** Building another setup starts from the Day one, so that is what Replace With offers to copy, by its name. */
  test('offers a copy of the Day setup by its name', () => {
    const { view } = viewOf(daily(), 3);

    const result = view.copyName;

    expect(result).toBe('Bridge');
  });

  /** The Name box shows what an unnamed setup goes by, its layout's name, rather than a number the wearer never sees. */
  test('shows an unnamed setup by its layout in the Name box', () => {
    const { view } = viewOf(daily(), 1);

    const result = view.placeholder;

    expect(result).toBe('Stardate');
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

    const result = view.starters;

    expect(result).toEqual([
      { id: 'starfleet', name: 'Starfleet Stardate' },
      { id: 'klingon', name: 'Klingon Stardate' },
      { id: 'romulan', name: 'Romulan Stardate' },
    ]);
  });

  /** The names are LCARS's own, so each id under them still has to be a starter the model takes, or the button does nothing. */
  test.each(SETUP_RULES.starters.map((choice) => choice.id))('makes %s a starter the model takes', (id) => {
    const face = daily();

    const result = applyChange(face, { type: 'start', setup: 3, starter: id }).face;

    expect(result).not.toBe(face);
  });
});

describe('sharing', () => {
  /** A Plugin panel's number names a panel in this phone's library, so on another phone it would show the wrong one. */
  test('leaves Plugin panels out of an export', () => {
    const look = { ...daily().setups[1].look, panels: [23, 20, 120, 1] };

    const result = exportCode(look);

    expect(result).toBe('0,0,0,72,64,72|23,20,20,1');
  });

  /** The export sheet opens holding the open setup's code, the one the wearer is looking at. */
  test('opens the export with the open setup\'s code', () => {
    const { view, actions } = viewOf(daily(), 1);

    view.exportEntry();

    expect(actions).toEqual([{ type: 'sheet', sheet: 'setup-export', exportText: '0,0,0,72,64,72|23,20,0,1', back: 'setups' }]);
  });

  /** A paste that is not a code has to say so, or the sheet closes and the wearer thinks it went in. */
  test('turns away text that is not a setup code', () => {
    const result = readSetupImport(SETUP_RULES, daily(), 2, 'Bridge');

    expect(result).toEqual({ change: null, words: 'The text is not a setup code exported from LCARS Stardate.' });
  });

  /** A good code lands on the open setup, the one the wearer is looking at. */
  test('puts a pasted code on the open setup', () => {
    const face = daily();
    const read = readSetupImport(SETUP_RULES, face, 3, ' 0,9,0,72,64,72|23,20,0,1 ');

    const result = codeOf(applyChange(face, read.change as LcarsChange).face.setups[3].look);

    expect(result).toBe('0,9,0,72,64,72|23,20,0,1');
  });

  /** A pasted Plugin panel names another phone's number, so it comes in as an empty cell rather than this phone's panel. */
  test('reads a pasted code\'s Plugin panels as empty', () => {
    const face = daily();

    const result = codeOf(applyChange(face, { type: 'importSetup', setup: 3, code: '0,9,0,72,64,72|23,20,120,1' }).face.setups[3].look);

    expect(result).toBe('0,9,0,72,64,72|23,20,20,1');
  });
});

describe('the rows under Use For', () => {
  /** The page as the phone folds it on emery, with the model's builders kept off the rows. */
  function page() {
    return readPage(config, 'emery', KEPT_TYPES);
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
    const off = applyChange(face, { type: 'role', role: 'night', setup: ROLE_NONE }).face;
    const shownFor = (part: LcarsFace, mode: number) => rowsShown(rows, writeDoc(lcarsModel(), { settings: { APPEARANCE_NIGHT_MODE: mode }, face: part }).values).length;

    const result = [shownFor(face, NIGHT_MODE.never), shownFor(face, NIGHT_MODE.sun), shownFor(off, NIGHT_MODE.never), shownFor(off, NIGHT_MODE.sun)];

    expect(result).toEqual([1, 3, 1, 3]);
  });
});
