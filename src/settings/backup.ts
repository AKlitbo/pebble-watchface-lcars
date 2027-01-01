/**
 * LCARS's side of the full backup: its Setups group, and how a backup's values are read and written. The
 * settings plugin's backup does the rest.
 *
 * Setups holds every key the model writes, the Plugin panel library among them, and the night schedule, since
 * the five setups, their jobs, when Night takes over, the panels they place, and the keys the watch wears them
 * from only make sense together. Where each reading sits on this watch stays behind, and the save works it out
 * again. The pin belongs to this phone and stays behind too. Settings holds every other row, the Rail
 * included. A backup holds the same keys a 2.x phone saved from the Clay page, so it reads through the same
 * conversion as a phone moving from that page. Only the settings app makes backups, and its save always
 * writes the library, so setups that come without one are turned away.
 */

import type { BackupApp, BackupModel } from '../../paf/plugins/settings/app/backup/backup';
import { PANELS_NOT_A_BACKUP, backupHas, libraryError } from '../../paf/plugins/settings/app/backup/backup';
import { PANELS_FORMAT } from '../../paf/ts/readings/plugin-panels';
import { writeDoc } from '../../paf/plugins/settings/app/store/doc';
import { readSettings } from '../../paf/plugins/settings/app/store/values';
import { withoutStamps } from '../../paf/plugins/settings/app/plugins/plugin-view';
import type { LibraryPanel } from '../../paf/plugins/settings/app/plugins/plugin-view';
import type { SettingValue } from '../../paf/plugins/settings/app/store/values';
import type { FaceModel } from '../../paf/plugins/settings/app/types';
import type { LcarsChange, LcarsFace } from './model/doc';
import { PIN_KEY } from './model/doc';
import { MODEL_KEYS } from './model/model';
import { KEPT_KEY, LIBRARY_KEY, PANELS_KEY } from './model/panel-stores';
import { FACE_SECTIONS } from './sections';
import { SETUPS_SECTION, SETUP_NOUN } from './setups/setups';

/** The key the five setups are saved under, whose codes name the library's panels by watch number. */
const SETUPS_KEY = 'APPEARANCE_SETUPS';

/** The Setups group's id. */
export const SETUPS_GROUP = 'setups';

/**
 * The face a backup belongs to.
 *
 * @param name The face's name.
 * @param uuid The face's uuid.
 * @return The app a backup carries.
 */
export function backupApp(name: string, uuid: string): BackupApp {
  return { uuid, name };
}

/**
 * The keys no backup carries: where each reading sits on this watch and the panels it keeps for a reinstall,
 * which the save works out again from the setups and the library, and the pin, which belongs to this phone.
 */
export const LOCAL_KEYS = [PANELS_KEY, KEPT_KEY, PIN_KEY];

/** The library's text with each complication's pick stamp taken off, since a pick belongs to the phone it was made on. */
function libraryWithoutStamps(value: SettingValue): SettingValue {
  try {
    const parsed = JSON.parse(String(value));

    return parsed && typeof parsed === 'object' && Array.isArray(parsed.panels) ? JSON.stringify({ ...parsed, panels: withoutStamps(parsed.panels as LibraryPanel[]) }) : value;
  } catch (error) {
    return value;
  }
}

/** The Setups group's line: what it replaces, and how many setups and plugin panels the backup holds. */
export function setupsLine(read: LcarsFace): string {
  const used = read.setups.filter((setup) => setup !== null).length;

  return 'Replaces all five setups with their Day, Night, and Quiet Time jobs, and the plugin panel library. ' + backupHas(SETUP_NOUN, used, read.library);
}

/**
 * LCARS's backup.
 *
 * @param model LCARS's model, which reads and writes the Setups group.
 * @param name The face's name, for a library from a newer one.
 * @return The backup's model.
 */
export function lcarsBackup(model: FaceModel<LcarsFace, LcarsChange>, name: string): BackupModel<LcarsFace> {
  return {
    groups: [
      {
        id: SETUPS_GROUP,
        label: 'Setups',
        keys: MODEL_KEYS.filter((key) => !LOCAL_KEYS.includes(key)),
        // the night schedule says when the Night setup takes over, so it goes with the setups rather than
        // staying behind with Settings, which a backup made in a browser leaves unticked
        sections: [...FACE_SECTIONS, SETUPS_SECTION],
        // a backup's setup codes name its own library's numbers, so the readings handout starts afresh from them
        clears: { [PANELS_KEY]: '', [KEPT_KEY]: '' },
        fresh: true,
        line: setupsLine,
        take: (_face, read) => read,
      },
    ],
    local: LOCAL_KEYS,
    exportValue: (key, value) => (key === LIBRARY_KEY ? libraryWithoutStamps(value) : value),
    holds: 'every setup and setting',
    waits: 'Export waits until your setups can save.',
    otherFormat: { format: PANELS_FORMAT, words: PANELS_NOT_A_BACKUP },
    // a setup names its Plugin panels by watch number, so setups that came without their library, or with one
    // that cannot go in, would name this phone's panels. the whole backup is turned away, as Gridlock's is
    refuse: (group, values) => (group === SETUPS_GROUP ? libraryError({ name, library: values[LIBRARY_KEY], looks: { noun: SETUP_NOUN, held: values[SETUPS_KEY] !== undefined } }) : null),
    read: (values, page, platform, catalogue) => {
      const opened = model.read(values, page, platform, catalogue);

      return { doc: { settings: readSettings(page, values), face: opened.face }, notes: { [SETUPS_GROUP]: opened.toast ? opened.toast.text : '' } };
    },
    write: (doc) => writeDoc(model, doc).values,
  };
}
