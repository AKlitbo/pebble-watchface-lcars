/**
 * Which setup the builder has open, the page's own state that every Build and Look edit lands in.
 *
 * Opening a setup is page state, so it takes no undo step and leaves the Doc as it was. Nothing the
 * watch reads changes with it, so opening the Night setup sends the watch nothing at all. The page
 * opens on the Day setup, and an undo or a redo opens the setup it changed, so the step never lands on
 * a setup out of view.
 */

import type { LcarsChange, LcarsFace } from '../model/doc';
import { SETUP_COUNT } from '../model/library';
import type { ShellAction, ShellState } from '../../../paf/plugins/settings/app/store/shell';

/** The page state the open setup needs, which LCARS's page state carries beside the shell's. */
export interface OpenState {
  /** The setup open in the builder. */
  open: number;
}

/** Opens a setup in the builder. */
export interface OpenAction {
  type: 'openSetup';
  setup: number;
}

/**
 * The open setup a page starts on.
 *
 * @param face LCARS's part as it was read.
 * @return The state, on the Day setup.
 */
export function startOpen(face: LcarsFace): OpenState {
  return { open: face.day };
}

/**
 * Opens a setup. One that is not among the five is ignored.
 *
 * @param state The page state.
 * @param action The action.
 * @return The state on the setup, or the same state when nothing moved.
 */
export function reduceOpen<S extends OpenState>(state: S, action: OpenAction): S {
  const setup = action.setup;

  if (!Number.isInteger(setup) || setup < 0 || setup >= SETUP_COUNT || setup === state.open) {
    return state;
  }

  return { ...state, open: setup };
}

/**
 * The setup an undo or a redo opens: the open one when the step changes it or changes no setup at all,
 * such as a job moving, and otherwise the first setup it changes.
 *
 * @param before LCARS's part before the step.
 * @param after LCARS's part after it.
 * @param open The setup open now.
 * @return The setup to open.
 */
export function stepSetup(before: LcarsFace, after: LcarsFace, open: number): number {
  if (before.setups[open] !== after.setups[open]) {
    return open;
  }

  const changed = after.setups.findIndex((setup, index) => setup !== before.setups[index]);

  return changed < 0 ? open : changed;
}

/**
 * The open setup's half of a shell action, for the page reducer's `after`. An undo or a redo opens the
 * setup it changed. Every other action leaves the open setup alone.
 *
 * @param next The state after the shell's half.
 * @param before The state the action met.
 * @param action The action.
 * @return The state with the open setup moved.
 */
export function openAfter<S extends OpenState & ShellState<LcarsFace, LcarsChange>>(next: S, before: S, action: ShellAction<LcarsFace, LcarsChange>): S {
  if (action.type !== 'undo' && action.type !== 'redo') {
    return next;
  }

  const open = stepSetup(before.history.now.face, next.history.now.face, next.open);

  return open === next.open ? next : { ...next, open };
}
