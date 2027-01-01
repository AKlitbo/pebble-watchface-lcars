/**
 * The Frame Theme grid's groups and the name each theme goes by beside a layout.
 *
 * The fifteen themes fall into Starfleet's own, their Mono versions, and the replicas of other consoles,
 * in the order the Clay page's picker listed them. A Klingon or Romulan layout leads with its own theme,
 * which the watch keeps at Klingon Replica's or Romulan Replica's number, under the frame style's name.
 */

import { ownTheme } from '../../services/apply';
import { themeName } from '../../services/codec';
import { cultureOf } from '../../models/geometry';

/** One theme in the grid: its number and the name it shows under. */
export interface ThemeCard {
  theme: number;
  name: string;
}

/** One group of the grid, under its heading. */
export interface ThemeGroup {
  id: string;
  title: string;
  themes: ThemeCard[];
}

// each group's themes by number, in the Clay picker's order
const GROUPS: { id: string; title: string; themes: number[] }[] = [
  { id: 'starfleet', title: 'Starfleet', themes: [0, 3, 9, 10, 7, 1, 2] },
  { id: 'mono', title: 'Mono', themes: [4, 8, 5, 6] },
  { id: 'replicas', title: 'Replicas', themes: [11, 12, 13, 14] },
];

// the heading over a frame style's own theme, by the culture its layout is drawn in
const OWN_TITLES: Record<string, string> = { klingon: 'Klingon', romulan: 'Romulan' };

/**
 * The grid's groups for a layout. A Klingon or Romulan layout's own theme leaves its place among the
 * replicas and leads the grid in a group of its own.
 *
 * @param layout One of the LAYOUT_ numbers.
 * @return The groups in order, each theme under the name it shows beside the layout.
 */
export function themeGroups(layout: number): ThemeGroup[] {
  const own = ownTheme(layout);
  const culture = cultureOf(layout);
  const card = (theme: number): ThemeCard => ({ theme, name: themeName(theme, layout) });
  const groups = GROUPS.map((group) => ({ id: group.id, title: group.title, themes: group.themes.filter((theme) => theme !== own).map(card) }));

  return own === null || culture === null ? groups : [{ id: 'own', title: OWN_TITLES[culture], themes: [card(own)] }, ...groups];
}
