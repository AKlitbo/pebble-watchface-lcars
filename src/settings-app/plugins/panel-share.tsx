/**
 * The Plugins tab's sharing: plugin panels to copy out, or a box to paste someone's into the library. An
 * import takes only the sizes LCARS draws, and leaves the panels unplaced, as Gridlock's does.
 */

import { useShell } from '../../../paf/plugins/settings/app/context.tsx';
import { BACKUP_FORMAT } from '../../../paf/plugins/settings/app/backup/backup';
import { ShareSheet } from '../../../paf/plugins/settings/app/components/share-sheet/share-sheet.tsx';
import { newPanelId } from '../../../paf/plugins/settings/app/plugins/model';
import { withControls } from '../../../paf/plugins/settings/app/plugins/ports';
import type { LibraryPanel } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import { importPanels } from '../../../paf/ts/readings/plugin-panels';
import type { PanelDef } from '../../../paf/ts/readings/plugin-panels';
import type { LcarsAction, LcarsState } from '../face';
import type { LcarsChange, LcarsFace } from '../model/doc';
import { LCARS_CONTROLS } from '../model/plugins';
import { LCARS_SIZES } from './plugin-ports';

/** What the sheet says. */
const WORDS = {
  name: 'Plugin Panels',
  out: 'Copy this to keep these panels or share them. Import Panels on the Plugins tab brings them in, here or on another phone.',
  in: 'Paste plugin panels someone exported. They join your panels unplaced, and Undo takes them back out.',
};

/** What a settings backup pasted here is told. */
export const BACKUP_NOT_PANELS = 'This is a settings backup, not plugin panels. Import it with Import Settings on the Settings tab.';

/** What a panel at a size LCARS does not draw is told. */
export const SIZES_LCARS_DRAWS = 'LCARS draws Single, Tall, Wide, and Full panels only.';

/**
 * Pasted text with the panels at a size LCARS does not draw taken out, each named with why. Text that is not
 * a panels export comes back as it is, for the import to refuse.
 *
 * @param text What the wearer pasted.
 * @return The text to import, the panels refused, and whether it was a settings backup.
 */
export function withLcarsSizes(text: string): { text: string; refused: { name: string; reason: string }[]; backup: boolean } {
  let parsed: { format?: unknown; panels?: unknown };

  try {
    parsed = JSON.parse(text);
  } catch (error) {
    return { text, refused: [], backup: false };
  }

  if (parsed && typeof parsed === 'object' && parsed.format === BACKUP_FORMAT) {
    return { text, refused: [], backup: true };
  }

  if (!parsed || typeof parsed !== 'object' || !Array.isArray(parsed.panels)) {
    return { text, refused: [], backup: false };
  }

  const refused: { name: string; reason: string }[] = [];
  const panels = (parsed.panels as unknown[]).filter((entry, index) => {
    const raw = (entry && typeof entry === 'object' ? entry : {}) as Partial<PanelDef>;

    if (LCARS_SIZES.some((size) => size.key === raw.size)) {
      return true;
    }

    refused.push({ name: typeof raw.name === 'string' && raw.name !== '' ? raw.name : 'Panel ' + (index + 1), reason: SIZES_LCARS_DRAWS });
    return false;
  });

  return { text: refused.length > 0 ? JSON.stringify({ ...parsed, panels }) : text, refused, backup: false };
}

/**
 * What a panel import does with pasted text: the library with the panels it took, and the line saying how many
 * it took and why it refused any.
 *
 * @param library The library as it stands.
 * @param text What the wearer pasted.
 * @return The library with the panels taken, or null when it took none, and the line to show.
 */
export function readPanelImport(library: readonly LibraryPanel[], text: string): { library: LibraryPanel[] | null; words: string } {
  const sized = withLcarsSizes(text.trim());

  if (sized.backup) {
    return { library: null, words: BACKUP_NOT_PANELS };
  }

  let held: PanelDef[] = library.slice();
  const result = importPanels(sized.text, library, () => {
    const id = newPanelId(held);

    held = held.concat([{ id } as PanelDef]);
    return id;
  });

  if (result.error) {
    return { library: null, words: result.error };
  }

  const refused = [...sized.refused, ...result.refused].map((each) => each.name + ': ' + each.reason).join(' ');
  const taken = result.taken.length === 0 ? 'Took no panels.' : result.taken.length === 1 ? 'Took 1 panel.' : 'Took ' + result.taken.length + ' panels.';

  // a panel from a face that offers a header, a border, or colours comes in at the defaults, as LCARS draws it.
  // the import adds the panels it takes after the library's own
  const brought = (result.library as LibraryPanel[]).map((panel, index) => (index >= library.length ? withControls(panel, LCARS_CONTROLS) : panel));

  return { library: result.taken.length > 0 ? brought : null, words: (taken + ' ' + refused).trim() };
}

/**
 * The panels' import or export sheet, whichever the store has open.
 *
 * @return The sheet.
 */
export function PanelShare() {
  const { doc, change } = useShell<LcarsFace, LcarsChange, LcarsState, LcarsAction>();
  const take = (text: string) => {
    const read = readPanelImport(doc.face.library, text);

    if (read.library) {
      change({ type: 'library', library: read.library, note: read.words });
    }

    return { words: read.words, done: Boolean(read.library) };
  };

  return <ShareSheet words={WORDS} take={take} />;
}
