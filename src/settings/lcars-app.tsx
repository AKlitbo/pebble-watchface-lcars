/**
 * LCARS's app: Build underneath, with the watch, the Layout section, and Add Panels, and the Look and
 * Settings pages that open over it from the bar along the foot, all laid out by the shell's frame in the
 * LCARS skin. The Setups pill in the top bar opens the Setups sheet, and every edit lands in the setup it
 * has open.
 */

import { useMemo, useRef } from 'preact/hooks';
import { AppFrame } from '../../paf/plugins/settings/app/app.tsx';
import type { PageDef } from '../../paf/plugins/settings/app/app.tsx';
import { BackupCard } from '../../paf/plugins/settings/app/backup/backup-card.tsx';
import { Section } from '../../paf/plugins/settings/app/components/section/section.tsx';
import type { Tab } from '../../paf/plugins/settings/app/components/tab-bar/tab-bar.ts';
import { useShell } from '../../paf/plugins/settings/app/context.tsx';
import type { Section as PageSection } from '../../paf/plugins/settings/app/rows/page';
import { SettingsRows } from '../../paf/plugins/settings/app/rows/settings-rows/settings-rows.tsx';
import { rowsShown } from '../../paf/plugins/settings/app/rows/settings-rows/settings-rows.ts';
import { BACKUP_BYTES_MAX, backupApp } from './backup';
import { BACKUP_EXPORT_SHEET, BackupShare } from './backup-share.tsx';
import { BuildProvider } from './build/build.tsx';
import { BuildHome } from './build/home.tsx';
import { PanelSheet } from './build/panel-sheet.tsx';
import { Ghost, WatchSection } from './build/watch.tsx';
import { MODEL, NAME, UUID } from './face';
import type { LcarsAction, LcarsState } from './face';
import { LookPage } from './look/look.tsx';
import type { LcarsChange, LcarsFace } from './model/doc';
import { withHrvRule } from './rules';
import { settingsSections } from './sections';
import { SETUP_SHEETS } from './setups/sheets.tsx';
import { SetupsPill } from './setups/setups-pill.tsx';
import { SETUPS_SHEET } from './setups/setups';
import './skin/skin.scss';

/** The bar along the foot, Build first. */
const TABS: Tab[] = [
  { page: null, label: 'Build', icon: 'build' },
  { page: 'look', label: 'Look', icon: 'look' },
  { page: 'settings', label: 'Settings', icon: 'settings' },
];

/** The sheets the app opens by id: the Setups sheet with its sharing, and the backup's export. */
const SHEETS = { ...SETUP_SHEETS, [BACKUP_EXPORT_SHEET]: BackupShare };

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
  const dispatch = useRef(store.dispatch);

  dispatch.current = store.dispatch;

  // the Look page is kept from drawing again on every change elsewhere, so what opens the sheet stays the same
  const openSetups = useMemo(() => () => dispatch.current({ type: 'sheet', sheet: SETUPS_SHEET }), []);
  const pages: PageDef[] = [
    { id: 'look', title: 'Look', view: <LookPage open={state.open} openSetups={openSetups} /> },
    { id: 'settings', title: 'Settings', view: <SettingsPage /> },
  ];

  return (
    <BuildProvider open={state.open}>
      <AppFrame<LcarsState, LcarsAction>
        name={NAME}
        pill={<SetupsPill />}
        refused={REFUSED}
        resting={false}
        undoWorks={state.history.past.length > 0}
        watch={{ view: <WatchSection />, pinned: true, card }}
        home={<BuildHome />}
        tabs={TABS}
        pages={pages}
        sheets={SHEETS}
        layer={<PanelSheet />}
        overlay={<Ghost />}
      />
    </BuildProvider>
  );
}

/**
 * The Settings page: each section the face's own pages do not draw, with the row rules laid over them, then
 * the Backup card.
 *
 * @return The page.
 */
function SettingsPage() {
  const { page, platform, doc } = useShell<LcarsFace, LcarsChange, LcarsState, LcarsAction>();
  const sections = useMemo(() => settingsSections(page.sections), [page]);
  const shown = useMemo(() => withHrvRule(sections, doc.face, platform), [sections, doc.face, platform]);

  return (
    <>
      {shown.map((section) => (
        <SettingsCard key={section.id} section={section} />
      ))}
      <BackupCard app={BACKUP_APP} backup={MODEL.backup} most={BACKUP_BYTES_MAX} />
    </>
  );
}

/** One section's card, drawn only while a row in it shows, so a card never stands with its header over nothing. */
function SettingsCard({ section }: { section: PageSection }) {
  const { written } = useShell<LcarsFace, LcarsChange, LcarsState, LcarsAction>();

  // the rows read the values the next save writes, the model's own keys included, as the rows inside do
  if (rowsShown(section, written.values).length === 0) {
    return null;
  }

  return (
    <Section id={section.id} title={section.title}>
      <SettingsRows section={section} />
    </Section>
  );
}
