/** A setup's sharing: its code to copy out, or a box to paste someone's code into, over the open setup. */

import { useShell } from '../../../paf/plugins/settings/app/context.tsx';
import { ShareSheet } from '../../../paf/plugins/settings/app/components/share-sheet/share-sheet.tsx';
import type { ShellState } from '../../../paf/plugins/settings/app/store/shell';
import type { LcarsChange, LcarsFace } from '../model/doc';
import type { OpenAction, OpenState } from '../../../paf/plugins/settings/app/library/open-setup';
import { readImport } from './setups';

/** What the sheet says on a phone. */
const WORDS = {
  name: 'Setup',
  out: 'Copy this code to keep the setup or share it. Plugin panels stay behind, since they belong to this phone.',
  in: 'Paste a setup code to put it on the open setup in place of what is there. Undo brings the old one back.',
};

/** The export's line in a browser, which keeps its plugin panels apart from any phone. */
const BROWSER_OUT = 'Copy this code to keep the setup or share it. Plugin panels stay behind, since they belong to this browser.';

/**
 * The setup's import or export sheet, whichever the store has open.
 *
 * @return The sheet.
 */
export function SetupShare() {
  const { state, doc, host, change } = useShell<LcarsFace, LcarsChange, ShellState<LcarsFace, LcarsChange> & OpenState, OpenAction>();
  const take = (text: string) => {
    const read = readImport(doc.face, state.open, text);

    if (read.change) {
      change(read.change);
    }

    return { words: read.words, done: read.change !== null };
  };

  return <ShareSheet words={host.away ? { ...WORDS, out: BROWSER_OUT } : WORDS} take={take} />;
}
