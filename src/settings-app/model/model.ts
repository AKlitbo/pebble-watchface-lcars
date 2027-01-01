/**
 * LCARS's model, its part of the Doc as the settings shell sees it: the setups and their jobs read out of
 * the saved settings, written back to the keys the watch reads, and each change made to them.
 */

import { applyChange } from './apply';
import { convert } from './convert';
import { PIN_KEY } from './doc';
import type { LcarsChange, LcarsFace } from './doc';
import type { FaceModel } from '../../../paf/plugins/settings/app/types';
import { PANEL_KEYS, readHandout, readPanels, writePanels } from './panel-stores';
import { writeFace } from './write';

/** Every key LCARS's model writes itself, so none is drawn as a row of the Settings page. */
export const MODEL_KEYS = [
  'APPEARANCE_LAYOUT',
  'APPEARANCE_THEME',
  'APPEARANCE_BAR_LABELS',
  'APPEARANCE_GAUGE_LEFT',
  'APPEARANCE_GAUGE_RIGHT',
  'APPEARANCE_ENGINEERING_CORE',
  'APPEARANCE_MIRROR_STARDATE',
  'APPEARANCE_MIRROR_TACTICAL',
  'APPEARANCE_MIRROR_ENGINEERING',
  'APPEARANCE_SLOT_LEFT_TOP',
  'APPEARANCE_SLOT_LEFT_BOTTOM',
  'APPEARANCE_SLOT_RIGHT_TOP',
  'APPEARANCE_SLOT_RIGHT_BOTTOM',
  'APPEARANCE_SLOTS_TACTICAL',
  'APPEARANCE_SLOTS_ENGINEERING',
  'APPEARANCE_SLOTS_TRANSPORTER',
  'APPEARANCE_SLOTS_KLINGON_TRANSPORTER',
  'APPEARANCE_NIGHT_SETUP',
  'APPEARANCE_QUIET_SETUP',
  'APPEARANCE_SETUPS',
  PIN_KEY,
  ...PANEL_KEYS,
];

/** The changes whose toast offers Undo, the ones that take something away. */
const OFFERS_UNDO: LcarsChange['type'][] = ['clear', 'preset', 'clearAll', 'start', 'copySetup', 'clearSetup', 'importSetup', 'takeOff', 'deletePanel', 'library', 'savePlace', 'addPanel', 'replace'];

/**
 * The line the page opens with when the day look had to go over a saved setup.
 *
 * @param index The setup it replaced.
 * @return The line.
 */
export function replacedLine(index: number): string {
  return 'Setup ' + (index + 1) + ' now holds the look on your watch, since all five setups were full.';
}

/**
 * The model for LCARS Stardate.
 *
 * @return The model.
 */
export function lcarsModel(): FaceModel<LcarsFace, LcarsChange> {
  return {
    read(values, _page, _platform, catalogue) {
      const converted = convert(values);
      const face = readPanels(converted.face, values, catalogue);

      return { face, toast: converted.replaced >= 0 ? { text: replacedLine(converted.replaced), undo: false } : null, handout: readHandout(face, values) };
    },
    write(face, _settings, handout) {
      const panels = writePanels(face, handout);
      const values = panels.refused ? null : writeFace(panels.face);

      if (panels.refused) {
        return { values: {}, refused: panels.refused, readings: panels.readings, assignment: null };
      }

      return values ? { values: { ...values, ...panels.values }, refused: null, readings: panels.readings, assignment: panels.assignment } : { values: {}, refused: 'There is no Day setup to save.', readings: panels.readings, assignment: null };
    },
    apply: (face, change) => applyChange(face, change),
    offersUndo: (change) => OFFERS_UNDO.includes(change.type),
    givesWay: (change) => OFFERS_UNDO.includes(change.type),
    // LCARS's opening line is a plain one that goes by itself, so there is no staying toast to keep
    keepsToast: () => true,
  };
}
