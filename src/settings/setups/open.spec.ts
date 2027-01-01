/**
 * Specs for the open setup.
 *
 * Every Build and Look edit lands in the open setup, so a wrong one sends an edit to a setup the wearer
 * is not looking at. What is worth pinning is that an undo or a redo opens the setup it changed, since a
 * step on a setup out of view looks like it did nothing, and that a step that moves only a job stays put.
 */

import { describe, expect, test } from 'vitest';
import { applyChange } from '../model/apply';
import { convert } from '../model/convert';
import type { LcarsChange, LcarsFace } from '../model/doc';
import { lcarsModel } from '../model/model';
import { makeShellReducer, startShell } from '../../../paf/plugins/settings/app/store/shell';
import type { ShellState, Toast } from '../../../paf/plugins/settings/app/store/shell';
import { loadExport } from '../testing/fixtures';
import type { OpenAction, OpenState } from './open';
import { openAfter, reduceOpen, startOpen, stepSetup } from './open';

type State = ShellState<LcarsFace, LcarsChange> & OpenState;

/** The everyday phone: Bridge on Setup 1 by day, the Classic Stardate on Setup 2 at night, the rest empty. */
function daily(): LcarsFace {
  return convert(loadExport('synthetic-daily')).face;
}

/** The shell's reducer with the open setup as its page state. */
const reduce = makeShellReducer<LcarsFace, LcarsChange, Toast<LcarsChange>, State, OpenAction>(lcarsModel(), { reduce: reduceOpen, after: openAfter });

/** A page opened on the everyday phone, then moved to a setup. */
function openedOn(open: number): State {
  const face = daily();

  return { ...startShell<LcarsFace, LcarsChange, Toast<LcarsChange>>({ settings: {}, face }), ...startOpen(face), open };
}

describe('reduceOpen', () => {
  /** A setup past the five would leave every edit landing nowhere. */
  test('ignores a setup that is not among the five', () => {
    const state = openedOn(1);

    const result = reduceOpen(state, { type: 'openSetup', setup: 5 });

    expect(result).toBe(state);
  });
});

describe('stepping', () => {
  /** An undo that put the theme back on a setup out of view looked like it did nothing. */
  test('opens the setup an undo changes', () => {
    const themed = reduce(openedOn(1), { type: 'change', change: { type: 'theme', setup: 1, theme: 9 } });
    const moved = reduce(themed, { type: 'openSetup', setup: 3 });

    const result = reduce(moved, { type: 'undo' }).open;

    expect(result).toBe(1);
  });

  /** A job moving changes no setup, so stepping it throws nobody off the setup they are looking at. */
  test('stays on the open setup for a step that only moves a job', () => {
    const before = daily();
    const after = applyChange(before, { type: 'role', role: 'quiet', setup: 0 }).face;

    const result = stepSetup(before, after, 3);

    expect(result).toBe(3);
  });
});
