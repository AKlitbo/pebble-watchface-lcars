/**
 * Specs for the Build watch's slot buttons.
 *
 * A round or pinned watch on a narrow phone draws a 1x1 slot about 34 px tall, under the 44 px a finger needs.
 * Each button grows to 44 px past the slot's drawn edge, so worth pinning is where it grows when a neighbour
 * or the screen's edge stops it, how far a square screen lets it run past that edge, and that two buttons
 * never cross, since a tap in a shared strip would open the wrong slot.
 */

import { describe, expect, test } from 'vitest';
import type { TargetBox } from '../../../../paf/plugins/settings/app/target';
import { tapTargets } from './targets';

/** A slot's drawn box on the page. */
function slot(left: number, top: number, width: number, height: number): TargetBox {
  return { left, top, width, height };
}

/** Whether two buttons share any of the page. */
function cross(one: TargetBox, two: TargetBox): boolean {
  return one.left < two.left + two.width && two.left < one.left + one.width && one.top < two.top + two.height && two.top < one.top + one.height;
}

describe('tapTargets', () => {
  /** The top slot of two growing about its middle would run 5 px into the one under it and take its taps. */
  test('grows two stacked slots away from each other to meet at their shared edge', () => {
    const boxes = [slot(50, 100, 76, 34), slot(50, 134, 76, 34)];

    const result = tapTargets(boxes, 300, 300);

    expect(result).toEqual([slot(50, 90, 76, 44), slot(50, 134, 76, 44)]);
  });

  /** A middle row has a neighbour on both sides, so it keeps its own height rather than taking theirs. */
  test('keeps a slot boxed in above and below at its drawn height', () => {
    const boxes = [slot(50, 100, 76, 34), slot(50, 134, 76, 34), slot(50, 168, 76, 34)];

    const result = tapTargets(boxes, 300, 300);

    expect(result[1]).toEqual(slot(50, 134, 76, 34));
  });

  /** Two narrow slots split the gap between them down the middle, and each grows out on its free side. */
  test('splits the gap between two narrow slots side by side', () => {
    const boxes = [slot(100, 100, 30, 50), slot(136, 100, 30, 50)];

    const result = tapTargets(boxes, 300, 300);

    expect(result).toEqual([slot(89, 100, 44, 50), slot(133, 100, 44, 50)]);
  });

  /** The screen clips anything past its edge, so a slot near the top grows down and stops at its neighbour. */
  test('stops a slot at the screen edge and the next slot when neither leaves room', () => {
    const boxes = [slot(50, 4, 76, 34), slot(50, 38, 76, 34)];

    const result = tapTargets(boxes, 300, 300);

    expect(result[0]).toEqual(slot(50, 0, 76, 38));
  });

  /**
   * The pinned square Stardate's bottom slot sits on the screen's edge under a neighbour. Kept on the screen it
   * stops at 34 px, so it runs past the edge into the card for the rest.
   */
  test('grows a slot on the screen edge past it into the margin', () => {
    const boxes = [slot(50, 232, 76, 34), slot(50, 266, 76, 34)];

    const result = tapTargets(boxes, 300, 300, 10);

    expect(result).toEqual([slot(50, 222, 76, 44), slot(50, 266, 76, 44)]);
  });

  /** The margin is all the card has round the screen, so a button past it would sit over the next control. */
  test('stops a slot growing past the screen edge at the margin', () => {
    const boxes = [slot(50, 210, 76, 30), slot(50, 240, 76, 30)];

    const result = tapTargets(boxes, 300, 270, 10);

    expect(result[1]).toEqual(slot(50, 240, 76, 40));
  });

  /** A slot a finger already fits keeps its own box, so a big panel's taps stay where it is drawn. */
  test('leaves a slot 44 px or more as it is', () => {
    const boxes = [slot(50, 100, 76, 60), slot(50, 160, 76, 34)];

    const result = tapTargets(boxes, 300, 300);

    expect(result[0]).toEqual(slot(50, 100, 76, 60));
  });

  /** The pinned square watch's two by two grid on a 360 px phone, where a crossing pair sent taps to the wrong slot. */
  test('keeps every button of a tight two by two grid apart', () => {
    const boxes = [slot(57.2, 182.6, 75.9, 34.1), slot(57.2, 216.7, 75.9, 34.1), slot(138.6, 182.6, 75.9, 34.1), slot(138.6, 216.7, 75.9, 34.1)];

    const result = tapTargets(boxes, 220, 250.8);
    const crossing = result.filter((one, at) => result.some((two, other) => other !== at && cross(one, two)));

    expect(crossing).toEqual([]);
  });
});
