/**
 * Specs for the Look page's Rail rows that are ordinary settings.
 *
 * They are read from the face's real settings page, so a rule config.ts gives them is what is pinned.
 * Worth pinning is that they follow the open setup rather than the Day setup the layout key is written
 * from, that the glyph toggles stay off a round watch, and that the Settings page does not draw them too.
 */

import { describe, test, expect } from 'vitest';
import config from '../../../pkjs/config';
import { readPage } from '../../../../paf/plugins/settings/app/rows/page';
import type { Look } from '../../services/setup-look';
import { LAYOUT_KLINGON_STARDATE, LAYOUT_KLINGON_TACTICAL, LAYOUT_STARDATE } from '../../models/geometry';
import { RAIL_KEYS, railRows, railShown, withoutRail } from './rail';

/** A look on a layout, with nothing else about it mattering here. */
function lookOn(layout: number, mirrored = false): Look {
  return { layout, mirrored, theme: 0, labels: 0, gaugeLeft: 72, gaugeRight: 64, core: 72, panels: [23, 20, 0, 1] };
}

/** The keys of the Rail rows that show for an open look, with the Day setup on plain Stardate. */
function shownFor(look: Look | null, platform = 'emery'): string[] {
  const page = readPage(config, platform);

  return railShown(railRows(page), { APPEARANCE_LAYOUT: 0 }, look, platform).map((row) => row.key || '');
}

describe('railShown', () => {
  /** A Klingon Stardate setup draws the mesh, so editing it with the Day setup on Starfleet must still offer the switch. */
  test('shows Clock Mesh for an open Klingon Stardate setup while the Day setup is on Starfleet', () => {
    const result = shownFor(lookOn(LAYOUT_KLINGON_STARDATE));

    expect(result).toEqual(['APPEARANCE_CLOCK_MESH']);
  });

  /** Only Starfleet's Stardate draws the glyphs, and its mirrored pick does too. */
  test('shows the glyph toggles for an open mirrored Stardate setup and not Clock Mesh', () => {
    const result = shownFor(lookOn(LAYOUT_STARDATE, true));

    expect(result).toEqual(['CONNECTION_BLUETOOTH_ICON', 'APPEARANCE_QUIET_TIME_ICON']);
  });

  /** Klingon Tactical has no mesh behind its clock and no glyphs, so none of the three does anything there. */
  test('shows none of them on Klingon Tactical', () => {
    const result = shownFor(lookOn(LAYOUT_KLINGON_TACTICAL));

    expect(result).toEqual([]);
  });

  /** Every round layout carries LINK and QUIET on its frame, so the glyph toggles would switch nothing on gabbro. */
  test('leaves the glyph toggles off a round watch', () => {
    const result = shownFor(lookOn(LAYOUT_STARDATE), 'gabbro');

    expect(result).toEqual([]);
  });

  /** The rows are handed to the plugin with their rules off, or its check against the Day setup's layout hides them again. */
  test('hands the rows on without their visibleWhen', () => {
    const page = readPage(config, 'emery');

    const result = railShown(railRows(page), { APPEARANCE_LAYOUT: 0 }, lookOn(LAYOUT_KLINGON_STARDATE), 'emery').map((row) => row.visibleWhen);

    expect(result).toEqual([undefined]);
  });
});

describe('withoutRail', () => {
  /** A Rail row left on the Settings page would show twice, once beside the look it changes and once among the rest. */
  test('takes every Rail row off the Settings page', () => {
    const page = readPage(config, 'emery');

    const result = withoutRail(page.sections).flatMap((section) => section.rows.filter((row) => row.key && RAIL_KEYS.includes(row.key)));

    expect(result).toEqual([]);
  });
});
