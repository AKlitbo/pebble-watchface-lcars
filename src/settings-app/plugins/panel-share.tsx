/**
 * The Plugins tab's sharing: plugin panels to copy out, or a box to paste someone's into the library. An
 * import takes only the sizes LCARS draws, at the look controls LCARS leaves out, and leaves the panels
 * unplaced, as Gridlock's does.
 */

import { useShell } from '../../../paf/plugins/settings/app/context.tsx';
import { ShareSheet } from '../../../paf/plugins/settings/app/components/share-sheet/share-sheet.tsx';
import { usePlugins } from '../../../paf/plugins/settings/app/plugins/ports';
import { readPanelImport } from '../../../paf/plugins/settings/app/plugins/panel-import';
import { NAME } from '../face';
import type { LcarsAction, LcarsState } from '../face';
import type { LcarsChange, LcarsFace } from '../model/doc';

/** What the sheet says. */
const WORDS = {
  name: 'Plugin Panels',
  out: 'Copy this to keep these panels or share them. Import Panels on the Plugins tab brings them in, here or on another phone.',
  in: 'Paste plugin panels someone exported. They join your panels unplaced, and Undo takes them back out.',
};

/**
 * The panels' import or export sheet, whichever the store has open.
 *
 * @return The sheet.
 */
export function PanelShare() {
  const { doc, change } = useShell<LcarsFace, LcarsChange, LcarsState, LcarsAction>();
  const { ports } = usePlugins();
  const take = (text: string) => {
    const read = readPanelImport(ports, NAME, doc.face.library, text);

    if (read.library) {
      change({ type: 'library', library: read.library, note: read.words });
    }

    return { words: read.words, done: Boolean(read.library) };
  };

  return <ShareSheet words={WORDS} take={take} />;
}
