/**
 * LCARS's settings app as one face of the settings plugin: its name, its model with its backup, and the
 * page state and reducer the shell's store runs.
 *
 * The page state is the shell's with the open setup and the plugin pages' fields beside it. Opening a setup
 * is page state, so it takes no undo step, and an undo or a redo opens the setup it changed.
 */

import { displayName, uuid } from '../../pebble.appinfo.json';
import type { BackupModel } from '../../paf/plugins/settings/app/backup/backup';
import type { Doc } from '../../paf/plugins/settings/app/store/doc';
import { editorGone, isPluginPageAction, pluginCanStep, pluginPageAfter, reducePluginPage, startPluginPage } from '../../paf/plugins/settings/app/plugins/page-state';
import type { PluginPageAction, PluginPageState, PluginRules, PluginToast } from '../../paf/plugins/settings/app/plugins/page-state';
import type { ShellChange } from '../../paf/plugins/settings/app/store/doc';
import { makeShellReducer, startShell } from '../../paf/plugins/settings/app/store/shell';
import type { ShellAction, ShellState } from '../../paf/plugins/settings/app/store/shell';
import type { FaceModel } from '../../paf/plugins/settings/app/types';
import { openAfter, reduceOpen, startOpen } from '../../paf/plugins/settings/app/library/open-setup';
import type { OpenAction, OpenState } from '../../paf/plugins/settings/app/library/open-setup';
import { lcarsBackup } from './backup';
import { SETUP_COUNT } from './model/codec';
import type { LcarsChange, LcarsFace } from './model/doc';
import { lcarsModel } from './model/model';

/** The face's name, for the title bar, the page's title, and a backup. */
export const NAME: string = displayName;

/** The face's uuid, which a backup carries and a browser keeps the settings under. */
export const UUID: string = uuid;

/** The page the app opens on, Look, which back from every other tab lands on. */
export const OPENS_ON = 'look';

/**
 * Where the picker was opened: the open cell a tap on the watch asked to fill, or with swap set, the cell a
 * placed panel starts from whose Swap Panel opened it.
 */
export interface PickAt {
  cell: number;
  swap?: boolean;
}

/** The line along the foot, with what a delete from the open plugin editor took. */
export type LcarsToast = PluginToast<LcarsChange>;

/**
 * The page state: the shell's, the setup open in the builder, and the plugin pages' (the panel the plugin
 * editor has open, the cell the picker fills, and the Plugins tab's own). A spot is a cell of the open setup.
 */
export type LcarsState = ShellState<LcarsFace, LcarsChange, LcarsToast> & OpenState & PluginPageState<number, PickAt> & {
  /**
   * The panel whose sheet opens again because the wearer backed out of its Swap Panel picker, or null. Each
   * back out makes a new one, so the Build page can tell one back out from the next.
   */
  swapBack: { cell: number } | null;
};

/** The page's own actions beside the shell's, the plugin pages' among them. */
export type LcarsAction = OpenAction | PluginPageAction<number, PickAt>;

/** LCARS's model with its backup. The phone keeps one set of settings for both watches, so one model serves both. */
export const MODEL: FaceModel<LcarsFace, LcarsChange> & { backup: BackupModel<LcarsFace> } = (() => {
  const model = lcarsModel();

  return { ...model, backup: lcarsBackup(model, NAME) };
})();

/** What the plugin pages' half of the reducer asks of LCARS's changes. */
export const PLUGIN_RULES: PluginRules<LcarsFace, LcarsChange> = {
  library: (face) => face.library,
  deleted: (change: LcarsChange | ShellChange) => (change.type === 'deletePanel' ? change.id : undefined),
  header: (change: LcarsChange | ShellChange) => (change.type === 'savePanel' && change.panel.id ? { id: change.panel.id, header: change.panel.header } : undefined),
};

/** The page's own actions: the plugin pages' through their half, and opening a setup. */
function reducePage(state: LcarsState, action: LcarsAction): LcarsState {
  if (isPluginPageAction<number, PickAt>(action)) {
    const next = reducePluginPage(state, action);

    // the picker opens over a placed panel's sheet when it swaps, so that sheet closes under it. backing out
    // of a swap opens the sheet again, as on Gridlock, while a pick lands back on Build
    if (action.type === 'pick' && action.at === null && action.back && state.pickAt && state.pickAt.swap) {
      return { ...next, swapBack: { cell: state.pickAt.cell } };
    }

    return next;
  }

  const next = reduceOpen(state, action as OpenAction, SETUP_COUNT);

  // a cell names a spot on the setup it was picked on, so opening another setup lets go of a new panel's
  // spot and the picker's
  return next.open === state.open ? next : { ...next, editAt: null, pickAt: null };
}

/** The page's half of each of the shell's steps, the plugin pages' first and then the open setup's. */
function pageAfter(next: LcarsState, before: LcarsState, action: ShellAction<LcarsFace, LcarsChange>): LcarsState {
  const plugin = pluginPageAfter(next, before, action, PLUGIN_RULES);

  // the one undo the open editor allows brings back a deleted variation, and the editor works on the open
  // setup, so the setup stays put under it. an undo or a redo opens the setup it changed and stays on the
  // page, as Gridlock's does
  const stepped = before.editing !== null ? plugin : openAfter(plugin, before, action);

  // an undo or a redo that opens another setup lets go of a new panel's spot and the picker's cell, as
  // opening one from the pill does
  return stepped.open === before.open ? stepped : { ...stepped, editAt: null, pickAt: null };
}

/**
 * Lets go of an open plugin editor whose panel is gone, as after an undo of the change that saved it, so the
 * page never shows an editor for nothing.
 *
 * @param state The state after an action.
 * @return The state with no editor open on a panel that is not there.
 */
export function settle(state: LcarsState): LcarsState {
  return editorGone(state, state.history.now.face.library) ? { ...state, editing: null } : state;
}

/** The shell's reducer with LCARS's page half. */
const shellReduce = makeShellReducer<LcarsFace, LcarsChange, LcarsToast, LcarsState, LcarsAction>(MODEL, { reduce: reducePage, canStep: pluginCanStep, after: pageAfter });

/**
 * The reducer for the shell's actions, the open setup's, and the plugin pages'.
 *
 * @param state The page state.
 * @param action The action.
 * @return The state after it.
 */
export function reduce(state: LcarsState, action: ShellAction<LcarsFace, LcarsChange> | LcarsAction): LcarsState {
  return settle(shellReduce(state, action));
}

/**
 * The state the page opens on: Look, on the Day setup.
 *
 * @param doc The Doc as it was read.
 * @param toast The line the page opens with, or null.
 * @return The state.
 */
export function startState(doc: Doc<LcarsFace>, toast: LcarsToast | null): LcarsState {
  // the frame opens on Look too, so the first draw pushes no history entry
  return { ...startShell<LcarsFace, LcarsChange, LcarsToast>(doc, toast), page: OPENS_ON, ...startOpen(doc.face), ...startPluginPage<number, PickAt>(), swapBack: null };
}
