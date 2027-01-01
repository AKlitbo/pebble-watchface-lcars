/**
 * LCARS's settings app as one face of the settings plugin: its name, its model with its backup, and the
 * page state and reducer the shell's store runs.
 *
 * The page state is the shell's with the open setup and the plugin pages' fields beside it. Opening a setup
 * is page state, so it takes no undo step, and an undo or a redo opens the setup it changed and the page
 * its change was made on.
 */

import { displayName, uuid } from '../../pebble.appinfo.json';
import type { BackupModel } from '../../paf/plugins/settings/app/backup/backup';
import type { Doc } from '../../paf/plugins/settings/app/store/doc';
import { editorGone, isPluginPageAction, pluginCanStep, pluginPageAfter, reducePluginPage, startPluginPage } from '../../paf/plugins/settings/app/plugins/page-state';
import type { PluginPageAction, PluginPageState, PluginRules, PluginToast } from '../../paf/plugins/settings/app/plugins/page-state';
import type { ShellChange } from '../../paf/plugins/settings/app/store/doc';
import { UNDO_MAX } from '../../paf/plugins/settings/app/store/history';
import { makeShellReducer, startShell } from '../../paf/plugins/settings/app/store/shell';
import type { ShellAction, ShellState } from '../../paf/plugins/settings/app/store/shell';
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
  /** The page each step Undo can take back was made on, the last the latest, in step with the history. */
  madeOn: (string | null)[];
  /** The page each step Redo can put back was made on, the first the next. */
  redoOn: (string | null)[];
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

  const next = reduceOpen(state, action as OpenAction);

  // a cell names a spot on the setup it was picked on, so opening another setup lets go of a new panel's
  // spot and the picker's
  return next.open === state.open ? next : { ...next, editAt: null, pickAt: null };
}

/** The page's half of each of the shell's steps, the plugin pages' first and then the open setup's. */
function pageAfter(next: LcarsState, before: LcarsState, action: ShellAction<LcarsFace, LcarsChange>): LcarsState {
  const plugin = pluginPageAfter(next, before, action, PLUGIN_RULES);

  // the one undo the open editor allows brings back a deleted variation, and the editor works on the open
  // setup, so the setup and the page stay put under it
  const stepped = before.editing !== null ? withMadeOn(plugin, before, action) : stepPage(openAfter(plugin, before, action), before, action);

  // an undo or a redo that opens another setup lets go of a new panel's spot and the picker's cell, as
  // opening one from the pill does
  return stepped.open === before.open ? stepped : { ...stepped, editAt: null, pickAt: null };
}

/**
 * The pages the steps were made on, kept in step with the history. A change that pushes a step notes the page
 * it was made on and forgets what Redo held, as the history does. An undo moves the latest page across to
 * Redo, and a redo moves it back.
 */
function withMadeOn(next: LcarsState, before: LcarsState, action: ShellAction<LcarsFace, LcarsChange>): LcarsState {
  const moved = next.history.now !== before.history.now;

  if (action.type === 'undo' && moved) {
    return { ...next, madeOn: before.madeOn.slice(0, -1), redoOn: [before.madeOn[before.madeOn.length - 1] ?? null, ...before.redoOn] };
  }

  if (action.type === 'redo' && moved) {
    return { ...next, madeOn: [...before.madeOn, before.redoOn[0] ?? null].slice(-UNDO_MAX), redoOn: before.redoOn.slice(1) };
  }

  // a step pushed the Doc it replaced, so the history's latest past is the Doc that stood before
  const past = next.history.past;
  const pushed = action.type !== 'undo' && action.type !== 'redo' && past.length > 0 && past[past.length - 1] === before.history.now;
  // the editor opened from Build stands in the Plugins page's place and closes back to Build, so a save made in
  // it belongs to Build
  const page = before.editing !== null && before.editFrom === 'builder' ? null : before.page;

  return pushed ? { ...next, madeOn: [...before.madeOn, page].slice(-UNDO_MAX), redoOn: [] } : next;
}

/**
 * The state on another page, as a tab tap leaves it: any sheet closed, with the picker's cell and a new panel's
 * spot let go, and the Plugins page's editor and tinted card gone once it closes.
 */
function onPage(state: LcarsState, page: string | null): LcarsState {
  if (page === state.page) {
    return state;
  }

  const moved = { ...state, page, sheet: null, sheetBack: null, pickAt: null, editAt: null };

  return pluginPageAfter(moved, state, { type: 'page', page }, PLUGIN_RULES);
}

/**
 * The pages kept in step with the history, and for an undo or a redo the page its step was made on, so a
 * layout picked on Look comes back on Look and a panel placed on Build comes back on Build, whichever page
 * the wearer taps Undo from.
 */
function stepPage(next: LcarsState, before: LcarsState, action: ShellAction<LcarsFace, LcarsChange>): LcarsState {
  const kept = withMadeOn(next, before, action);
  const moved = next.history.now !== before.history.now;

  // Build is the null page, so an empty list is told apart by its length rather than by the page it holds
  if (action.type === 'undo' && moved && before.madeOn.length > 0) {
    return onPage(kept, before.madeOn[before.madeOn.length - 1]);
  }

  if (action.type === 'redo' && moved && before.redoOn.length > 0) {
    return onPage(kept, before.redoOn[0]);
  }

  return kept;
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
  return { ...startShell<LcarsFace, LcarsChange, LcarsToast>(doc, toast), page: OPENS_ON, ...startOpen(doc.face), ...startPluginPage<number, PickAt>(), swapBack: null, madeOn: [], redoOn: [] };
}
