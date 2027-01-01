/**
 * Specs for the Plugins tab's panel import.
 *
 * An import that took a panel LCARS cannot draw would leave it in the library with nowhere to go, and one that
 * read a settings backup as panels would take nothing and say nothing useful. Worth pinning are the size check
 * and the backup's pointer, since importPanels itself is the framework's.
 */

import { describe, expect, test } from 'vitest';
import { hubPanel } from '../testing/fixtures';
import { BACKUP_NOT_PANELS, SIZES_LCARS_DRAWS, readPanelImport } from './panel-share';

/** Panels as an export writes them. */
function exported(panels: object[]): string {
  return JSON.stringify({ format: 'pebble-plugin-panels', version: 1, panels });
}

describe('importing panels', () => {
  /** A size LCARS has no shape for would sit in the library unplaceable, so it is refused by name with why. */
  test('refuses a panel at a size LCARS does not draw', () => {
    const text = exported([{ ...hubPanel('x'), name: 'Big Clock', size: '3x3' }, { ...hubPanel('y'), name: 'Den' }]);

    const result = readPanelImport([], text);

    expect({ names: (result.library || []).map((panel) => panel.name), words: result.words }).toEqual({ names: ['Den'], words: 'Took 1 panel. Big Clock: ' + SIZES_LCARS_DRAWS });
  });

  /** A backup pasted here belongs on the Settings tab, and saying so beats a refusal that names no reason. */
  test('points a settings backup at Import Settings', () => {
    const result = readPanelImport([], JSON.stringify({ format: 'pebble-settings-backup', version: 1 }));

    expect(result).toEqual({ library: null, words: BACKUP_NOT_PANELS });
  });
});
