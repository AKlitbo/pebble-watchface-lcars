/** LCARS's Setups sheet, the settings plugin's library sheet over the five setups. */

import { useMemo } from 'preact/hooks';
import { useShell } from '../../../paf/plugins/settings/app/context.tsx';
import { LibrarySheet } from '../../../paf/plugins/settings/app/library/library-sheet.tsx';
import type { ShellState } from '../../../paf/plugins/settings/app/store/shell';
import type { LcarsChange, LcarsFace } from '../model/doc';
import type { OpenAction, OpenState } from '../../../paf/plugins/settings/app/library/open-setup';
import { setupRows, setupsView } from './setups';

/**
 * The Setups sheet over the builder.
 *
 * @return The sheet.
 */
export function SetupsSheet() {
  const { state, doc, page, change, dispatch } = useShell<LcarsFace, LcarsChange, ShellState<LcarsFace, LcarsChange> & OpenState, OpenAction>();
  const rows = useMemo(() => setupRows(page.sections), [page]);

  return <LibrarySheet view={setupsView({ face: doc.face, open: state.open, rows, change, dispatch })} />;
}
