/**
 * Specs for LCARS's side of the full backup.
 *
 * The Setups group has to hold every key the model writes, since the setups, their jobs, and the keys the
 * watch wears them from only make sense together. Worth pinning are that no key of the model's files under
 * Settings, where an import of Settings alone would set it over the setups, and that a backup's setups come
 * back through the same conversion a phone moving from the Clay page takes.
 */

import { describe, expect, test } from 'vitest';
import config from '../pkjs/config';
import { applyImport, makeBackup, planImport, SETTINGS_GROUP } from '../../paf/plugins/settings/app/backup/backup';
import { readPage } from '../../paf/plugins/settings/app/rows/page';
import { writeDoc } from '../../paf/plugins/settings/app/store/doc';
import { readSettings } from '../../paf/plugins/settings/app/store/values';
import { LOCAL_KEYS, SETUPS_GROUP, backupApp } from './backup';
import { MODEL } from './face';
import { MODEL_KEYS } from './model/model';
import { KEPT_TYPES } from './sections';
import { loadExport, shown } from './testing/fixtures';

const PAGE = readPage(config, 'emery', KEPT_TYPES);

/** The Doc a phone holding these saved settings opens on. */
function openOn(values: Record<string, unknown>) {
  return { settings: readSettings(PAGE, values), face: MODEL.read(values, PAGE, 'emery', null).face };
}

describe('the backup', () => {
  /**
   * A key of the model's under Settings would let an import of Settings alone change a look the wearer did not
   * tick. Where each reading sits on this watch stays behind, since another watch's slots mean nothing here.
   */
  test('files every key the model writes but the readings handout under Setups and none under Settings', () => {
    const doc = openOn(loadExport('synthetic-tactical-roles'));
    const file = makeBackup(MODEL.backup, { app: backupApp('LCARS Stardate', 'uuid'), page: PAGE, platform: 'emery', values: writeDoc(MODEL, doc).values });

    const result = { setups: Object.keys(file.groups[SETUPS_GROUP]).sort(), settings: Object.keys(file.groups[SETTINGS_GROUP]).filter((key) => MODEL_KEYS.includes(key)) };

    expect(result).toEqual({ setups: MODEL_KEYS.filter((key) => !LOCAL_KEYS.includes(key)).sort(), settings: [] });
  });

  /** A backup's five setups and their jobs come back whole on a fresh phone, or the wearer's Night look is lost. */
  test('brings a backup\'s setups and jobs back on a fresh phone', () => {
    const made = openOn(loadExport('synthetic-tactical-roles'));
    const file = makeBackup(MODEL.backup, { app: backupApp('LCARS Stardate', 'uuid'), page: PAGE, platform: 'emery', values: writeDoc(MODEL, made).values });
    const fresh = openOn(loadExport('synthetic-fresh-install'));
    const plan = planImport(MODEL.backup, { page: PAGE, platform: 'emery', doc: fresh, values: writeDoc(MODEL, fresh).values }, file);

    const result = shown(applyImport(MODEL.backup, PAGE, fresh, plan, [SETUPS_GROUP]).face);

    expect(result).toEqual(shown(made.face));
  });
});
