/**
 * LCARS's bar along the foot with the Plugins tab, and what a tap on a tab does while the plugin editor is open,
 * both as Gridlock's.
 */

import { unplacedPicks } from '../../../paf/plugins/settings/app/plugins/budget';
import { PLUGINS_PAGE } from '../../../paf/plugins/settings/app/plugins/ports';
import type { PanelCatalogue } from '../../../paf/ts/readings/plugin-panels';
import type { Tab } from '../../../paf/plugins/settings/app/components/tab-bar/tab-bar.ts';
import type { ShellAction } from '../../../paf/plugins/settings/app/store/shell';
import type { LcarsAction, LcarsState } from '../face';
import { OPENS_ON } from '../face';
import { firstOpenCell } from '../model/apply';
import type { LcarsFace } from '../model/doc';
import { placedIn } from '../model/plugins';
import { LCARS_SIZES } from './plugin-ports';
import { shapeId } from './spots';

/**
 * The bar's tabs, 01 to 04, Look first. LCARS is about picking the look and then adding the panels, so it
 * opens on Look where Gridlock opens on Build.
 */
export const TABS: Tab[] = [
  { page: OPENS_ON, label: 'Look', icon: 'look' },
  { page: null, label: 'Build', icon: 'build' },
  { page: PLUGINS_PAGE, label: 'Plugins', icon: 'plugins' },
  { page: 'settings', label: 'Settings', icon: 'settings' },
];

/**
 * The complications picked in the Pebble app that nothing on the open setup follows yet, while it has an open
 * cell for one. A complication goes on at any size, so a setup with no open cell takes none, and the count waits
 * until a panel comes off rather than asking for what the page would refuse.
 *
 * @param face The part.
 * @param open The open setup.
 * @param catalogue The phone's picks.
 * @return The complication numbers, the first first.
 */
export function waitingPicks(face: LcarsFace, open: number, catalogue: PanelCatalogue): number[] {
  const setup = face.setups[open];

  if (!setup || !LCARS_SIZES.some((size) => firstOpenCell(setup.look, shapeId(size.key)) >= 0)) {
    return [];
  }

  return unplacedPicks(catalogue, face.library, placedIn(face.library, setup.look.panels), true);
}

/**
 * The bar's tabs as they stand, with the count on Plugins of the picked complications the open setup lacks.
 *
 * @param face The part.
 * @param open The open setup.
 * @param catalogue The phone's picks.
 * @return The tabs.
 */
export function tabsNow(face: LcarsFace, open: number, catalogue: PanelCatalogue): Tab[] {
  const waiting = waitingPicks(face, open, catalogue).length;

  return TABS.map((tab) => (tab.page === PLUGINS_PAGE ? { ...tab, badge: { count: waiting, words: waiting + (waiting === 1 ? ' complication' : ' complications') + ' to place' } } : tab));
}

/**
 * What a tap on a tab of the bottom bar does. A sheet closes first. The plugin editor closes, so Plugins lands
 * on its list, and any other tab opens its page in the editor's place. A tap on the tab already showing does
 * nothing. The editor's leave check runs before any of this, in the frame.
 *
 * @param state Where the wearer is.
 * @param to The tab's page, or null for Build.
 * @return The actions to send, in order.
 */
export function tabActions(state: Pick<LcarsState, 'page' | 'editing' | 'editFrom' | 'sheet'>, to: string | null): (ShellAction<unknown, unknown> | LcarsAction)[] {
  const actions: (ShellAction<unknown, unknown> | LcarsAction)[] = [];

  if (state.sheet) {
    actions.push({ type: 'sheet', sheet: null });
  }

  if (state.editing !== null && to === PLUGINS_PAGE) {
    actions.push({ type: 'edit', id: null });

    // the editor from the builder closes back to it, so the Plugins page has to open after it
    if (state.editFrom === 'builder') {
      actions.push({ type: 'page', page: PLUGINS_PAGE });
    }
  } else if (state.editing !== null || state.page !== to) {
    actions.push({ type: 'page', page: to });
  }

  return actions;
}
