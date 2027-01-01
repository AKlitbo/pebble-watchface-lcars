/**
 * LCARS's part of the settings app's Doc: the five setups, which of them the watch wears by day, at
 * night, and in Quiet Time, and what the watch's own keys hold for the parts the Day setup does not use.
 *
 * The watch wears three looks. Day comes in the ordinary keys, and Night and Quiet Time as setup codes.
 * Every key the watch reads keeps the form the Clay page saved it in, so nothing here changes on the
 * wrist until the wearer changes something.
 */

import type { LibraryPanel, PanelTile } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import type { Family, Look, MirrorFamily } from './look';

/**
 * The key the watch pin is kept under, `1` for pinned, the same key Gridlock keeps its pin under. The phone keeps
 * it with the page's settings and never sends it to the watch.
 */
export const PIN_KEY = 'LAYOUT_PIN';

/** One saved setup: the name the wearer gave it, empty for one called by its look, and the look. */
export interface SavedSetup {
  name: string;
  look: Look;
  /**
   * The panels this setup wore on each family it moved away from while the page is open, which it takes
   * back on moving there again. Nothing writes them, so a setup opened afresh takes a family's panels
   * from the watch's keys when it is the Day setup, and the family's default panels when it is not.
   */
  left?: Partial<Record<Family, number[]>>;
  /** The theme this setup wore before it moved onto a Klingon or Romulan layout, put back when it leaves. */
  themeBefore?: number;
}

/** A job a setup can do on the watch. */
export type Role = 'day' | 'night' | 'quiet';

/** LCARS's part of the Doc. */
export interface LcarsFace {
  /** The setups, each a name and a look, or null for an empty one. Always five. */
  setups: (SavedSetup | null)[];
  /** Which setup the watch wears by day. It always names one that holds a look. */
  day: number;
  /** Which setup the watch wears at night, ROLE_NONE for none. */
  night: number;
  /** Which setup the watch wears in Quiet Time, ROLE_NONE for none. */
  quiet: number;
  /**
   * The panels each family's watch key holds. The Day setup's own family is written from the Day setup, and
   * the rest are what the Day setup last wore on them, which the Day setup takes on moving to one it has not
   * left since the page opened.
   */
  families: Record<Family, number[]>;
  /** The three Mirrored switches as saved, for the families the Day setup is not on. */
  mirrors: Record<MirrorFamily, boolean>;
  /** The gauges and the power core as saved, for a Day setup on a layout that does not draw them. */
  rails: { gaugeLeft: number; gaugeRight: number; core: number };
  /**
   * The Plugin panel library. Each panel placed anywhere holds its watch number, which its cells' ids carry,
   * as plugins.ts keeps it.
   */
  library: LibraryPanel[];
  /**
   * Whether the wearer keeps the watch in view while the page scrolls on a phone. It is how the page looks, not
   * a change to the watch, so it is kept on the phone alone and takes no undo step.
   */
  pin: boolean;
}

/** A frame style, the culture a layout's frame is drawn in. */
export type Style = 'starfleet' | 'klingon' | 'romulan';

/**
 * One change to LCARS's part. Each names the setup it changes, which is the one open in the builder
 * for every edit on the Build and Look pages.
 */
export type LcarsChange =
  /** Puts a setup on a layout, 0 to 14. */
  | { type: 'layout'; setup: number; layout: number }
  /** Moves a setup to the same layout in another frame style. */
  | { type: 'style'; setup: number; style: Style }
  | { type: 'mirror'; setup: number; on: boolean }
  | { type: 'theme'; setup: number; theme: number }
  | { type: 'labels'; setup: number; labels: number }
  | { type: 'gauge'; setup: number; side: 'left' | 'right'; id: number }
  | { type: 'core'; setup: number; id: number }
  /** Drops a panel off the palette onto a cell. */
  | { type: 'place'; setup: number; id: number; cell: number }
  /** Drags the panel starting at one cell onto another. */
  | { type: 'swap'; setup: number; from: number; to: number }
  /** Empties the panel starting at a cell. */
  | { type: 'clear'; setup: number; cell: number }
  | { type: 'preset'; setup: number; preset: string }
  | { type: 'clearAll'; setup: number }
  | { type: 'rename'; setup: number; name: string }
  /** Gives a job to a setup, or ROLE_NONE to take Night or Quiet Time off every setup. */
  | { type: 'role'; role: Role; setup: number }
  /** Replaces a setup with a starter, one of STARTERS. */
  | { type: 'start'; setup: number; starter: string }
  | { type: 'copySetup'; setup: number; from: number }
  | { type: 'clearSetup'; setup: number }
  | { type: 'importSetup'; setup: number; code: string }
  /** Puts a plugin panel or a complication on a cell, making the complication's variation at the size when there is none. */
  | { type: 'placePanel'; setup: number; tile: PanelTile; cell: number }
  /**
   * Takes the panel starting at one cell off and puts a readout, a plugin panel, or a complication on in its
   * place, starting at another cell, as one step, with the toast's line.
   */
  | { type: 'replace'; setup: number; from: number; cell: number; what: number | PanelTile; note?: string }
  /** Puts a plugin panel or a complication on the first open cell that fits it, with the toast's line. */
  | { type: 'addPanel'; setup: number; tile: PanelTile; note?: string }
  /** Takes a library panel off one setup. */
  | { type: 'takeOff'; setup: number; panel: string }
  /** Saves a panel into the library, new or over the one with its id. */
  | { type: 'savePanel'; panel: LibraryPanel }
  /** Saves a new panel and places it on a cell, as one step. */
  | { type: 'savePlace'; panel: LibraryPanel; setup: number; cell: number }
  /** Deletes a library panel, and takes it off every setup and family list. */
  | { type: 'deletePanel'; id: string }
  | { type: 'duplicatePanel'; id: string }
  /** Puts in a whole library, as an import of panels does. */
  | { type: 'library'; library: LibraryPanel[]; note: string };
