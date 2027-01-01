/**
 * Specs for the face's settings page layout.
 *
 * Each layout's own settings sit in a section that shows only while that layout is picked. Worth
 * pinning is that the rows the framework builds elsewhere end up in the section of the page that draws
 * them, since nothing else notices a row left behind where it does nothing. The two glyph switches belong
 * to the Rail the Look page draws, and only the Stardate layout reads them. Bluetooth holds only Vibrate on
 * Connect, since the face asks buildConfig to leave Vibrate on Disconnect out. The framework's HRV rows go in
 * Health, ahead of the goal buzz.
 */

import { describe, test, expect } from 'vitest';
import config from './config';
import { listHolding } from '../../paf/ts/clay/rows';

describe('the settings page', () => {
  /** The Look page draws the Rail section's rows, so the glyph switches left in Bluetooth or Appearance would never be drawn. */
  test('puts the two glyph switches in the Rail section under Clock Mesh', () => {
    const rail = listHolding(config, (item) => item.messageKey === 'APPEARANCE_CLOCK_MESH');

    const result = (rail || []).map((item) => item.messageKey || item.type);

    expect(result).toEqual(['heading', 'APPEARANCE_CLOCK_MESH', 'CONNECTION_BLUETOOTH_ICON', 'APPEARANCE_QUIET_TIME_ICON']);
  });

  /**
   * Klingon Stardate and Romulan Stardate share the Stardate layout's Mirrored switch, so it shows for
   * them. Their foot draws LINK and QUIET in place of the glyphs, so the two glyph switches stay hidden there.
   */
  test('shows the Stardate Mirrored switch on Klingon and Romulan Stardate and the glyph switches on Stardate alone', () => {
    const rows = [...(listHolding(config, (item) => item.messageKey === 'APPEARANCE_MIRROR_STARDATE') || []), ...(listHolding(config, (item) => item.messageKey === 'APPEARANCE_CLOCK_MESH') || [])];
    const shownOn = (key: string): unknown => {
      const row = rows.filter((item) => item.messageKey === key)[0];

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
   * for a reconnect. The connection icon switch moves to the Rail, which leaves it alone here.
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

  /**
   * The Stocks section reads as Gridlock's one line, but the crypto panels read a kind of their own. With
   * no mark of its own, the phone would put a crypto warning in a card at the foot of the page.
   */
  test('marks a place for the crypto notes under the stocks line', () => {
    const stocks = listHolding(config, (item) => item.pluginSourceRows === 'stocks') || [];

    const result = stocks.map((item) => item.pluginSourceRows || item.type);

    expect(result).toEqual(['heading', 'stocks', 'crypto']);
  });

  /** Placed one row off, the Goal Alerts subheading would end up over the HRV settings. */
  test('puts the HRV rows in Health right ahead of the Goal Alerts subheading', () => {
    const health = listHolding(config, (item) => item.messageKey === 'HEALTH_GOAL_VIBE') || [];
    const from = health.findIndex((item) => item.id === 'hrv-heading');

    const result = health.slice(from, from + 7).map((item) => item.messageKey || item.defaultValue);

    expect(result).toEqual(['Heart Rate Variability', 'HEALTH_HRV_COUNT', 'HEALTH_HRV_STILL', 'HEALTH_HRV_WALK', 'HEALTH_HRV_SETTLE', 'Goal Alerts', 'HEALTH_GOAL_VIBE']);
  });
});
