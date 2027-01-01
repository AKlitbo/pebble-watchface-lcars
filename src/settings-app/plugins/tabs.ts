/** LCARS's bar along the foot, with the Plugins tab as Gridlock's. */

import { PLUGINS_PAGE } from '../../../paf/plugins/settings/app/plugins/ports';
import type { Tab } from '../../../paf/plugins/settings/app/components/tab-bar/tab-bar.ts';
import { OPENS_ON } from '../face';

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
