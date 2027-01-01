/**
 * The Look page's logic: the layout its pictures show, the Frame Style cards, and the Bar Labels choices.
 * The view in look.page.tsx draws them.
 */

import type { Page } from '../../../../paf/plugins/settings/app/rows/page';
import { STARTERS } from '../../services/apply';
import type { Style } from '../../models/doc';
import { cultureOf } from '../../models/geometry';
import { styleCard } from '../../data/pictures';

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
 * The Frame Style cards for a setup's layout.
 *
 * @param layout The open setup's layout, 0 to 14, without its mirror.
 * @param watch The watch the pictures are for, from pictureWatch.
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
