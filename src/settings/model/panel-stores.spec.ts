/**
 * Specs for the Plugin panel stores.
 *
 * The watch draws every Plugin panel in LCARS's own look, so the editor offers no header, border, or colours.
 * A library rebuilt from what the watch kept after a reinstall carries the look a panel was saved with, and
 * the page has no control left to change it, so it has to come back at the editor's defaults.
 */

import { describe, expect, test } from 'vitest';
import { applyChange } from './apply';
import { convert } from './convert';
import type { LcarsFace } from './doc';
import { KEPT_KEY, LIBRARY_KEY, PANELS_KEY, readPanels, writePanels } from './panel-stores';
import { SLOT_RT } from './geometry';
import { hubPanel, loadExport } from '../testing/fixtures';

/** A fresh install with one plugin panel saved in a look of its own, placed on the Day setup. */
function placedWithOwnLook(): LcarsFace {
  const panel = { ...hubPanel('p1'), header: 'own' as const, ownText: 'DEN', border: false, colours: { accent: '#00AA55', value: '#FF0000', icon: 'theme', sub: 'theme', background: '#000055' } };
  const start = { ...convert(loadExport('synthetic-fresh-install')).face, library: [panel] };

  return applyChange(start, { type: 'placePanel', setup: 0, tile: { kind: 'plugin', panel: 'p1' }, cell: SLOT_RT }).face;
}

describe('a library rebuilt from what the watch kept', () => {
  /** A panel from before the controls went would keep a custom header and colours the watch never draws and the editor cannot reach. */
  test('brings each panel back at the header, border, and colours a new one starts with', () => {
    const face = placedWithOwnLook();
    const written = writePanels(face, null).values;
    const values = { [PANELS_KEY]: written[PANELS_KEY], [KEPT_KEY]: written[KEPT_KEY], [LIBRARY_KEY]: '' };

    const result = readPanels({ ...face, library: [] }, values, null).library.map((panel) => ({ header: panel.header, ownText: panel.ownText, border: panel.border, colours: panel.colours }));

    expect(result).toEqual([{ header: 'name', ownText: '', border: true, colours: { accent: 'theme', value: 'theme', icon: 'theme', sub: 'theme', background: 'theme' } }]);
  });
});
