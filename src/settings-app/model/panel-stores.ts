/**
 * The three Plugin panel stores the phone keeps beside the setups: the library, where each reading sits on
 * the watch, and the placed panels the watch keeps for a reinstall. This file reads them into LCARS's part
 * and writes them back from one slot handout, so the stores and the setup codes always name the same panels.
 */

import { newPanelId } from '../../../paf/plugins/settings/app/plugins/model';
import { withControls } from '../../../paf/plugins/settings/app/plugins/ports';
import type { LibraryPanel } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import { readReadingsPanels } from '../../../paf/ts/pkjs/wire';
import { assignmentFrom, panelSettings, panelsFromKept, readKeptPanels, readLibraryState } from '../../../paf/ts/readings/plugin-panels';
import type { PanelCatalogue, PanelDef, SlotAssignment } from '../../../paf/ts/readings/plugin-panels';
import type { LcarsFace } from './doc';
import { FAMILIES } from './look';
import { LCARS_CONTROLS, keptPlugins, layoutIds, listNumbered, lookNumbered, sizesByNumber, sparedFamilies } from './plugins';
import { readText } from '../../../paf/plugins/settings/app/store/values';
import type { Settings } from './values';

/** The library's key, which the watch never reads. */
export const LIBRARY_KEY = 'READINGS_PANEL_LIBRARY';

/** Where each placed reading sits, which the watch reads. */
export const PANELS_KEY = 'READINGS_PANELS';

/** The placed panels the watch keeps for a reinstall. */
export const KEPT_KEY = 'READINGS_PANELS_KEPT';

/** Every key the Plugin panel stores take. */
export const PANEL_KEYS = [LIBRARY_KEY, PANELS_KEY, KEPT_KEY];

/** Why a save leaves the setups out when the placed panels need more than the watch has. */
export const TOO_MANY = 'Too many readings to save. Remove a reading or a plugin panel.';

/** A library read back with an id for every panel, and each watch number held by one panel at most. */
function cleanLibrary(panels: readonly PanelDef[]): LibraryPanel[] {
  const library: LibraryPanel[] = [];
  const numbers = new Set<number>();

  panels.forEach((panel) => {
    const kept: LibraryPanel = panel.id ? { ...panel } : { ...panel, id: newPanelId(library) };

    // a number two panels claim belongs to the first, and the second waits for a new one when it is placed
    if (kept.number !== undefined && numbers.has(kept.number)) {
      delete kept.number;
    }

    if (kept.number !== undefined) {
      numbers.add(kept.number);
    }

    library.push(kept);
  });

  return library;
}

/**
 * LCARS's part with its Plugin panel library read in, and every list's Plugin panels checked against it.
 *
 * An empty library with placed panels the watch kept is a reinstall, or a phone that lost its settings and
 * got the watch's back, so the library is rebuilt from what the watch kept, the way Gridlock's page does.
 * Without that every placed panel would read as empty and the first save would write it away. A Plugin
 * panel whose number no library panel holds then reads as empty, since the watch has no record to draw for
 * it either. A 2.1.1 save holds no Plugin panels and no library, so it reads as it always did.
 *
 * @param face The part as convert read it.
 * @param values The settings the phone keeps.
 * @param catalogue The phone's plugins, which name a rebuilt panel.
 * @return The part with its library.
 */
export function readPanels(face: LcarsFace, values: Record<string, unknown>, catalogue: PanelCatalogue | null): LcarsFace {
  let library = cleanLibrary(readLibraryState(readText(values, LIBRARY_KEY, '')).panels);
  const kept = library.length === 0 ? readKeptPanels(readText(values, KEPT_KEY, '')) : [];

  if (kept.length > 0) {
    const made: PanelDef[] = [];
    const lists = [...face.setups.map((setup) => (setup ? setup.look.panels : [])), ...FAMILIES.map((family) => face.families[family])];

    // the watch kept each panel's header, border, and colours, which LCARS draws in its own look, so they come
    // back at the defaults the editor saves
    library = panelsFromKept(kept, readReadingsPanels(readText(values, PANELS_KEY, '')), sizesByNumber(lists), catalogue, () => {
      const id = newPanelId(made);

      made.push({ id } as PanelDef);
      return id;
    }).map((panel) => withControls(panel, LCARS_CONTROLS));
  }

  const setups = face.setups.map((setup) => (setup ? { ...setup, look: { ...setup.look, panels: keptPlugins(setup.look.panels, library) } } : null));
  const families = { ...face.families };

  FAMILIES.forEach((family) => {
    families[family] = keptPlugins(face.families[family], library);
  });

  return { ...face, setups, families, library };
}

/**
 * Where the watch reads each placed reading from, as the last save left it, which the next save hands out
 * from so a reading keeps its slots and does not blink to dashes while the watch catches up.
 *
 * @param face The part as read.
 * @param values The settings the phone keeps.
 * @return The handout READINGS_PANELS describes.
 */
export function readHandout(face: LcarsFace, values: Record<string, unknown>): SlotAssignment {
  return assignmentFrom(face.library, readReadingsPanels(readText(values, PANELS_KEY, '')));
}

/** What a save writes for Plugin panels, and the part with each list written under the numbers it handed out. */
export interface PanelsWritten {
  /** The part with every Plugin panel's cells under the number the save handed out. */
  face: LcarsFace;
  /** The three stores. Empty when the save was refused. */
  values: Settings;
  /** How many readings the placed panels take. */
  readings: number;
  /** Why the setups are left out, or null. */
  refused: string | null;
  /** Where the save put each reading, or null for a refused save. */
  assignment: SlotAssignment | null;
}

/**
 * What one save writes for Plugin panels, from one slot handout.
 *
 * Every saved list counts, the spare setups and the family lists too, since a list names a panel only by
 * its number. The numbers the page holds go in first, so a placed panel keeps its number and the codes stay
 * as they are, and the slots start from the last save's, so a reading keeps its place on the watch. The
 * lists are then written under the numbers the handout settled on. With more readings than the watch has,
 * the stores are left out and the save is refused, so the watch keeps the last setups that fit.
 *
 * @param face The part.
 * @param last What the last save handed out, or null for none.
 * @return The stores, the count, and the part as the codes write it.
 */
export function writePanels(face: LcarsFace, last: SlotAssignment | null): PanelsWritten {
  const ids = layoutIds(face);
  // the watch keeps its own copy of the family keys too, so a reinstall hands those back with the three looks,
  // and their panels go first in the kept text beside the looks'
  const spared = ids.slice(face.setups.length);
  const watchIds = [...[face.day, face.night, face.quiet].filter((index) => index >= 0).map((index) => ids[index]), ...spared];
  const before: SlotAssignment = { numbers: {}, slots: { ...(last ? last.slots : {}) }, sizes: { ...(last ? last.sizes : {}) }, used: 0, over: false, repacked: false };

  face.library.forEach((panel) => {
    if (panel.id && panel.number !== undefined) {
      before.numbers[panel.id] = panel.number;
    }
  });

  const settings = panelSettings(ids, watchIds, face.library, before);
  const readings = settings.assignment.used;

  if (settings.assignment.over) {
    return { face, values: {}, readings, refused: TOO_MANY, assignment: null };
  }

  const numbers = settings.assignment.numbers;
  const setups = face.setups.map((setup) => (setup ? { ...setup, look: lookNumbered(setup.look, face.library, numbers) } : null));
  const families = { ...face.families };

  sparedFamilies(face).forEach((family) => {
    families[family] = listNumbered(face.families[family], face.library, numbers);
  });

  return {
    face: { ...face, setups, families },
    values: { [PANELS_KEY]: settings.readingsPanels, [KEPT_KEY]: settings.kept, [LIBRARY_KEY]: settings.libraryText },
    readings,
    refused: null,
    assignment: settings.assignment,
  };
}
