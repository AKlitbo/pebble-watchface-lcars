/**
 * Specs for what the watch shows while the wearer edits a setup.
 *
 * The page sends a preview with every edit, the same values a save writes, and the watch draws the look
 * whose job is in force. Gridlock's page works the same way: nothing in a preview says which layout is
 * open, and its watch picks the role by the clock. So an edit to the Night setup at noon changes only the
 * Night key, which the watch keeps for tonight, and shows on the page's watch alone. What is worth pinning
 * is that the open setup never reaches the values, that an edit to a setup with a job reaches only that
 * job's keys, and that an edit to a setup with none reaches nothing the watch reads.
 */

import { describe, expect, test } from 'vitest';
import { convert } from '../model/convert';
import type { LcarsChange, LcarsFace } from '../model/doc';
import { lcarsModel } from '../model/model';
import { applyChange } from '../model/apply';
import { writeDoc } from '../../../paf/plugins/settings/app/store/doc';
import { makeShellReducer, startShell } from '../../../paf/plugins/settings/app/store/shell';
import type { ShellState, Toast } from '../../../paf/plugins/settings/app/store/shell';
import { SETUP_COUNT } from '../model/codec';
import { loadExport } from '../testing/fixtures';
import type { OpenAction, OpenState } from '../../../paf/plugins/settings/app/library/open-setup';
import { openAfter, reduceOpen, startOpen } from '../../../paf/plugins/settings/app/library/open-setup';

type State = ShellState<LcarsFace, LcarsChange> & OpenState;

/** The everyday phone: Bridge on Setup 1 by day, the Classic Stardate on Setup 2 at night, Setup 3 a spare. */
function daily(): LcarsFace {
  const face = convert(loadExport('synthetic-daily')).face;

  return applyChange(face, { type: 'start', setup: 2, starter: 'romulan' }).face;
}

/** The keys whose values differ between two parts' saves. */
function keysMoved(before: LcarsFace, after: LcarsFace): string[] {
  const model = lcarsModel();
  const one = writeDoc(model, { settings: {}, face: before }).values;
  const other = writeDoc(model, { settings: {}, face: after }).values;

  return Object.keys(other).filter((key) => JSON.stringify(one[key]) !== JSON.stringify(other[key]));
}

describe('opening a setup', () => {
  /** The page sends a preview only for a new Doc, so opening the Night setup must leave the Doc as it was. */
  test('leaves the Doc as it was, so nothing is sent', () => {
    const reduce = makeShellReducer<LcarsFace, LcarsChange, Toast<LcarsChange>, State, OpenAction>(lcarsModel(), { reduce: (state, action) => reduceOpen(state, action, SETUP_COUNT), after: openAfter });
    const face = daily();
    const state: State = { ...startShell<LcarsFace, LcarsChange, Toast<LcarsChange>>({ settings: {}, face }), ...startOpen(face) };

    const result = reduce(state, { type: 'openSetup', setup: 1 });

    expect([result.open, result.history.now]).toEqual([1, state.history.now]);
  });
});

describe('an edit', () => {
  /** Editing the Night setup at noon must leave the day look alone, or the wrist swaps to tonight's theme at lunch. */
  test('to the Night setup moves only the Night key and the library the phone keeps', () => {
    const face = daily();

    const result = keysMoved(face, applyChange(face, { type: 'theme', setup: 1, theme: 9 }).face);

    expect(result).toEqual(['APPEARANCE_NIGHT_SETUP', 'APPEARANCE_SETUPS']);
  });

  /** An edit to the Day setup is what the wrist shows now, so it has to reach the ordinary keys. */
  test('to the Day setup moves the ordinary keys', () => {
    const face = daily();

    const result = keysMoved(face, applyChange(face, { type: 'theme', setup: 0, theme: 9 }).face);

    expect(result).toEqual(['APPEARANCE_THEME', 'APPEARANCE_SETUPS']);
  });

  /** A setup with no job never reaches the watch, so an edit to it moves only the library the phone keeps. */
  test('to a setup with no job moves only the library the phone keeps', () => {
    const face = daily();

    const result = keysMoved(face, applyChange(face, { type: 'theme', setup: 2, theme: 9 }).face);

    expect(result).toEqual(['APPEARANCE_SETUPS']);
  });
});
