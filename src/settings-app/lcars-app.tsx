/**
 * LCARS's app: Build underneath, with the watch and Add Panels, and the Look, Plugins, and Settings pages that
 * open over it from the bar along the foot, all laid out by the shell's frame in the LCARS skin. It opens on
 * Look, where the frame style, the layout, and the theme are picked, and back from every other tab lands
 * there. The Setups pill in the top bar opens the Setups sheet, and every edit lands in the setup it has open. The plugin editor covers the Plugins page, or stands in its place when it opens from Build.
 */

import { useMemo, useRef } from 'preact/hooks';
import { AppFrame } from '../../paf/plugins/settings/app/app.tsx';
import type { PageDef } from '../../paf/plugins/settings/app/app.tsx';
import type { LeaveCheck } from '../../paf/plugins/settings/app/components/page/page.ts';
import { pluginCanStep } from '../../paf/plugins/settings/app/plugins/page-state';
import { PickSheet } from '../../paf/plugins/settings/app/plugins/pick-sheet/pick-sheet.tsx';
import { panelShare } from '../../paf/plugins/settings/app/plugins/panel-share.tsx';
import { pluginEditorCover, pluginsPage } from '../../paf/plugins/settings/app/plugins/plugins-page.tsx';
import { useShell } from '../../paf/plugins/settings/app/context.tsx';
import { SettingsPage } from '../../paf/plugins/settings/app/rows/settings-page/settings-page.tsx';
import { usePinnable } from '../../paf/plugins/settings/app/wide';
import { backupApp } from '../../paf/plugins/settings/app/backup/backup';
import { BACKUP_EXPORT_SHEET, BackupShareSheet } from '../../paf/plugins/settings/app/backup/backup-share.tsx';
import { SETUPS_SHEET } from '../../paf/plugins/settings/app/library/setups';
import { SetupsPill, setupSheets } from '../../paf/plugins/settings/app/library/setup-sheets.tsx';
import { pluginTabActions, waitingPicks, withPluginsBadge } from '../../paf/plugins/settings/app/plugins/tabs';
import { BuildProvider } from './build/build.tsx';
import { BuildHome } from './build/home.tsx';
import { PanelSheet } from './build/panel-sheet.tsx';
import { pinnedNow } from './build/pin';
import { Ghost, WatchSection } from './build/watch.tsx';
import { MODEL, NAME, OPENS_ON, UUID } from './face';
import type { LcarsAction, LcarsState } from './face';
import { LookPage } from './look/look.tsx';
import { SETUP_RULES } from './model/apply';
import type { LcarsChange, LcarsFace } from './model/doc';
import { withHrvRule } from './rules';
import { pluginNotes, settingsSections } from './sections';
import { LcarsPlugins, lcarsPorts } from './plugins/plugin-ports.tsx';
import { TABS } from './plugins/tabs';
import './plugins/plugins.scss';
import './skin/skin.scss';

/** What the plugin panels' sharing sheet says. */
const WORDS = {
  name: 'Plugin Panels',
  out: 'Copy this to keep these panels or share them. Import Panels on the Plugins tab brings them in, here or on another phone.',
  in: 'Paste plugin panels someone exported. They join your panels unplaced, and Undo takes them back out.',
};

/**
 * The plugin panels' import or export sheet. An import takes only the sizes LCARS draws, at the look controls
 * LCARS leaves out, and leaves the panels unplaced.
 */
const PanelShare = panelShare<LcarsChange>({ name: NAME, words: WORDS, libraryChange: (library, note) => ({ type: 'library', library, note }) });

/**
 * The sheets the app opens by id: the Setups sheet with its sharing, the backup's export, the picker, and the
 * plugin panels' import and export.
 */
const SHEETS = { ...setupSheets(SETUP_RULES), [BACKUP_EXPORT_SHEET]: BackupShareSheet, pick: PickSheet, import: PanelShare, export: PanelShare };

/** What a save that left the setups out says, around its reason. */
const REFUSED = { lead: 'Setups not saved.', tail: 'The watch keeps its last saved setups until then.' };

/** The app a backup belongs to. */
const BACKUP_APP = backupApp(NAME, UUID);

/**
 * The whole app, drawn from the store.
 *
 * @return The app.
 */
export function App() {
  const store = useShell<LcarsFace, LcarsChange, LcarsState, LcarsAction>();
  const { state } = store;
  const card = useRef<HTMLDivElement>(null);
  // the open plugin editor's check before its page closes, so a draft that cannot be kept yet holds the page open
  const leave = useRef<LeaveCheck | null>(null);
  const notes = useMemo(() => pluginNotes(store.page.sections), [store.page]);
  const dispatch = useRef(store.dispatch);
  const pinnable = usePinnable();
  const ports = useMemo(() => lcarsPorts(store.platform), [store.platform]);

  dispatch.current = store.dispatch;

  // the Look page is kept from drawing again on every change elsewhere, so what opens the sheet stays the same
  const openSetups = useMemo(() => () => dispatch.current({ type: 'sheet', sheet: SETUPS_SHEET }), []);
  const pages: PageDef[] = [
    pluginsPage(notes),
    { id: 'look', title: 'Look', view: <LookPage open={state.open} openSetups={openSetups} /> },
    { id: 'settings', title: 'Settings', view: <LcarsSettings /> },
  ];

  return (
    <LcarsPlugins>
      <BuildProvider open={state.open}>
        <AppFrame<LcarsState, LcarsAction>
          name={NAME}
          pill={<SetupsPill rules={SETUP_RULES} />}
          refused={REFUSED}
          resting={state.editing !== null}
          undoWorks={state.history.past.length > 0 && pluginCanStep(state, 'undo')}
          watch={{ view: <WatchSection />, pinned: pinnedNow(store.doc.face.pin, pinnable), card }}
          home={<BuildHome />}
          opensOn={OPENS_ON}
          tabs={withPluginsBadge(TABS, waitingPicks(ports, store.doc.face, state.open, store.catalogue).length)}
          pages={pages}
          cover={pluginEditorCover(state, store.doc.face.library, leave)}
          leave={leave}
          tabActions={pluginTabActions}
          sheets={SHEETS}
          layer={<PanelSheet />}
          overlay={<Ghost />}
        />
      </BuildProvider>
    </LcarsPlugins>
  );
}

/**
 * The Settings page: each section the face's own pages do not draw, with the row rules laid over them, then
 * the Backup card.
 *
 * @return The page.
 */
function LcarsSettings() {
  const { page, platform, doc } = useShell<LcarsFace, LcarsChange, LcarsState, LcarsAction>();
  const sections = useMemo(() => settingsSections(page.sections), [page]);
  const shown = useMemo(() => withHrvRule(sections, doc.face, platform), [sections, doc.face, platform]);

  return <SettingsPage sections={shown} backup={{ app: BACKUP_APP, backup: MODEL.backup }} />;
}
