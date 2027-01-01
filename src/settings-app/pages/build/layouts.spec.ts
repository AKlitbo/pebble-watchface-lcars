/**
 * Specs for the Build page's Layout section.
 *
 * The cards offer only the open setup's frame style, and Orbit only on a round watch.
 */

import { describe, expect, test } from 'vitest';
import { applyChange } from '../../services/apply';
import { convert } from '../../services/convert';
import type { LcarsFace } from '../../models/doc';
import {
  LAYOUT_KLINGON_ENGINEERING,
  LAYOUT_KLINGON_STARDATE,
  LAYOUT_KLINGON_TACTICAL,
  LAYOUT_KLINGON_TRANSPORTER,
  LAYOUT_ORBIT,
} from '../../models/geometry';
import type { Look } from '../../services/setup-look';
import { loadExport } from '../../testing/fixtures';
import { cardsFor } from './layouts';

/** A fresh install's part with Setup 1 moved onto a layout. */
function on(layout: number): LcarsFace {
  return applyChange(convert(loadExport('synthetic-fresh-install')).face, { type: 'layout', setup: 0, layout }).face;
}

/** Setup 1's look. */
function look(face: LcarsFace): Look {
  const setup = face.setups[0];

  if (!setup) {
    throw new Error('setup 1 is empty');
  }

  return setup.look;
}

describe('cardsFor', () => {
  /** The frame style is picked on Look, so a Klingon setup's cards are Klingon's own four layouts. */
  test('offers a Klingon setup the four Klingon layouts on a square watch', () => {
    const result = cardsFor(look(on(LAYOUT_KLINGON_STARDATE)), 'emery').map((card) => [card.name, card.layout]);

    expect(result).toEqual([
      ['Stardate', LAYOUT_KLINGON_STARDATE],
      ['Tactical', LAYOUT_KLINGON_TACTICAL],
      ['Engineering', LAYOUT_KLINGON_ENGINEERING],
      ['Transporter', LAYOUT_KLINGON_TRANSPORTER],
    ]);
  });

  /** Orbit is a round watch's layout, so it joins the cards there. */
  test('adds Orbit on a round watch', () => {
    const result = cardsFor(look(on(LAYOUT_ORBIT)), 'gabbro').filter((card) => card.picked).map((card) => card.name);

    expect(result).toEqual(['Orbit']);
  });
});
