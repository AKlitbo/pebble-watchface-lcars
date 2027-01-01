/**
 * What each key the look spans holds before the wearer saves anything. The Clay page's rows take their
 * defaults from here, and the settings app reads a key the phone has nothing for as the same value, so
 * both open on the face the watch draws fresh from settings_schema.c.
 *
 * The Clay page bundles this file into the phone's code, so it reads the presets straight from their
 * JSON rather than through geometry.ts, which the phone's code has no other use for.
 */

import slotPresets from '../../data/slot-presets.json';
import tacticalPresets from '../../data/tactical-presets.json';
import engineeringPresets from '../../data/engineering-presets.json';
import transporterPresets from '../../data/transporter-presets.json';
import klingonTransporterPresets from '../../data/klingon-transporter-presets.json';

/** The Layout pick the watch starts on, Stardate. */
export const DEFAULT_PICK = 0;

/** The Frame Theme the watch starts on, Classic. */
export const DEFAULT_THEME = 0;

/** Bar Labels on the left, the face as it has always been drawn. */
export const DEFAULT_LABELS = 0;

/** Transporter's left gauge starts on the battery, the tall battery panel's id. */
export const DEFAULT_GAUGE_LEFT = 72;

/** Transporter's right gauge starts on the step goal, the tall step goal panel's id. */
export const DEFAULT_GAUGE_RIGHT = 64;

/** Engineering's power core starts on the battery, the tall battery panel's id. */
export const DEFAULT_CORE = 72;

/** The Stardate layout's four panels, the sensors block down the left with the heart rate over the steps. */
export const DEFAULT_SLOTS: number[] = slotPresets.default;

/** What a role key holds for no setup. */
export const DEFAULT_ROLE_CODE = '0';

/** Every key the look spans, with the value the Clay page saves for it before the wearer changes anything. */
export const LOOK_DEFAULTS = {
  APPEARANCE_LAYOUT: DEFAULT_PICK,
  APPEARANCE_THEME: DEFAULT_THEME,
  APPEARANCE_BAR_LABELS: DEFAULT_LABELS,
  APPEARANCE_GAUGE_LEFT: DEFAULT_GAUGE_LEFT,
  APPEARANCE_GAUGE_RIGHT: DEFAULT_GAUGE_RIGHT,
  APPEARANCE_ENGINEERING_CORE: DEFAULT_CORE,
  APPEARANCE_MIRROR_STARDATE: false,
  APPEARANCE_MIRROR_TACTICAL: false,
  APPEARANCE_MIRROR_ENGINEERING: false,
  APPEARANCE_SLOT_LEFT_TOP: String(DEFAULT_SLOTS[0]),
  APPEARANCE_SLOT_LEFT_BOTTOM: String(DEFAULT_SLOTS[1]),
  APPEARANCE_SLOT_RIGHT_TOP: String(DEFAULT_SLOTS[2]),
  APPEARANCE_SLOT_RIGHT_BOTTOM: String(DEFAULT_SLOTS[3]),
  APPEARANCE_SLOTS_TACTICAL: tacticalPresets.default.join(','),
  APPEARANCE_SLOTS_ENGINEERING: engineeringPresets.default.join(','),
  APPEARANCE_SLOTS_TRANSPORTER: transporterPresets.default.join(','),
  APPEARANCE_SLOTS_KLINGON_TRANSPORTER: klingonTransporterPresets.default.join(','),
  APPEARANCE_NIGHT_SETUP: DEFAULT_ROLE_CODE,
  APPEARANCE_QUIET_SETUP: DEFAULT_ROLE_CODE,
  APPEARANCE_SETUPS: '',
};

/** A key the look spans. */
export type LookKey = keyof typeof LOOK_DEFAULTS;
