/**
 * LCARS's app: Build underneath, with the watch and Add Panels, and the Look, Plugins, and Settings pages that
 * open over it from the bar along the foot, all laid out by the shell's frame in the LCARS skin. It opens on
 * Look, where the frame style, the layout, and the theme are picked, and back from every other tab lands
 * there. The Setups pill in the top bar opens the Setups sheet, and every edit lands in the setup it has open. The plugin editor covers the Plugins page, or stands in its place when it opens from Build.
 */

import { useMemo, useRef } from 'preact/hooks';
import { AppFrame } from '../../paf/plugins/settings/app/app.component.tsx';
import type { PageDef } from '../../paf/plugins/settings/app/app.component.tsx';
import type { LeaveCheck } from '../../paf/plugins/settings/app/components/page/page.ts';
import { pluginCanStep } from '../../paf/plugins/settings/app/plugins/page-state';
import { PickSheet } from '../../paf/plugins/settings/app/plugins/pick-sheet/pick-sheet.component.tsx';
import { panelShare } from '../../paf/plugins/settings/app/plugins/panel-share.component.tsx';
import { pluginEditorCover, pluginsPage } from '../../paf/plugins/settings/app/plugins/plugins.page.tsx';
import { useShell } from '../../paf/plugins/settings/app/context.tsx';
// imported up here so the Settings page's stylesheets land ahead of the backup sheet's and the pages' own
import { LcarsSettings } from './pages/settings/settings.page.tsx';
import { usePinnable } from '../../paf/plugins/settings/app/wide';
import { BACKUP_EXPORT_SHEET, BackupShareSheet } from '../../paf/plugins/settings/app/backup/backup-share.component.tsx';
import { SETUPS_SHEET, SETUP_NOUN } from '../../paf/plugins/settings/app/library/setups';
import { SetupsPill, setupSheets } from '../../paf/plugins/settings/app/library/setup-sheets.component.tsx';
import { pluginTabActions, waitingPicks, withPluginsBadge } from '../../paf/plugins/settings/app/plugins/tabs';
import { BuildProvider } from './pages/build/build.context.tsx';
import { BuildHome } from './pages/build/build.page.tsx';
import { PanelSheet } from './pages/build/panel-sheet.component.tsx';
import { pinnedNow } from './pages/build/pin';
import { Ghost, WatchSection } from './pages/build/watch.component.tsx';
import { NAME, OPENS_ON } from './face';
import type { LcarsAction, LcarsState } from './face';
import { LookPage } from './pages/look/look.page.tsx';
import { SETUP_RULES } from './services/apply';
import type { LcarsChange, LcarsFace } from './models/doc';
import { pluginNotes } from './app.sections';
import { LcarsPlugins, lcarsPorts } from './pages/plugins/plugin-ports.tsx';
import { TABS } from './app.tabs';
import './components/plugin-picture/plugin-picture.component.scss';
import './skin/skin.scss';

/**
 * The plugin panels' import or export sheet. An import takes only the sizes LCARS draws, at the look controls
 * LCARS leaves out, and leaves the panels unplaced.
 */
const PanelShare = panelShare<LcarsChange>({ name: NAME, libraryChange: (library, note) => ({ type: 'library', library, note }) });

/**
 * The sheets the app opens by id: the Setups sheet with its sharing, the backup's export, the picker, and the
 * plugin panels' import and export.
 */
const SHEETS = { ...setupSheets(SETUP_RULES), [BACKUP_EXPORT_SHEET]: BackupShareSheet, pick: PickSheet, import: PanelShare, export: PanelShare };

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
          noun={SETUP_NOUN}
          canStep={pluginCanStep}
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
