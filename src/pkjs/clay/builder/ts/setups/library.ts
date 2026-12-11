/**
 * The saved setups library: five rows, each a setup code and an optional name, and which rows the
 * Night and Quiet Time setups are.
 *
 * The library rides the setups component's own message key as JSON. The watch never reads it, so the
 * rows the Night and Quiet Time setups name are also written to two stores of their own, which the
 * watch does read.
 */

// TODO: reading, repairing, and writing the library are copied from the mosaic family's
// core/pkjs/clay/builder/ts/layout/modes.ts. lift both into the framework once a third face keeps a library

import { NO_SETUP, cleanName, decodeSetup } from './codec';

/** How many setups the library keeps. */
export const SETUP_COUNT = 5;

/** The library's own version, so a later shape can tell an older one apart. */
export const LIBRARY_VERSION = 1;

/** A role with no setup assigned. */
export const NONE = -1;

/** One saved setup: its code, and the name the wearer gave it, or an empty name for the one its look gives. */
export interface Entry {
  name: string;
  code: string;
}

/** The library: a row for each setup, empty rows as null, and the Night and Quiet Time rows. */
export interface Library {
  v: number;
  setups: (Entry | null)[];
  night: number;
  quiet: number;
}

/**
 * A library with every row empty and no role assigned.
 *
 * @return The library.
 */
export function emptyLibrary(): Library {
  const setups: (Entry | null)[] = [];

  while (setups.length < SETUP_COUNT) {
    setups.push(null);
  }

  return { v: LIBRARY_VERSION, setups: setups, night: NONE, quiet: NONE };
}

/** A role's row, kept only when it is a row number that holds a setup. */
function roleRow(value: unknown, setups: (Entry | null)[]): number {
  const row = typeof value === 'number' ? value : parseInt(String(value), 10);

  return !isNaN(row) && row >= 0 && row < SETUP_COUNT && setups[row] ? row : NONE;
}

/**
 * Reads the library back from its saved text, repairing anything wrong.
 *
 * A first run, a value never saved, and a damaged one all land here, so this never throws. A row
 * whose code does not read is emptied, a name is cut to its limit, and a role pointing at an empty row
 * goes back to none. A library from a later version is read the same way, keeping what it understands.
 *
 * @param raw The saved text.
 * @return The library, always with SETUP_COUNT rows.
 */
export function readLibrary(raw: string | null | undefined): Library {
  let parsed: Partial<Library>;

  try {
    parsed = JSON.parse(raw || '') || {};
  } catch (error) {
    parsed = {};
  }

  const library = emptyLibrary();
  const rows = Array.isArray(parsed.setups) ? parsed.setups : [];

  for (let row = 0; row < SETUP_COUNT; row++) {
    const entry = rows[row];

    if (entry && typeof entry === 'object' && typeof entry.code === 'string' && decodeSetup(entry.code)) {
      library.setups[row] = { name: typeof entry.name === 'string' ? cleanName(entry.name) : '', code: entry.code };
    }
  }

  library.night = roleRow(parsed.night, library.setups);
  library.quiet = roleRow(parsed.quiet, library.setups);
  return library;
}

/**
 * The library as the text its message key saves.
 *
 * @param library The library.
 * @return Its JSON.
 */
export function writeLibrary(library: Library): string {
  return JSON.stringify(library);
}

/**
 * The code the watch wears for a role: the row it names, or the marker for none.
 *
 * @param library The library.
 * @param row The role's row, or NONE.
 * @return The row's code, or NO_SETUP.
 */
export function roleCode(library: Library, row: number): string {
  const entry = row >= 0 && row < SETUP_COUNT ? library.setups[row] : null;

  return entry ? entry.code : NO_SETUP;
}

/**
 * Brings back rows for setups the watch still wears when the library itself was lost.
 *
 * The library lives only in the phone's saved settings. A phone that loses them gets the Night and
 * Quiet Time codes back from the watch, but an empty library. Publishing that would send "no setup"
 * and clear both from the watch, so an empty library with either code on its store first gets a row
 * for each, assigned again. A library with any row in it is left alone.
 *
 * @param library The library as read.
 * @param night The Night setup's store.
 * @param quiet The Quiet Time setup's store.
 * @return The library, with the rows brought back when it was empty.
 */
export function rebuildFromCodes(library: Library, night: string, quiet: string): Library {
  const empty = library.setups.every(function (entry) { return !entry; });

  if (!empty) {
    return library;
  }

  const rebuilt = emptyLibrary();
  let next = 0;

  if (decodeSetup(night)) {
    rebuilt.setups[next] = { name: '', code: night };
    rebuilt.night = next;
    next++;
  }

  if (decodeSetup(quiet)) {
    // the same look for both roles keeps one row rather than two copies of it
    if (rebuilt.night !== NONE && quiet === night) {
      rebuilt.quiet = rebuilt.night;
    } else {
      rebuilt.setups[next] = { name: '', code: quiet };
      rebuilt.quiet = next;
    }
  }

  return rebuilt;
}
