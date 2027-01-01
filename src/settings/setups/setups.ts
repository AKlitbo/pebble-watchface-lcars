/**
 * LCARS's Setups sheet and pill: the five setups handed to the settings plugin's library sheet as entries,
 * with LCARS's noun, its starters, and a setup's own sharing as its setup code.
 *
 * Everything here is plain, so the specs drive it with no page. setups-sheet.tsx and setups-pill.tsx
 * read the store and hand it over.
 */

import { NAME_MAX, nameFor } from '../model/codec';
import { STARTERS, applyChange } from '../model/apply';
import type { LcarsChange, LcarsFace } from '../model/doc';
import { ID_EMPTY } from '../model/geometry';
import type { Look } from '../model/look';
import { copyLook, setupOf } from '../model/look';
import { codeOf } from '../model/write';
import { ROLE_NONE, copySource, roleTags } from '../../../paf/plugins/settings/app/library/role-library';
import type { LibraryEntry, Noun } from '../../../paf/plugins/settings/app/library/role-library';
import type { LibraryView } from '../../../paf/plugins/settings/app/library/types';
import { ROW_TYPES } from '../../../paf/plugins/settings/app/rows/page';
import type { Section } from '../../../paf/plugins/settings/app/rows/page';
import type { ShellAction } from '../../../paf/plugins/settings/app/store/shell';
import type { OpenAction } from './open';

/** What LCARS calls an entry of its library. */
export const SETUP_NOUN: Noun = { one: 'Setup', many: 'Setups' };

/** The sheets the Setups pill opens, and the setup's sharing opens in its place. */
export const SETUPS_SHEET = 'setups';
export const SETUP_IMPORT_SHEET = 'setup-import';
export const SETUP_EXPORT_SHEET = 'setup-export';

/**
 * The id of the page's Saved Setups section, made from its heading. Its rows sit in the Setups sheet
 * under Use For, so the Settings page leaves the section out.
 */
export const SETUPS_SECTION = 'saved-setups';

/**
 * The first id a Plugin panel takes, just past the built-in catalogue. A Plugin panel's number names a
 * panel in this phone's library, so a setup's export leaves every id from here up out.
 */
export const FIRST_PLUGIN_ID = 108;

/**
 * What Replace With offers besides a copy: one whole look for each frame style, named for the layout and
 * frame it starts from, such as Klingon Stardate, so the button says it replaces the whole setup rather than
 * picking a frame style. The open layout's presets sit on the palette's Presets tab, since a preset changes
 * only the panels.
 */
export const STARTER_CHOICES: { id: string; name: string }[] = STARTERS.map((starter) => ({ id: starter.id, name: starter.name + ' Stardate' }));

/** What the sheet says when a job or a name is given to a setup with nothing in it. */
export const FILL_FIRST = 'This setup is empty. Pick what to start it from under Replace With first.';

/** What the sheet says when Clear is tapped on the Day setup. */
export const DAY_NOT_CLEARED = 'The watch always wears a Day setup. Give Day to another setup before clearing this one.';

/** What the import says to a text that is not a setup code. */
export const NOT_A_CODE = 'The text is not a setup code exported from LCARS Stardate.';

/**
 * The name a setup goes by: the one the wearer gave it, the name its look gives it, such as
 * "Stardate, Classic", or its number for an empty one.
 *
 * @param face LCARS's part.
 * @param index The setup.
 * @return The name.
 */
export function setupName(face: LcarsFace, index: number): string {
  const setup = face.setups[index];

  if (!setup) {
    return SETUP_NOUN.one + ' ' + (index + 1);
  }

  return setup.name || nameFor(setupOf(setup.look));
}

/**
 * The setups as the library sheet reads them: the name the wearer gave each one, or empty for one
 * still called by its look, and whether it holds a look at all. A setup with no job and no name then
 * reads Spare, or Empty for one holding nothing.
 *
 * @param face LCARS's part.
 * @return One entry a setup, in order.
 */
export function entriesOf(face: LcarsFace): LibraryEntry[] {
  return face.setups.map((setup) => ({ name: setup ? setup.name : '', empty: !setup }));
}

/**
 * The Setups pill's words: the open setup's name, and its jobs after it, such as "Bridge" and "Day, Night".
 *
 * @param face LCARS's part.
 * @param open The open setup.
 * @return The name, and the jobs joined, empty for a spare setup.
 */
export function pillLabel(face: LcarsFace, open: number): { name: string; roles: string } {
  return { name: setupName(face, open), roles: roleTags(face, open).join(', ') };
}

/**
 * A look as the code its export hands over. Plugin panels are left out, since their numbers mean nothing
 * on another phone, and each one's cells read empty, as the Clay page's export does.
 *
 * @param look The look.
 * @return The setup code.
 */
export function exportCode(look: Look): string {
  const shared = copyLook(look);

  shared.panels = shared.panels.map((id) => (id >= FIRST_PLUGIN_ID ? ID_EMPTY : id));
  return codeOf(shared);
}

/**
 * A pasted setup code, read onto the open setup. The model corrects a code the watch would draw
 * differently and refuses one that does not read, so the change runs here first to say which.
 *
 * @param face LCARS's part.
 * @param open The open setup.
 * @param text What the wearer pasted.
 * @return The change to make, or null for text that is not a code, and the line to show under the box.
 */
export function readImport(face: LcarsFace, open: number, text: string): { change: LcarsChange | null; words: string } {
  const change: LcarsChange = { type: 'importSetup', setup: open, code: text.trim() };

  return applyChange(face, change).face === face ? { change: null, words: NOT_A_CODE } : { change, words: '' };
}

/**
 * The page's Saved Setups rows that are settings, such as the night schedule, which sit in the Setups
 * sheet with the jobs they decide. The section's headings and its kept rows are left out.
 *
 * @param sections The page's sections.
 * @return The rows as a section, or undefined when there are none.
 */
export function setupRows(sections: Section[]): Section | undefined {
  const section = sections.find((each) => each.id === SETUPS_SECTION);
  const rows = section ? section.rows.filter((row) => ROW_TYPES.includes(row.type) && row.type !== 'text' && row.type !== 'heading') : [];

  return section && rows.length > 0 ? { ...section, rows } : undefined;
}

/** What the Setups sheet reads and changes. */
export interface SetupsInput {
  face: LcarsFace;
  open: number;
  /** The page's own rows under Use For. */
  rows?: Section;
  change: (change: LcarsChange) => void;
  dispatch: (action: ShellAction<LcarsFace, LcarsChange> | OpenAction) => void;
}

/**
 * The Setups sheet as the plugin's library sheet draws it: the five setups, the open one's name and jobs,
 * the starters, and what each control changes. Each control makes one change, so each is one undo step.
 *
 * @param input LCARS's part, the open setup, the rows under Use For, and the store's two ways to act.
 * @return The library's view.
 */
export function setupsView(input: SetupsInput): LibraryView {
  const { face, open, change, dispatch } = input;
  const setup = face.setups[open];
  const entries = entriesOf(face);
  const source = copySource(face, entries, open);
  const say = (text: string) => dispatch({ type: 'toast', text });

  return {
    noun: SETUP_NOUN,
    entries,
    open,
    day: face.day,
    night: face.night,
    quiet: face.quiet,
    name: setup ? setup.name : '',
    // a setup with no name of its own goes by its look's, so the box shows that rather than its number
    placeholder: setup ? nameFor(setupOf(setup.look)) : undefined,
    nameMax: NAME_MAX,
    rows: input.rows,
    starters: STARTER_CHOICES,
    copyName: source === null ? null : setupName(face, source),
    close: () => dispatch({ type: 'sheet', sheet: null }),
    // the sheet stays up, so the wearer can set up each setup in turn
    openEntry: (index) => dispatch({ type: 'openSetup', setup: index }),
    // the model refuses a name or a job on an empty setup, so the sheet says why rather than doing nothing
    rename: (name) => (setup ? change({ type: 'rename', setup: open, name }) : say(FILL_FIRST)),
    setRole: (role, index) => (index !== ROLE_NONE && !face.setups[index] ? say(FILL_FIRST) : change({ type: 'role', role, setup: index })),
    start: (id) => change({ type: 'start', setup: open, starter: id }),
    copy: () => {
      if (source !== null) {
        change({ type: 'copySetup', setup: open, from: source });
      }
    },
    clear: () => (open === face.day ? say(DAY_NOT_CLEARED) : change({ type: 'clearSetup', setup: open })),
    // the setup's sharing opens in this sheet's place, and closing it comes back here
    exportEntry: () => {
      if (setup) {
        dispatch({ type: 'sheet', sheet: SETUP_EXPORT_SHEET, exportText: exportCode(setup.look), back: SETUPS_SHEET });
      }
    },
    importEntry: () => dispatch({ type: 'sheet', sheet: SETUP_IMPORT_SHEET, back: SETUPS_SHEET }),
  };
}
