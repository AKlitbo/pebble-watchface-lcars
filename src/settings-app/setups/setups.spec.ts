/**
 * Specs for the setups LCARS hands the settings plugin's Setups sheet and pill.
 *
 * The sheet and its changes are the plugin's, so what is worth pinning is LCARS's rules. The names have to say
 * which setup the wearer is editing, or they edit the Night setup thinking it is the Day one. Each starter has to
 * be one the model takes, or Replace With does nothing. An export has to leave the Plugin panels out, since their
 * numbers name panels in this phone's library, and an import has to read them as empty.
 */

import { describe, expect, test } from 'vitest';
import { SETUP_RULES, applyChange, exportCode } from '../model/apply';
import { LAYOUT_TACTICAL } from '../model/geometry';
import { convert } from '../model/convert';
import type { LcarsFace } from '../model/doc';
import { codeOf } from '../model/look';
import { fullSetupName, setupName, setupsView } from '../../../paf/plugins/settings/app/library/setups';
import type { SetupChange } from '../../../paf/plugins/settings/app/library/setups';
import type { ShellAction } from '../../../paf/plugins/settings/app/store/shell';
import { loadExport } from '../testing/fixtures';
import type { OpenAction } from '../../../paf/plugins/settings/app/library/open-setup';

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

  /** A pasted Plugin panel names another phone's number, so it comes in as an empty cell rather than this phone's panel. */
  test('reads a pasted code\'s Plugin panels as empty', () => {
    const face = daily();

    const result = codeOf(applyChange(face, { type: 'importSetup', setup: 3, code: '0,9,0,72,64,72|23,20,120,1' }).face.setups[3].look);

    expect(result).toBe('0,9,0,72,64,72|23,20,20,1');
  });
});
