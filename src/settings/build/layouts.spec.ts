/**
 * Specs for the Build page's Layout section.
 *
 * The cards offer only the open setup's frame style, and Orbit only on a round watch. A setup on Orbit
 * opened from a square watch must keep its pick and say what this watch draws, or the wearer would think
 * their round watch's layout was lost. The layout's own rows show only where the watch draws them.
 */

import { describe, expect, test } from 'vitest';
import { applyChange } from '../model/apply';
import { convert } from '../model/convert';
import type { LcarsFace } from '../model/doc';
import {
  ID_TALL_DAY_PROGRESS,
  LAYOUT_KLINGON_ENGINEERING,
  LAYOUT_KLINGON_STARDATE,
  LAYOUT_KLINGON_TACTICAL,
  LAYOUT_KLINGON_TRANSPORTER,
  LAYOUT_ORBIT,
  LAYOUT_TRANSPORTER,
} from '../model/geometry';
import type { Look } from '../model/look';
import { loadExport } from '../testing/fixtures';
import { ORBIT_AWAY, ORBIT_LATER, cardsFor, orbitLine, ownRows, rowChange } from './layouts';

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

  /** A setup on Orbit opened from a square watch keeps its pick, so no card claims it. */
  test('lights no card for a setup on Orbit on a square watch', () => {
    const result = cardsFor(look(on(LAYOUT_ORBIT)), 'emery').some((card) => card.picked);

    expect(result).toBe(false);
  });
});

describe('orbitLine', () => {
  /** A square watch says what it draws for an Orbit setup, since the setup's own card is not there. */
  test('says a square watch shows Stardate for an Orbit setup', () => {
    const result = orbitLine(look(on(LAYOUT_ORBIT)), 'emery');

    expect(result).toBe(ORBIT_AWAY);
  });

  /** Any other setup on a square watch hears that Orbit exists on the round one. */
  test('says where Orbit is for any other setup on a square watch', () => {
    const result = orbitLine(look(on(LAYOUT_TRANSPORTER)), 'emery');

    expect(result).toBe(ORBIT_LATER);
  });
});

describe('ownRows', () => {
  /** The Transporters have gauges and no mirrored frame, so only the two gauges show. */
  test('shows only the gauges on a Transporter', () => {
    const result = ownRows(look(on(LAYOUT_KLINGON_TRANSPORTER)));

    expect(result).toEqual({ mirror: false, core: false, gauges: true });
  });

  /** Klingon Engineering shares Engineering's Mirrored switch and draws the power core. */
  test('shows Mirrored and the power core on Klingon Engineering', () => {
    const result = ownRows(look(on(LAYOUT_KLINGON_ENGINEERING)));

    expect(result).toEqual({ mirror: true, core: true, gauges: false });
  });
});

describe('rowChange', () => {
  /** A gauge picked on the open setup has to land in that setup's look, the one the watch draws its rail from. */
  test('puts a left gauge pick on the open setup', () => {
    const face = on(LAYOUT_TRANSPORTER);

    const result = look(applyChange(face, rowChange(0, 'gaugeLeft', ID_TALL_DAY_PROGRESS)).face);

    expect([result.gaugeLeft, result.gaugeRight === ID_TALL_DAY_PROGRESS]).toEqual([ID_TALL_DAY_PROGRESS, false]);
  });

  /** The power core pick lands on the setup's core, not on a gauge. */
  test('puts a power core pick on the open setup', () => {
    const face = on(LAYOUT_KLINGON_ENGINEERING);

    const result = look(applyChange(face, rowChange(0, 'core', ID_TALL_DAY_PROGRESS)).face).core;

    expect(result).toBe(ID_TALL_DAY_PROGRESS);
  });
});
