/**
 * Starts LCARS's settings app through the settings plugin: the host with the page rules laid over what it
 * opens with, the model, and the app under the shell's store.
 */

import { ShellProvider } from '../../paf/plugins/settings/app/context.tsx';
import type { Host } from '../../paf/plugins/settings/app/host/host';
import { startSettingsApp } from '../../paf/plugins/settings/app/start.tsx';
import type { SettingsEntry } from '../../paf/plugins/settings/app/types';
import { MODEL, NAME, UUID, reduce, startState } from './face';
import type { LcarsToast } from './face';
import { App } from './lcars-app.tsx';
import { withClayNightSchedule } from './model/convert';
import type { LcarsChange, LcarsFace } from './model/doc';
import { withDistanceUnit } from './rules';
import { KEPT_TYPES } from './sections';

/**
 * The host with the Distance Unit rule run over what it opens with, so a browser host, which folds the page
 * with none of the phone's features, opens on the same unit the phone would. A phone moving from the Clay
 * page also keeps the night schedule its watch runs, rather than opening on the new Never.
 *
 * @param host The phone, or the browser host in a browser.
 * @return The same host.
 */
export function ruledHost(host: Host): Host {
  return { ...host, getSettings: () => host.getSettings().then((opened) => withDistanceUnit({ ...opened, values: withClayNightSchedule(opened.values) })) };
}

/**
 * Draws the app into an element once the phone has answered.
 *
 * @param host The phone, or the browser host in a browser.
 * @param root Where the app goes.
 * @return Resolves once the app is on the page.
 */
export function startLcars(host: Host, root: HTMLElement): Promise<void> {
  const ruled = ruledHost(host);

  return startSettingsApp<LcarsFace, LcarsChange>(
    {
      name: NAME,
      // the file holds Antonio Bold alone, so it is named as 700 and a lighter weight takes it unthickened
      skin: { fonts: [{ family: 'Antonio', asset: 'antonio.woff2', weight: 700 }] },
      keptTypes: KEPT_TYPES,
      // the Build page's warnings read the phone's plugins, so the page asks for them before it opens
      plugins: true,
      model: () => MODEL,
      draw: (opened) => (
        <ShellProvider
          model={MODEL}
          reduce={reduce}
          start={() => startState(opened.doc, opened.toast as LcarsToast | null)}
          host={ruled}
          platform={opened.platform}
          page={opened.page}
          notKept={opened.notKept}
          assignment={opened.handout}
          catalogue={opened.catalogue}
        >
          <App />
        </ShellProvider>
      ),
    },
    ruled,
    root
  );
}

/** LCARS's app as the settings plugin's dev page and site build start it. */
export const entry: SettingsEntry = { name: NAME, uuid: UUID, start: startLcars };
