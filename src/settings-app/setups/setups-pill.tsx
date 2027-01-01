/** The pill at the start of the status bar that names the open setup and its jobs, and opens the Setups sheet. */

import { useShell } from '../../../paf/plugins/settings/app/context.tsx';
import { LibraryPill } from '../../../paf/plugins/settings/app/library/library-pill.tsx';
import type { ShellState } from '../../../paf/plugins/settings/app/store/shell';
import type { LcarsChange, LcarsFace } from '../model/doc';
import type { OpenAction, OpenState } from '../../../paf/plugins/settings/app/library/open-setup';
import { SETUPS_SHEET, SETUP_NOUN, pillLabel } from './setups';

/**
 * The Setups pill.
 *
 * @return The pill.
 */
export function SetupsPill() {
  const { state, doc } = useShell<LcarsFace, LcarsChange, ShellState<LcarsFace, LcarsChange> & OpenState, OpenAction>();
  const pill = pillLabel(doc.face, state.open);

  return <LibraryPill noun={SETUP_NOUN} name={pill.name} roles={pill.roles} sheet={SETUPS_SHEET} />;
}
