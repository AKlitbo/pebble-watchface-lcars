/**
 * The buttons over the Build watch's slots, grown to the size a finger needs. A watch drawn small, such as a
 * round one or a pinned one on a narrow phone, draws a 1x1 slot 32 to 39 px tall. Each slot's button grows to
 * 44 px about the slot while the drawing stays as it is. Where two slots sit close, the room between them is
 * split down the middle, so a tap always lands on the slot nearest it.
 */

import { TARGET } from '../../../../paf/plugins/settings/app/target';
import type { TargetBox } from '../../../../paf/plugins/settings/app/target';

/** A run along one side of the page, from where it starts to where it ends. */
interface Span {
  start: number;
  end: number;
}

type Axis = 'x' | 'y';

function spanOf(box: TargetBox, axis: Axis): Span {
  return axis === 'x' ? { start: box.left, end: box.left + box.width } : { start: box.top, end: box.top + box.height };
}

/** The furthest a slot's button could run along one side, its drawn span grown by all the room it needs. */
function reachOf(span: Span): Span {
  const grow = Math.max(0, TARGET - (span.end - span.start));

  return { start: span.start - grow, end: span.end + grow };
}

/** How far apart two spans sit, or how much they share as a negative. */
function gapOf(one: Span, two: Span): number {
  return Math.max(two.start - one.end, one.start - two.end);
}

function overlaps(one: Span, two: Span): boolean {
  return one.start < two.end && two.start < one.end;
}

/**
 * The room one slot's button has along one side: from the screen's edge, or the middle of the gap to a slot
 * it could run into, to the same on the far side. A pair splits along the side they sit further apart on, and
 * both slots of a pair work that out the same, so their buttons meet on one line and never cross.
 */
function roomOf(boxes: TargetBox[], index: number, axis: Axis, size: number): Span {
  const other: Axis = axis === 'x' ? 'y' : 'x';
  const own = spanOf(boxes[index], axis);
  const ownAcross = spanOf(boxes[index], other);
  const room = { start: 0, end: size };

  boxes.forEach((box, at) => {
    if (at === index) {
      return;
    }

    const span = spanOf(box, axis);
    const across = spanOf(box, other);
    const gap = gapOf(own, span);
    const gapAcross = gapOf(ownAcross, across);
    // a pair as far apart one way as the other splits across the page, which both slots pick the same
    const splits = gap > gapAcross || (gap === gapAcross && axis === 'x');

    if (gap < 0 || !splits || !overlaps(reachOf(own), reachOf(span)) || !overlaps(reachOf(ownAcross), reachOf(across))) {
      return;
    }

    if (span.start >= own.end) {
      room.end = Math.min(room.end, (own.end + span.start) / 2);
    } else {
      room.start = Math.max(room.start, (span.end + own.start) / 2);
    }
  });

  return room;
}

/** One side of a slot's button: 44 px about its middle, moved into its room, and cut short where the room is. */
function fitSpan(span: Span, room: Span): Span {
  const need = Math.max(TARGET, span.end - span.start);
  const middle = (span.start + span.end) / 2;
  const start = Math.max(room.start, Math.min(middle - need / 2, room.end - need));

  return { start, end: Math.min(room.end, start + need) };
}

/**
 * Where each slot's button sits on the page. A slot shorter or narrower than a finger grows to 44 px about
 * its middle. Where a neighbour or the screen's edge stops it on one side it grows further on the other, and
 * a slot with a neighbour close on both sides keeps the room up to the middle of each gap. A slot 44 px or
 * more keeps its own box.
 *
 * @param boxes Each slot's drawn box, in the page's pixels from the screen's top left corner.
 * @param width The screen's width on the page.
 * @param height The screen's height on the page.
 * @return Each slot's button, in the same order and pixels.
 */
export function tapTargets(boxes: TargetBox[], width: number, height: number): TargetBox[] {
  return boxes.map((box, index) => {
    const x = fitSpan(spanOf(box, 'x'), roomOf(boxes, index, 'x', width));
    const y = fitSpan(spanOf(box, 'y'), roomOf(boxes, index, 'y', height));

    return { left: x.start, top: y.start, width: x.end - x.start, height: y.end - y.start };
  });
}
