/**
 * The sheet a tapped panel opens: its name and its picture, with Gridlock's foot. A plugin panel or a
 * complication leads with the way into the plugin editor at the full width, then Swap Panel opens the picker in
 * the panel's place and Remove takes it off with Undo on the toast. The framework's card under the picture says
 * which complication it follows and where to pick what it shows, or what the plugin editor sets. On a watch with
 * no heart rate sensor a heart rate panel says what the watch draws in its place, and keeps the pick for a watch
 * that has one.
 */

import { Sheet } from '../../../../paf/plugins/settings/app/components/sheet/sheet.component.tsx';
import { useShell } from '../../../../paf/plugins/settings/app/context.tsx';
import type { PluginPageAction } from '../../../../paf/plugins/settings/app/plugins/page-state';
import { FollowsCard, editWords } from '../../../../paf/plugins/settings/app/plugins/follows-card/follows-card.component.tsx';
import type { PickAt } from '../../face';
import { shapeOf } from '../../models/geometry';
import { LCARS_CONTROLS, PANELS } from '../../services/plugins';
import { hasHeartSensor, needsHeartSensor } from '../../models/watch';
import { useBuild } from './build.context.tsx';
import { readoutOf } from '../../models/catalogue';
import { ASPECTS } from './palette';
import { PanelPicture, drawnReadout } from './watch.component.tsx';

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
  const plugin = id === undefined ? undefined : PANELS.panelOf(build.face.library, id);
  const readout = id === undefined || plugin ? null : readoutOf(id);

  if (!look || id === undefined || (!readout && !plugin)) {
    return null;
  }

  const drawn = drawnReadout(id, build.platform);
  const swapped = Boolean(readout) && !hasHeartSensor(build.platform) && needsHeartSensor(id) && drawn;
  const shape = readout ? readout.shape : shapeOf(id);

  return (
    <Sheet
      title={plugin ? plugin.name : swapped ? swapped.name : (readout as NonNullable<typeof readout>).name}
      light
      onClose={build.closeSheet}
      foot={
        <div class="lb-sheet-foot">
          {plugin && (
            <button
              type="button"
              class="lb-sheet-button is-primary"
              data-part="button-primary"
              onClick={() => {
                build.closeSheet();
                shell.dispatch({ type: 'edit', id: plugin.id as string });
              }}
            >
              {editWords(plugin)}
            </button>
          )}
          <button type="button" class="lb-sheet-button" data-part="button" onClick={() => build.swapFrom(sheet)}>
            ⇄ Swap Panel
          </button>
          {/* the foot leaves room for one word, so the full name goes to a screen reader */}
          <button
            type="button"
            class="lb-sheet-button is-danger"
            data-part="button"
            data-tone="danger"
            aria-label="Remove from This Setup"
            onClick={() => {
              build.closeSheet();
              build.change({ type: 'clear', setup: open, cell: sheet });
            }}
          >
            Remove
          </button>
        </div>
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
      {plugin && <FollowsCard panel={plugin} catalogue={shell.catalogue} controls={LCARS_CONTROLS} />}
      {swapped && drawn && readout && (
        <p class="lb-sheet-note">
          This watch has no heart rate sensor, so it shows {drawn.name} here. A watch with one shows {readout.name}.
        </p>
      )}
    </Sheet>
  );
}
