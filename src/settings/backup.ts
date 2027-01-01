/**
 * LCARS's side of the full backup: its Setups group, and how a backup's values are read and written. The
 * settings plugin's backup does the rest.
 *
 * Setups holds every key the model writes, the Plugin panel library among them, since the five setups,
 * their jobs, the panels they place, and the keys the watch wears them from only make sense together. Where
 * each reading sits on this watch stays behind, and the save works it out again. Settings holds every other
 * row, the Rail and the night schedule included. A backup from a 2.x page holds the same keys, so it reads through the same conversion as a
 * phone moving from the Clay page.
 */

import type { BackupApp, BackupModel } from '../../paf/plugins/settings/app/backup/backup';
import { count } from '../../paf/plugins/settings/app/backup/backup';
import { writeDoc } from '../../paf/plugins/settings/app/store/doc';
import { readSettings } from '../../paf/plugins/settings/app/store/values';
import { withoutStamps } from '../../paf/plugins/settings/app/plugins/plugin-view';
import type { LibraryPanel } from '../../paf/plugins/settings/app/plugins/plugin-view';
import type { SettingValue } from '../../paf/plugins/settings/app/store/values';
import type { FaceModel } from '../../paf/plugins/settings/app/types';
import type { LcarsChange, LcarsFace } from './model/doc';
import { MODEL_KEYS } from './model/model';
import { KEPT_KEY, LIBRARY_KEY, PANELS_KEY } from './model/panel-stores';
import { FACE_SECTIONS } from './sections';

/** The most bytes a pasted backup can run to. The setups are about a kilobyte and the settings a few more. */
export const BACKUP_BYTES_MAX = 32 * 1024;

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
 * The keys no backup carries: where each reading sits on this watch and the panels it keeps for a reinstall.
 * The save works both out again from the setups and the library.
 */
export const LOCAL_KEYS = [PANELS_KEY, KEPT_KEY];

/** The library's text with each complication's pick stamp taken off, since a pick belongs to the phone it was made on. */
function libraryWithoutStamps(value: SettingValue): SettingValue {
  try {
    const parsed = JSON.parse(String(value));

    return parsed && typeof parsed === 'object' && Array.isArray(parsed.panels) ? JSON.stringify({ ...parsed, panels: withoutStamps(parsed.panels as LibraryPanel[]) }) : value;
  } catch (error) {
    return value;
  }
}

/** The Setups group's line: what it replaces, and how many setups the backup holds. */
function setupsLine(read: LcarsFace): string {
  const used = read.setups.filter((setup) => setup !== null).length;

  return 'Replaces all five setups and their Day, Night, and Quiet Time jobs. The backup has ' + count(used, 'setup') + ' in use.';
}

/**
 * LCARS's backup.
 *
 * @param model LCARS's model, which reads and writes the Setups group.
 * @return The backup's model.
 */
export function lcarsBackup(model: FaceModel<LcarsFace, LcarsChange>): BackupModel<LcarsFace> {
  return {
    groups: [
      {
        id: SETUPS_GROUP,
        label: 'Setups',
        keys: MODEL_KEYS.filter((key) => !LOCAL_KEYS.includes(key)),
        sections: FACE_SECTIONS,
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
    read: (values, page, platform, catalogue) => {
      const opened = model.read(values, page, platform, catalogue);

      return { doc: { settings: readSettings(page, values), face: opened.face }, notes: { [SETUPS_GROUP]: opened.toast ? opened.toast.text : '' } };
    },
    write: (doc) => writeDoc(model, doc).values,
  };
}
