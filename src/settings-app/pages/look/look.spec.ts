/**
 * Specs for the Look page's logic.
 *
 * Worth pinning is which Frame Style card is lit and what each shows. Bar Labels reads its
 * words off the page, so a "(Default)" Clay shows must not reach a lit chip.
 */

import { describe, test, expect } from 'vitest';
import config from '../../../pkjs/config';
import { readPage } from '../../../../paf/plugins/settings/app/rows/page';
import { LAYOUT_KLINGON_STARDATE, LAYOUT_ROMULAN_TACTICAL } from '../../models/geometry';
import { barLabels, styleCards } from './look.ts';

describe('styleCards', () => {
  /** The lit card says which style the open setup is in, so a Romulan layout must light Romulan alone. */
  test('lights the style of the open layout', () => {
    const result = styleCards(LAYOUT_ROMULAN_TACTICAL, 'emery').map((card) => card.name + ' ' + card.picked);

    expect(result).toEqual(['Starfleet false', 'Klingon false', 'Romulan true']);
  });

  /** Each card shows its style's Stardate in the style's own theme whatever the open layout, as picking it would wear. */
  test('names each style card by its Stardate', () => {
    const result = styleCards(LAYOUT_KLINGON_STARDATE, 'gabbro').map((card) => card.picture);

    expect(result).toEqual(['previews-gabbro-stardate/classic.png', 'previews-gabbro-klingon-stardate/klingon-replica.png', 'previews-gabbro-romulan-stardate/romulan-replica.png']);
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
