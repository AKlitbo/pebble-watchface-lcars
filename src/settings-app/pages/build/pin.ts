/**
 * The watch pin: whether the Build watch rides under the top bar while the page scrolls, and the size the
 * watch draws at either way. It works as Gridlock's does. The wearer pins the watch with the button on the
 * Watch section, it starts unpinned, and only an upright phone pins. A wide screen keeps the watch beside the
 * page, and a phone on its side scrolls the watch with the page.
 */

import type { LcarsFace } from '../../models/doc';
import type { Screen } from './cells';

// the square watch at one and a half times keeps a watch pixel a whole number of phone pixels on most
// phones. the round watch is wider, so it starts smaller. pinned, both come down so the palette under the
// watch keeps room to scroll, and the card's width can bring either down further on a narrow phone
const SQUARE_SCALE = 1.5;
const SQUARE_PINNED = 1.1;
const ROUND_SCALE = 1.25;
const ROUND_PINNED = 1.05;

/**
 * Whether the watch rides pinned.
 *
 * @param pin Whether the wearer pinned it.
 * @param pinnable Whether the window lets the watch pin, from `usePinnable`.
 * @return True on an upright phone with the pin on.
 */
export function pinnedNow(pin: boolean, pinnable: boolean): boolean {
  return pin && pinnable;
}

/**
 * The most the watch is drawn across, in page pixels. The card's own width brings it down further on a
 * narrow phone.
 *
 * @param screen The watch's screen.
 * @param pinned Whether it rides pinned.
 * @return The width.
 */
export function watchWidth(screen: Screen, pinned: boolean): number {
  const round = screen.width === screen.height;
  const scale = round ? (pinned ? ROUND_PINNED : ROUND_SCALE) : pinned ? SQUARE_PINNED : SQUARE_SCALE;

  return Math.round(screen.width * scale);
}

/**
 * The pin as a change to LCARS's part. It is how the page looks, not a change to the watch, so it goes in
 * through the shell's set, which takes no undo step and puts it on every Doc in the history, so an undo
 * never flips it back.
 *
 * @param on Whether the watch stays in view.
 * @return The change.
 */
export function withPin(on: boolean): (face: LcarsFace) => LcarsFace {
  return (face) => ({ ...face, pin: on });
}
