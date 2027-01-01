/**
 * The Build page's card beside the watch: Add Panels, straight under the watch on a phone, so a tile dragged
 * up onto it has no other card to cross. The layout is picked on Look with the frame style and the theme.
 */

import { AddPanelsSection } from './add-panels.component.tsx';

/**
 * The home page's cards, for under BuildProvider.
 *
 * @return The cards.
 */
export function BuildHome() {
  return (
    <div class="lb-home">
      <AddPanelsSection />
    </div>
  );
}
