/**
 * LCARS's settings app as one face of the settings plugin: its name, its model with its backup, and the
 * page state and reducer the shell's store runs.
 *
 * The page state is the shell's with the open setup beside it. Opening a setup is page state, so it takes
 * no undo step, and an undo or a redo opens the setup it changed.
 */

import { displayName, uuid } from '../../pebble.appinfo.json';
import type { BackupModel } from '../../paf/plugins/settings/app/backup/backup';
import type { Doc } from '../../paf/plugins/settings/app/store/doc';
import { makeShellReducer, startShell } from '../../paf/plugins/settings/app/store/shell';
import type { ShellAction, ShellState, Toast } from '../../paf/plugins/settings/app/store/shell';
import type { FaceModel } from '../../paf/plugins/settings/app/types';
import { lcarsBackup } from './backup';
import type { LcarsChange, LcarsFace } from './model/doc';
import { lcarsModel } from './model/model';
import { openAfter, reduceOpen, startOpen } from './setups/open';
import type { OpenAction, OpenState } from './setups/open';

/** The face's name, for the title bar, the page's title, and a backup. */
export const NAME: string = displayName;

/** The face's uuid, which a backup carries and a browser keeps the settings under. */
export const UUID: string = uuid;

/** The page state: the shell's, with the setup open in the builder. */
export type LcarsState = ShellState<LcarsFace, LcarsChange> & OpenState;

/** The page's own actions beside the shell's. */
export type LcarsAction = OpenAction;

/** LCARS's model with its backup. The phone keeps one set of settings for both watches, so one model serves both. */
export const MODEL: FaceModel<LcarsFace, LcarsChange> & { backup: BackupModel<LcarsFace> } = (() => {
  const model = lcarsModel();

  return { ...model, backup: lcarsBackup(model) };
})();

/** The reducer for the shell's actions and the open setup's. */
export const reduce: (state: LcarsState, action: ShellAction<LcarsFace, LcarsChange> | LcarsAction) => LcarsState = makeShellReducer<
  LcarsFace,
  LcarsChange,
  Toast<LcarsChange>,
  LcarsState,
  LcarsAction
>(MODEL, { reduce: reduceOpen, after: openAfter });

/**
 * The state the page opens on, on the Day setup.
 *
 * @param doc The Doc as it was read.
 * @param toast The line the page opens with, or null.
 * @return The state.
 */
export function startState(doc: Doc<LcarsFace>, toast: Toast<LcarsChange> | null): LcarsState {
  return { ...startShell(doc, toast), ...startOpen(doc.face) };
}
