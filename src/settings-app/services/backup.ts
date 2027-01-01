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

import type { BackupModel } from '../../../paf/plugins/settings/app/backup/backup';
import { backupHas } from '../../../paf/plugins/settings/app/backup/backup';
import type { LcarsFace } from '../models/doc';
import { PIN_KEY } from '../models/doc';
import { MODEL_KEYS } from './model';
import { KEPT_KEY, PANELS_KEY } from '../../../paf/plugins/settings/app/plugins/numbered-panels';
import { FACE_SECTIONS } from '../app.sections';
import { SETUPS_SECTION, SETUP_NOUN } from '../../../paf/plugins/settings/app/library/setups';

/** The key the five setups are saved under, whose codes name the library's panels by watch number. */
const SETUPS_KEY = 'APPEARANCE_SETUPS';

/** The Setups group's id. */
export const SETUPS_GROUP = 'setups';

/**
 * The keys no backup carries: where each reading sits on this watch and the panels it keeps for a reinstall,
 * which the save works out again from the setups and the library, and the pin, which belongs to this phone.
 */
export const LOCAL_KEYS = [PANELS_KEY, KEPT_KEY, PIN_KEY];

/** The Setups group's line: what it replaces, and how many setups and plugin panels the backup holds. */
export function setupsLine(read: LcarsFace): string {
  const used = read.setups.filter((setup) => setup !== null).length;

  return 'Replaces all five setups with their Day, Night, and Quiet Time jobs, and the plugin panel library. ' + backupHas(SETUP_NOUN, used, read.library);
}

/**
 * LCARS's backup. A setup names its Plugin panels by watch number, so the Setups group holds the library, and
 * setups that came without it, or with one that cannot go in, turn the whole backup away.
 */
export const LCARS_BACKUP: BackupModel<LcarsFace> = {
  groups: [
    {
      id: SETUPS_GROUP,
      label: 'Setups',
      keys: MODEL_KEYS.filter((key) => !LOCAL_KEYS.includes(key)),
      // the night schedule says when the Night setup takes over, so it goes with the setups rather than
      // staying behind with Settings, which a backup made in a browser leaves unticked
      sections: [...FACE_SECTIONS, SETUPS_SECTION],
      library: { looks: SETUPS_KEY },
      line: setupsLine,
      take: (_face, read) => read,
    },
  ],
  local: LOCAL_KEYS,
  holds: 'every setup and setting',
  noun: SETUP_NOUN,
};
