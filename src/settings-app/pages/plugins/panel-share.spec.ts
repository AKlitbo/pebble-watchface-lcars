/**
 * Specs for the Plugins tab's panel import.
 *
 * An import that took a panel LCARS cannot draw would leave it in the library with nowhere to go. The import is
 * the settings plugin's, so worth pinning are LCARS's sizes and the look controls it leaves out, as its ports
 * hand them over.
 */

import { describe, expect, test } from 'vitest';
import { readPanelImport } from '../../../../paf/plugins/settings/app/plugins/panel-import';
import { NAME } from '../../face';
import { hubPanel } from '../../testing/fixtures';
import { lcarsPorts } from './plugin-ports';

/** LCARS's answers on a watch, whose sizes and look controls the import reads. */
const PORTS = lcarsPorts('emery');

/** Panels as an export writes them. */
function exported(panels: object[]): string {
  return JSON.stringify({ format: 'pebble-plugin-panels', version: 1, panels });
}

describe('importing panels', () => {
  /** A size LCARS has no shape for would sit in the library unplaceable, so it is refused by name with why. */
  test('refuses a panel at a size LCARS does not draw', () => {
    const text = exported([{ ...hubPanel('x'), name: 'Big Clock', size: '3x3' }, { ...hubPanel('y'), name: 'Den' }]);

    const result = readPanelImport(PORTS, NAME, [], text);

    expect({ names: (result.library || []).map((panel) => panel.name), words: result.words }).toEqual({ names: ['Den'], words: 'Took 1 panel. Big Clock: LCARS Stardate takes Single, Tall, Wide, and Full only.' });
  });

  /** A Gridlock panel keeps its own header and colours, which LCARS never draws and its editor cannot reach. */
  test('takes a panel in at the header, border, and colours a new one starts with', () => {
    const text = exported([{ ...hubPanel('x'), name: 'Den', header: 'own', ownText: 'DEN', border: false, colours: { accent: '#00AA55', value: 'theme', icon: 'theme', sub: '#FFFFFF', background: 'theme' } }]);

    const result = (readPanelImport(PORTS, NAME, [], text).library || []).map((panel) => ({ header: panel.header, ownText: panel.ownText, border: panel.border, colours: panel.colours }));

    expect(result).toEqual([{ header: 'name', ownText: '', border: true, colours: { accent: 'theme', value: 'theme', icon: 'theme', sub: 'theme', background: 'theme' } }]);
  });

  /** A complication's instance is often a place, so it comes in naming the reading, as a new complication panel does. */
  test('takes a complication in with the reading as its header', () => {
    const text = exported([{ ...hubPanel('x'), from: undefined, name: 'Weather', complication: 2, header: 'name' }]);

    const result = (readPanelImport(PORTS, NAME, [], text).library || []).map((panel) => panel.header);

    expect(result).toEqual(['field']);
  });
});
