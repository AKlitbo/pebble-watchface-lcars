/**
 * LCARS's settings app as one face of the settings plugin: its name, its model with its backup, and the
 * page state and reducer the shell's store runs.
 *
 * The page state is the setups page's, with the open setup and the plugin pages' fields, and LCARS's own
 * swapBack beside it. Opening a setup is page state, so it takes no undo step, and an undo or a redo opens
 * the setup it changed.
 */

import { displayName, uuid } from '../../pebble.appinfo.json';
import type { BackupModel } from '../../paf/plugins/settings/app/backup/backup';
import type { Doc } from '../../paf/plugins/settings/app/store/doc';
import type { PluginToast } from '../../paf/plugins/settings/app/plugins/page-state';
import { setupsPage } from '../../paf/plugins/settings/app/plugins/setups-page';
import type { SetupsPageAction, SetupsPageState } from '../../paf/plugins/settings/app/plugins/setups-page';
import type { ShellAction } from '../../paf/plugins/settings/app/store/shell';
import type { FaceModel } from '../../paf/plugins/settings/app/app.models';
import { LCARS_BACKUP } from './services/backup';
import { SETUP_COUNT } from './services/codec';
import type { LcarsChange, LcarsFace } from './models/doc';
import { lcarsModel } from './services/model';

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
export type LcarsState = SetupsPageState<LcarsFace, LcarsChange, PickAt> & {
  /**
   * The panel whose sheet opens again because the wearer backed out of its Swap Panel picker, or null. Each
   * back out makes a new one, so the Build page can tell one back out from the next.
   */
  swapBack: { cell: number } | null;
};

/** The page's own actions beside the shell's, the plugin pages' among them. */
export type LcarsAction = SetupsPageAction<PickAt>;

/** LCARS's model with its backup. The phone keeps one set of settings for both watches, so one model serves both. */
export const MODEL: FaceModel<LcarsFace, LcarsChange> & { backup: BackupModel<LcarsFace> } = { ...lcarsModel(), backup: LCARS_BACKUP };

// the picker opens over a placed panel's sheet when it swaps, so that sheet closes under it. backing out of a
// swap opens the sheet again, as on Gridlock, while a pick lands back on Build
const page = setupsPage<LcarsFace, LcarsChange, PickAt, LcarsState>(MODEL, {
  count: SETUP_COUNT,
  opensOn: OPENS_ON,
  pluginAction: (next, before, action) => (action.type === 'pick' && action.at === null && action.back && before.pickAt?.swap ? { ...next, swapBack: { cell: before.pickAt.cell } } : next),
});

/**
 * The reducer for the shell's actions, the open setup's, and the plugin pages'.
 *
 * @param state The page state.
 * @param action The action.
 * @return The state after it.
 */
export function reduce(state: LcarsState, action: ShellAction<LcarsFace, LcarsChange> | LcarsAction): LcarsState {
  return page.reduce(state, action);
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
  return { ...page.start(doc, toast), swapBack: null };
}
