/**
 * Specs for the face's settings page layout.
 *
 * Each layout's own settings sit in a section that shows only while that layout is picked. Worth
 * pinning is that the rows the framework builds elsewhere, which only one layout uses, end up in that
 * layout's section, since nothing else notices a row left behind where it does nothing. Bluetooth
 * holds only Vibrate on Connect, since the face asks buildConfig to leave Vibrate on Disconnect out.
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
   * Klingon Stardate and Romulan Stardate share the Stardate layout's Mirrored switch, so Stardate
   * Settings has to show for them. Their foot draws LINK and QUIET in place of the glyphs, so the two
   * glyph switches stay hidden there.
   */
  test('shows the Stardate Mirrored switch on Klingon and Romulan Stardate without the glyph switches', () => {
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
      mirror: { 'key': 'APPEARANCE_LAYOUT', 'in': [0, 1, 12, 13, 18, 19] },
      bluetooth: { 'key': 'APPEARANCE_LAYOUT', 'in': [0, 1] },
      quiet: { 'key': 'APPEARANCE_LAYOUT', 'in': [0, 1] },
    });
  });

  /**
   * The face declares no key for Vibrate on Disconnect and passes bluetooth.disconnectVibe false, so a
   * row built for it would stop the build. Vibrate on Connect has to stay, since the watch has no buzz
   * for a reconnect. The connection icon switch moves to Stardate Settings, which leaves it alone here.
   */
  test('keeps Vibrate on Connect alone in Bluetooth', () => {
    const bluetooth = listHolding(config, (item) => item.messageKey === 'CONNECTION_VIBE_CONNECT');

    const result = (bluetooth || []).map((item) => item.messageKey || item.type);

    expect(result).toEqual(['heading', 'CONNECTION_VIBE_CONNECT']);
  });

  /**
   * Each layout that shares another's settings has to show that section, or its wearer can never reach
   * the Mirrored switch, the power core, or the gauges it draws with.
   */
  test.each([
    ['APPEARANCE_MIRROR_ENGINEERING', [4, 5, 10, 11, 16, 17]],
    ['APPEARANCE_GAUGE_LEFT', [6, 7, 8, 9, 14, 15]],
  ])('shows the section holding %s on every layout that reads it', (key, picks) => {
    const section = listHolding(config, (item) => item.messageKey === key) || [];
    const heading = section.filter((item) => item.type === 'heading')[0];

    const result = heading ? heading.visibleWhen : undefined;

    expect(result).toEqual({ 'key': 'APPEARANCE_LAYOUT', 'in': picks });
  });
});
