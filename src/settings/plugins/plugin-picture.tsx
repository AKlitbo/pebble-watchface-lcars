/** A Plugin panel as LCARS draws it on a look, for the watch, the palette, the picker, and the plugin pages. */

import { useShell } from '../../../paf/plugins/settings/app/context.tsx';
import { panelView } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import type { ReadingChars } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import type { PanelDef } from '../../../paf/ts/readings/plugin-panels';
import { PANEL_CHARS } from '../../pkjs/reading-chars';
import type { LcarsAction, LcarsState } from '../face';
import type { LcarsChange, LcarsFace } from '../model/doc';
import { LAYOUT_STARDATE, cultureOf } from '../model/geometry';
import type { Look } from '../model/look';
import { SHAPE_ROOM, shapeOfSize } from '../model/plugins';
import { panelBox } from './panel-colours';
import { PanelPreview } from './panel-preview';

/** The characters LCARS's panel fonts hold. It groups no digits, as the readings feature is started. */
export const LCARS_CHARS: ReadingChars = { label: PANEL_CHARS, digitGroup: '' };

/**
 * A Plugin panel as LCARS draws it on a look, in that look's theme and frame style.
 *
 * @param props The panel, the look it is drawn on, and the phone's readings.
 * @return The picture.
 */
export function PluginPicture({ panel, look }: { panel: PanelDef; look: Look | null }) {
  const { catalogue } = useShell<LcarsFace, LcarsChange, LcarsState, LcarsAction>();
  const layout = look ? look.layout : LAYOUT_STARDATE;
  const theme = look ? look.theme : 0;
  const shape = shapeOfSize(panel.size);

  return <PanelPreview view={panelView(panel, catalogue, LCARS_CHARS)} shape={shape} rows={panel.style === 'rows'} box={panelBox(theme, layout, panel.colours)} culture={cultureOf(layout)} room={SHAPE_ROOM[shape]} bordered={panel.border !== false} labelsRight={Boolean(look && look.labels === 1)} />;
}
