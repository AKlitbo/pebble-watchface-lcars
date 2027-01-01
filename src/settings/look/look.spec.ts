/**
 * Specs for the Look page's logic.
 *
 * The phone keeps one set of settings for both watches, so worth pinning is which layout the pictures show
 * for an Orbit setup opened on a square watch, and which Frame Style card is lit. Bar Labels reads its
 * words off the page, so a "(Default)" Clay shows must not reach a lit chip, and it shows only on the frame
 * style whose watch reads it.
 */

import { describe, test, expect } from 'vitest';
import config from '../../pkjs/config';
import { readPage } from '../../../paf/plugins/settings/app/rows/page';
import { LAYOUT_KLINGON_STARDATE, LAYOUT_ROMULAN_ORBIT, LAYOUT_ROMULAN_STARDATE, LAYOUT_ROMULAN_TACTICAL, LAYOUT_TACTICAL } from '../model/geometry';
import { barLabels, showsBarLabels, shownLayout, styleCards } from './look.ts';

describe('shownLayout', () => {
  /** A square watch has no Orbit and draws its frame style's Stardate, so the previews must show that rather than nothing. */
  test('shows Romulan Stardate for Romulan Orbit on a square watch', () => {
    const result = shownLayout(LAYOUT_ROMULAN_ORBIT, 'emery');

    expect(result).toBe(LAYOUT_ROMULAN_STARDATE);
  });

  /** The round watch draws Orbit itself, so its previews stay Orbit's. */
  test('keeps Romulan Orbit on a round watch', () => {
    const result = shownLayout(LAYOUT_ROMULAN_ORBIT, 'gabbro');

    expect(result).toBe(LAYOUT_ROMULAN_ORBIT);
  });
});

describe('styleCards', () => {
  /** The lit card says which style the open setup is in, so a Romulan layout must light Romulan alone. */
  test('lights the style of the open layout', () => {
    const result = styleCards(LAYOUT_ROMULAN_TACTICAL, 'emery').map((card) => card.name + ' ' + card.picked);

    expect(result).toEqual(['Starfleet false', 'Klingon false', 'Romulan true']);
  });

  /** Each card shows its style's Stardate whatever the open layout, the picture the settings data cuts for it. */
  test('names each style card by its Stardate', () => {
    const result = styleCards(LAYOUT_KLINGON_STARDATE, 'gabbro').map((card) => card.picture);

    expect(result).toEqual(['cards-gabbro/stardate.png', 'cards-gabbro/klingon-stardate.png', 'cards-gabbro/romulan-stardate.png']);
  });
});

describe('barLabels', () => {
  /** The lit chip already says which is on, so Clay's "(Default)" would only crowd it. */
  test('reads the page row with its default mark taken off', () => {
    const result = barLabels(readPage(config, 'emery')).choices;

    expect(result).toEqual([
      { label: 'Left', value: 0 },
      { label: 'Right', value: 1 },
    ]);
  });
});

describe('showsBarLabels', () => {
  /** The watch only moves a Starfleet bar's name, so a Klingon or Romulan setup would get a row that changes nothing. */
  test.each([
    [LAYOUT_TACTICAL, true],
    [LAYOUT_KLINGON_STARDATE, false],
    [LAYOUT_ROMULAN_TACTICAL, false],
  ])('shows on layout %i: %s', (layout, shown) => {
    const result = showsBarLabels(layout);

    expect(result).toBe(shown);
  });
});
