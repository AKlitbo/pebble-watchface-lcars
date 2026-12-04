/**
 * Specs for the face's settings page layout.
 *
 * Each layout's own settings sit in a section that shows only while that layout is picked. Worth
 * pinning is that the rows the framework builds elsewhere, which only one layout uses, end up in that
 * layout's section, since nothing else notices a row left behind where it does nothing.
 */

import { describe, test, expect } from 'vitest';
import config from './config';
import { listHolding } from '../../paf/ts/clay/rows';

describe('the settings page', () => {
  /** Only the Stardate layout draws the connection and Quiet Time glyphs, so their switches left in Bluetooth and Appearance would sit there doing nothing on the other layouts' pages. */
  test('puts the two glyph switches in Stardate Settings', () => {
    const stardate = listHolding(config, (item) => item.messageKey === 'APPEARANCE_MIRROR_STARDATE');

    const result = (stardate || []).map((item) => item.messageKey || item.type);

    expect(result).toEqual(['heading', 'APPEARANCE_MIRROR_STARDATE', 'CONNECTION_BLUETOOTH_ICON', 'APPEARANCE_QUIET_TIME_ICON']);
  });

  /**
   * Klingon Stardate shares the Stardate layout's Mirrored switch, so Stardate Settings has to show for
   * it. Its foot draws LINK and QUIET in place of the glyphs, so the two glyph switches stay hidden there.
   */
  test('shows the Stardate Mirrored switch on Klingon Stardate without the glyph switches', () => {
    const stardate = listHolding(config, (item) => item.messageKey === 'APPEARANCE_MIRROR_STARDATE') || [];
    const shownOn = (key: string): unknown => {
      const row = stardate.filter((item) => item.messageKey === key)[0];

      return row ? row.visibleWhen : undefined;
    };

    const result = {
      mirror: shownOn('APPEARANCE_MIRROR_STARDATE'),
      bluetooth: shownOn('CONNECTION_BLUETOOTH_ICON'),
      quiet: shownOn('APPEARANCE_QUIET_TIME_ICON'),
    };

    expect(result).toEqual({
      mirror: { 'key': 'APPEARANCE_LAYOUT', 'in': [0, 1, 12, 13] },
      bluetooth: { 'key': 'APPEARANCE_LAYOUT', 'in': [0, 1] },
      quiet: { 'key': 'APPEARANCE_LAYOUT', 'in': [0, 1] },
    });
  });
});
