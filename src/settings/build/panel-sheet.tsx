/**
 * The sheet a tapped panel opens: its name, its picture, and Swap and Clear. On a watch with no heart rate
 * sensor a heart rate panel says what the watch draws in its place, and keeps the pick for a watch that has one.
 */

import { Sheet } from '../../../paf/plugins/settings/app/components/sheet/sheet.tsx';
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
  const id = look && sheet >= 0 ? look.panels[sheet] : undefined;
  const readout = id === undefined ? null : readoutOf(id);

  if (!look || id === undefined || !readout) {
    return null;
  }

  const drawn = drawnReadout(id, build.platform);
  const swapped = !hasHeartSensor(build.platform) && needsHeartSensor(id) && drawn;

  return (
    <Sheet
      title={readout.name}
      light
      onClose={build.closeSheet}
      foot={
        <>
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
          aspectRatio: ASPECTS[readout.shape],
          maxWidth: readout.shape === 'single' || readout.shape === 'tall' ? '150px' : '300px',
        }}
      >
        <PanelPicture id={id} look={look} />
      </div>
      {swapped && (
        <p class="lb-sheet-note">
          This watch has no heart rate sensor, so it shows {drawn.name} here. A watch with one shows {readout.name}.
        </p>
      )}
    </Sheet>
  );
}
