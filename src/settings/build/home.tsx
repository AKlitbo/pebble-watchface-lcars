/**
 * The Build page's cards beside the watch: the Layout section over Add Panels, in one column, so a wide
 * screen keeps both beside the docked watch.
 */

import { AddPanelsSection } from './add-panels.tsx';
import { LayoutSection } from './layout-section.tsx';

/**
 * The home page's cards, for under BuildProvider.
 *
 * @return The cards.
 */
export function BuildHome() {
  return (
    <div class="lb-home">
      <LayoutSection />
      <AddPanelsSection />
    </div>
  );
}
