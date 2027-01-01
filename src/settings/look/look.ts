/**
 * The Look page's logic: the layout its pictures show, the Frame Style cards, and the Bar Labels choices
 * with the frame styles that show them. The view in look.tsx draws them.
 */

import type { Page } from '../../../paf/plugins/settings/app/rows/page';
import { STARTERS } from '../model/apply';
import type { Style } from '../model/doc';
import { LAYOUT_KLINGON_ORBIT, LAYOUT_KLINGON_STARDATE, LAYOUT_ORBIT, LAYOUT_ROMULAN_ORBIT, LAYOUT_ROMULAN_STARDATE, LAYOUT_STARDATE, cultureOf } from '../model/geometry';
import { styleCard } from '../data/pictures';

/** One Frame Style card. */
export interface StyleCard {
  style: Style;
  name: string;
  /** Whether the open setup is in this style now. */
  picked: boolean;
  /** The picture's name, or null for none. */
  picture: string | null;
}

/** The Bar Labels row's words and choices. */
export interface BarLabels {
  label: string;
  help: string;
  choices: { label: string; value: number }[];
}

// a square watch has no Orbit and draws an Orbit look as its frame style's Stardate
const SQUARE_STANDS_IN: Record<number, number> = {
  [LAYOUT_ORBIT]: LAYOUT_STARDATE,
  [LAYOUT_KLINGON_ORBIT]: LAYOUT_KLINGON_STARDATE,
  [LAYOUT_ROMULAN_ORBIT]: LAYOUT_ROMULAN_STARDATE,
};

// the Bar Labels row's key, which config.ts keeps the words for
const BAR_LABELS_KEY = 'APPEARANCE_BAR_LABELS';

// the words the row falls back on for a page that has no Bar Labels row
const BAR_LABELS_FALLBACK: BarLabels = {
  label: 'Bar Labels',
  help: '',
  choices: [
    { label: 'Left', value: 0 },
    { label: 'Right', value: 1 },
  ],
};

/**
 * The watch the pictures were made for. Every watch but the round one shows the square one's.
 *
 * @param platform The watch the page opened from.
 * @return `emery` or `gabbro`.
 */
export function watchOf(platform: string): string {
  return platform === 'gabbro' ? 'gabbro' : 'emery';
}

/**
 * The layout the Look page's pictures show for a setup's layout. The phone keeps one set of settings for
 * both watches, so a setup on Orbit opened from a square watch shows what that watch draws for it.
 *
 * @param layout The setup's layout, 0 to 14, without its mirror.
 * @param watch The watch the pictures are for, from watchOf.
 * @return The layout to picture.
 */
export function shownLayout(layout: number, watch: string): number {
  return watch === 'gabbro' ? layout : (SQUARE_STANDS_IN[layout] ?? layout);
}

/**
 * The Frame Style cards for a setup's layout.
 *
 * @param layout The open setup's layout, 0 to 14, without its mirror.
 * @param watch The watch the pictures are for, from watchOf.
 * @return The three cards, Starfleet, Klingon, and Romulan, with the layout's own style picked.
 */
export function styleCards(layout: number, watch: string): StyleCard[] {
  const now = cultureOf(layout) || 'starfleet';

  return STARTERS.map(({ id, name }) => ({ style: id, name, picked: id === now, picture: styleCard(id, watch) }));
}

/**
 * The Bar Labels row's words, from the page's own row so config.ts keeps them, with each choice's
 * "(Default)" taken off since the lit choice already says which is on.
 *
 * @param page The page as the phone folded it.
 * @return The row's label, help, and choices.
 */
export function barLabels(page: Page): BarLabels {
  const row = page.sections.flatMap((section) => section.rows).find((one) => one.key === BAR_LABELS_KEY);

  if (!row || !row.options) {
    return BAR_LABELS_FALLBACK;
  }

  return {
    label: row.label || BAR_LABELS_FALLBACK.label,
    help: row.help || '',
    choices: row.options.map((option) => ({ label: option.label.replace(/\s*\(Default\)$/, ''), value: Number(option.value) })),
  };
}

/**
 * Whether the Bar Labels row shows for a layout. Only a Starfleet frame moves a panel's name to the right
 * end of its bar. Klingon and Romulan bars keep their own heads at the left, so the row would do nothing there.
 *
 * @param layout One of the LAYOUT_ numbers.
 * @return True for a Starfleet layout.
 */
export function showsBarLabels(layout: number): boolean {
  return cultureOf(layout) === null;
}
