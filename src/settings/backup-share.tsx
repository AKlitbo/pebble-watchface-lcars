/** The backup's export: its text to copy out. Its import has its own sheet on the Settings page's Backup card. */

import { useShell } from '../../paf/plugins/settings/app/context.tsx';
import { ShareSheet } from '../../paf/plugins/settings/app/components/share-sheet/share-sheet.tsx';
import type { LcarsAction, LcarsState } from './face';
import type { LcarsChange, LcarsFace } from './model/doc';

/** The sheet's id, the one the Backup card opens. */
export const BACKUP_EXPORT_SHEET = 'backup-export';

/** What the export says on a phone. */
const PHONE_OUT = 'Copy this and keep it somewhere safe. It holds your saved places, so share it only with people you trust. Import Settings puts it all back, here or on another phone.';

/** What the export says in a browser, which keeps its backups apart from any phone. */
const BROWSER_OUT = 'Copy this and keep it somewhere safe. It holds your saved places, so share it only with people you trust. Import Settings puts it all back, here, on your phone, or in another browser.';

/**
 * The backup's export sheet. It only ever opens as an export, so a pasted text is never read here.
 *
 * @return The sheet.
 */
export function BackupShare() {
  const { host } = useShell<LcarsFace, LcarsChange, LcarsState, LcarsAction>();

  return <ShareSheet words={{ name: 'All Settings', out: host.away ? BROWSER_OUT : PHONE_OUT }} take={() => ({ words: '', done: false })} />;
}
