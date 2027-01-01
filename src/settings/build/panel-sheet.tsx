/**
 * The sheet a tapped panel opens: its name, its picture, and Swap and Clear, with Edit first for a plugin panel
 * or a complication, which opens the plugin editor on it. On a watch with no heart rate sensor a heart rate
 * panel says what the watch draws in its place, and keeps the pick for a watch that has one.
 */

import { Sheet } from '../../../paf/plugins/settings/app/components/sheet/sheet.tsx';
import { useShell } from '../../../paf/plugins/settings/app/context.tsx';
import type { PluginPageAction } from '../../../paf/plugins/settings/app/plugins/page-state';
import type { PickAt } from '../face';
import { shapeOf } from '../model/geometry';
import { panelOfId } from '../model/plugins';
import { hasHeartSensor, needsHeartSensor } from '../model/watch';
import { useBuild } from './build.tsx';
import { readoutOf } from './catalogue';
import { ASPECTS } from './palette';
import { PanelPicture, drawnReadout } from './watch.tsx';

/**
 * The open panel's sheet, or nothing while none is open.
 *
 * @return The sheet.
 */
export function PanelSheet() {
  const build = useBuild();
  const { look, sheet, open } = build;
  const shell = useShell<unknown, unknown, unknown, PluginPageAction<number, PickAt>>();
  const id = look && sheet >= 0 ? look.panels[sheet] : undefined;
  const plugin = id === undefined ? undefined : panelOfId(build.face.library, id);
  const readout = id === undefined || plugin ? null : readoutOf(id);

  if (!look || id === undefined || (!readout && !plugin)) {
    return null;
  }

  const drawn = drawnReadout(id, build.platform);
  const swapped = Boolean(readout) && !hasHeartSensor(build.platform) && needsHeartSensor(id) && drawn;
  const shape = readout ? readout.shape : shapeOf(id);

  return (
    <Sheet
      title={plugin ? plugin.name : (readout as NonNullable<typeof readout>).name}
      light
      onClose={build.closeSheet}
      foot={
        <>
          {plugin && (
            <button
              type="button"
              class="lb-sheet-button"
              data-part="button"
              onClick={() => {
                build.closeSheet();
                shell.dispatch({ type: 'edit', id: plugin.id as string });
              }}
            >
              Edit
            </button>
          )}
          <button type="button" class="lb-sheet-button" data-part="button" onClick={() => build.swapFrom(sheet)}>
            Swap
          </button>
          <button
            type="button"
            class="lb-sheet-button"
            data-part="button"
            onClick={() => {
              build.closeSheet();
              build.change({ type: 'clear', setup: open, cell: sheet });
            }}
          >
            Clear
          </button>
        </>
      }
    >
      <div
        class="lb-sheet-picture"
        style={{
          aspectRatio: ASPECTS[shape],
          maxWidth: shape === 'single' || shape === 'tall' ? '150px' : '300px',
        }}
      >
        <PanelPicture id={id} look={look} />
      </div>
      {swapped && drawn && readout && (
        <p class="lb-sheet-note">
          This watch has no heart rate sensor, so it shows {drawn.name} here. A watch with one shows {readout.name}.
        </p>
      )}
    </Sheet>
  );
}
