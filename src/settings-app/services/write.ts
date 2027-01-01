/**
 * Writes LCARS's part of the Doc back to the keys the watch reads, in the forms the Clay page saved
 * them in.
 *
 * The Day setup goes out through the ordinary keys, as the even pick with its family's Mirrored switch,
 * the pair the Clay page saves. Everything the Day setup does not use, such as another family's panels
 * or the gauges on a layout that draws none, goes out as it was read. So a save after opening writes
 * the same values the watch already holds, and only what the wearer changed moves.
 *
 * A select goes out as its text and a switch as a boolean, the forms the Clay page keeps, so a
 * downgrade to a Clay page reads them as it always did.
 */

import { jobCode, libraryText } from '../../../paf/plugins/settings/app/library/setup-library';
import { PIN_KEY } from '../models/doc';
import type { LcarsFace } from '../models/doc';
import { LIST_KEYS } from './convert';
import { SLOT_KEYS } from '../models/geometry';
import type { Family } from './setup-look';
import { MIRROR_FAMILIES, MIRROR_KEYS, SETUP_CODES, drawsMirrored, familyOf, hasCore, hasGauges, mirrorFamilyOf } from './setup-look';
import { formatList } from './panels';
import type { Settings } from './values';

/**
 * Every key LCARS's part writes, in the forms the Clay page saved them in.
 *
 * @param face The part. Its Day setup has to hold a look.
 * @return The values by key, or null when the Day setup is empty and there is no look to write.
 */
export function writeFace(face: LcarsFace): Settings | null {
  const daySetup = face.setups[face.day];

  if (!daySetup) {
    return null;
  }

  const day = daySetup.look;
  const dayFamily = familyOf(day.layout);
  const dayMirror = mirrorFamilyOf(day.layout);
  const panels = (family: Family): number[] => (family === dayFamily ? day.panels : face.families[family]);
  const values: Settings = {
    APPEARANCE_LAYOUT: String(day.layout * 2),
    APPEARANCE_THEME: String(day.theme),
    APPEARANCE_BAR_LABELS: String(day.labels),
    APPEARANCE_GAUGE_LEFT: String(hasGauges(day.layout) ? day.gaugeLeft : face.rails.gaugeLeft),
    APPEARANCE_GAUGE_RIGHT: String(hasGauges(day.layout) ? day.gaugeRight : face.rails.gaugeRight),
    APPEARANCE_ENGINEERING_CORE: String(hasCore(day.layout) ? day.core : face.rails.core),
    APPEARANCE_NIGHT_SETUP: jobCode(face, face.night, SETUP_CODES),
    APPEARANCE_QUIET_SETUP: jobCode(face, face.quiet, SETUP_CODES),
    APPEARANCE_SETUPS: libraryText(face, SETUP_CODES),
    [PIN_KEY]: face.pin ? '1' : '0',
  };

  MIRROR_FAMILIES.forEach((family) => {
    values[MIRROR_KEYS[family]] = family === dayMirror ? drawsMirrored(day) : face.mirrors[family];
  });

  panels('stardate').forEach((id, slot) => {
    values[SLOT_KEYS[slot]] = String(id);
  });

  (Object.keys(LIST_KEYS) as (keyof typeof LIST_KEYS)[]).forEach((family) => {
    values[LIST_KEYS[family]] = formatList(panels(family));
  });

  return values;
}
