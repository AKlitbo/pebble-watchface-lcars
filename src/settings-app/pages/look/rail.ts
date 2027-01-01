/**
 * The Look page's Rail rows that are ordinary settings: Clock Mesh and the Connection Icon and Quiet Time
 * Icon toggles. The watch keeps each once for every look, so they stay the page's own rows, drawn by the
 * settings plugin from the folded page wherever config.ts put them.
 *
 * Each row's visibleWhen names the layout. The Look page edits the open setup, which need not be the Day
 * setup the layout key is written from, so the rows are shown by the open setup's pick laid over the
 * values the next save writes. Clock Mesh then shows while a Klingon Stardate setup is open even with the
 * Day setup on Starfleet, which is when the wearer is looking at the mesh.
 */

import { shows } from '../../../../paf/plugins/settings/app/rows/page';
import type { Page, Row, Section } from '../../../../paf/plugins/settings/app/rows/page';
import type { SettingValue } from '../../../../paf/plugins/settings/app/store/values';
import type { Look } from '../../services/setup-look';
import { pickOf } from '../../services/setup-look';

/** The Rail rows the page draws from the folded page, in the order they show. */
export const RAIL_KEYS = ['APPEARANCE_CLOCK_MESH', 'CONNECTION_BLUETOOTH_ICON', 'APPEARANCE_QUIET_TIME_ICON'];

// every layout on a round watch carries LINK and QUIET on its frame and no glyphs, so the two glyph
// toggles do nothing there. they are hidden rather than left off the page, since the phone keeps one set
// of settings for every watch and a square one still reads them
const ROUND_HIDES = ['CONNECTION_BLUETOOTH_ICON', 'APPEARANCE_QUIET_TIME_ICON'];

/**
 * The Rail rows out of the folded page, whichever section they sit in.
 *
 * @param page The page as the phone folded it.
 * @return The rows in RAIL_KEYS order, leaving out any the page does not have.
 */
export function railRows(page: Page): Row[] {
  const rows = page.sections.flatMap((section) => section.rows);

  return RAIL_KEYS.flatMap((key) => rows.filter((row) => row.key === key));
}

/**
 * The Rail rows that show for the open setup, ready for SettingsRows. Each is shown by its own rules with
 * the open setup's pick laid over the values, then handed on with those rules taken off, so the plugin's
 * own check against the Day setup's layout does not hide it again.
 *
 * @param rows The Rail rows, from railRows.
 * @param values Every value the next save writes, by key.
 * @param look The open setup's look, or null for an empty setup, which leaves the values as they are.
 * @param platform The watch the page opened from.
 * @return The rows to draw.
 */
export function railShown(rows: Row[], values: Record<string, SettingValue>, look: Look | null, platform: string): Row[] {
  const laid = look ? Object.assign({}, values, { APPEARANCE_LAYOUT: pickOf(look) }) : values;

  return rows
    .filter((row) => !(platform === 'gabbro' && row.key && ROUND_HIDES.includes(row.key)))
    .filter((row) => shows(row, laid))
    .map((row) => Object.assign({}, row, { visibleWhen: undefined }));
}

/**
 * The page's sections without the Rail rows, for the Settings page, so none is drawn on both pages.
 *
 * @param sections The folded page's sections.
 * @return The sections with the Rail rows taken out, and any section left with no rows dropped.
 */
export function withoutRail(sections: Section[]): Section[] {
  return sections
    .map((section) => Object.assign({}, section, { rows: section.rows.filter((row) => !(row.key && RAIL_KEYS.includes(row.key))) }))
    .filter((section) => section.rows.length > 0);
}
