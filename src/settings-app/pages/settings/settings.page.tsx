/** LCARS's Settings page: each section the face's own pages do not draw, then the Backup card. */

import { useMemo } from 'preact/hooks';
import { useShell } from '../../../../paf/plugins/settings/app/context.tsx';
import { SettingsPage } from '../../../../paf/plugins/settings/app/rows/settings-page/settings.page.tsx';
import { backupApp } from '../../../../paf/plugins/settings/app/backup/backup';
import { settingsSections } from '../../app.sections';
import { MODEL, NAME, UUID } from '../../face';
import type { LcarsAction, LcarsState } from '../../face';
import type { LcarsChange, LcarsFace } from '../../models/doc';

/** The app a backup belongs to. */
const BACKUP_APP = backupApp(NAME, UUID);

/**
 * The Settings page, drawn from the store.
 *
 * @return The page.
 */
export function LcarsSettings() {
  const { page } = useShell<LcarsFace, LcarsChange, LcarsState, LcarsAction>();
  const sections = useMemo(() => settingsSections(page.sections), [page]);

  return <SettingsPage sections={sections} backup={{ app: BACKUP_APP, backup: MODEL.backup }} />;
}
