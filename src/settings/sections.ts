/**
 * Where LCARS's rows sit on the folded page, and which of them the Settings page draws.
 *
 * The page's Appearance section, the four layout sections, and Ops Panels hold only rows the model writes
 * itself, which the Build and Look pages draw. The Rail section holds the ordinary settings the Look page
 * draws for the open setup, and Saved Setups the night schedule the Setups sheet draws. Every other section
 * is the Settings page's, in the order the wearer looks for them.
 */

import type { Section } from '../../paf/plugins/settings/app/rows/page';
import { withoutRail } from './look/rail';
import { SETUPS_SECTION } from './setups/setups';

/** The ids readPage makes from the headings of the sections holding only rows the model writes. */
export const FACE_SECTIONS = ['appearance', 'stardate-settings', 'tactical-settings', 'engineering-settings', 'transporter-settings', 'ops-panels'];

/** The id readPage makes from the Ops Panels heading, the section holding the Plugin panel stores and notes. */
export const OPS_SECTION = 'ops-panels';

/** The row types the app draws in its own way or keeps as a record of a key, so none gets a row. */
export const KEPT_TYPES = ['slotBuilder', 'setupLibrary', 'themePreview'];

/**
 * The Settings page's sections in the order it draws them, Gridlock's order: the clock, then each kind of
 * panel that needs a source, weather with the location under it, then Health and Bluetooth, whose
 * defaults work untouched. Animations is LCARS's own and sits with them, ahead of Bluetooth, which closes
 * the page as on Gridlock. A section not named here follows in page order.
 */
const SETTINGS_ORDER = ['clock', 'weather', 'location-settings', 'calendar', 'stocks', 'health', 'animations', 'bluetooth'];

/** A section's place in SETTINGS_ORDER, with the ones it does not name after all of those. */
function placeOf(section: Section): number {
  const place = SETTINGS_ORDER.indexOf(section.id);

  return place < 0 ? SETTINGS_ORDER.length : place;
}

/**
 * The sections the Settings page draws: every section but the ones the face's own pages draw, with the Rail
 * rows and the empty plugin note marks taken out wherever they sit, in SETTINGS_ORDER.
 *
 * @param sections The folded page's sections.
 * @return The Settings page's sections.
 */
export function settingsSections(sections: Section[]): Section[] {
  const own = withoutRail(sections.filter((section) => !FACE_SECTIONS.includes(section.id) && section.id !== SETUPS_SECTION));

  // a text row with no words is a mark where the phone puts a plugin's notes, such as the crypto one under
  // Stocks. a page read in a browser keeps the mark, which would draw as an empty row
  const worded = own.map((section) => ({ ...section, rows: section.rows.filter((row) => row.type !== 'text' || Boolean(row.value)) }));

  // sort keeps the page's order between sections of one place
  return worded.sort((one, other) => placeOf(one) - placeOf(other));
}

/**
 * The folded page's plugin notes for the Plugin panels, which the phone puts under the Ops Panels section's
 * readings line and the Plugins tab shows over its panels, as Gridlock's does.
 *
 * @param sections The folded page's sections.
 * @return The notes as a section, or null when the phone added none.
 */
export function pluginNotes(sections: Section[]): Section | null {
  const ops = sections.find((section) => section.id === OPS_SECTION);
  const notes = ops ? ops.rows.filter((row) => row.type === 'pluginNote') : [];

  return ops && notes.length > 0 ? { ...ops, rows: notes } : null;
}
