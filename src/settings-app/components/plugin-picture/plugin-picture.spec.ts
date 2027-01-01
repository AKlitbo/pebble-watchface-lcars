/**
 * Specs for the parts of a Plugin panel's picture that decide something on their own.
 *
 * The watch draws every Plugin panel in the theme with its bar and a word on it, so the picture has to work out
 * that word as plugin_word.c does, or the page names a panel the wrist never draws. Worth pinning are the word for
 * each kind of panel, the dashes a missing reading leaves, and the header turning round under
 * Bar Labels on the right as the built-in panels beside it do.
 */

import { describe, expect, test } from 'vitest';
import type { PanelView } from '../../../../paf/plugins/settings/app/plugins/plugin-view';
import type { PanelDef } from '../../../../paf/ts/readings/plugin-panels';
import { hubPanel } from '../../testing/fixtures';
import { barWord, dashed, headerPieces } from './plugin-picture.component';

/** A view with one field, named by its instance. */
const VIEW = { header: 'LIVING ROOM', named: 'LIVING ROOM', fields: [{ label: 'TEMPERATURE', value: '20.5 C', unit: 'C', bar: null, note: [] }] } as PanelView;

describe('the bar\'s word', () => {
  /** The watch names a plugin panel's instance whatever header it was saved with, so an imported Field header showed the wrong word. */
  test('names a plugin panel\'s instance whatever header it names', () => {
    const result = barWord({ ...hubPanel('p1'), header: 'field' }, VIEW, null);

    expect(result).toBe('LIVING ROOM');
  });

  /** A complication's instance is often a place, so the watch names its reading. */
  test('names a complication\'s reading', () => {
    const panel = { ...hubPanel('c'), from: undefined, complication: 1 } as PanelDef;

    const result = barWord(panel, { ...VIEW, named: 'PHOENIX' }, null);

    expect(result).toBe('TEMPERATURE');
  });
});

describe('a panel with no reading', () => {
  /** The phone keeps a gone plugin's last values, and the page showed them while the watch draws dashes. */
  test('draws every field as a bare dash', () => {
    const view = { ...VIEW, fields: [{ label: 'BATTERY', value: '88%', unit: undefined, bar: 0.88, note: ['OF 100', 'GOAL'] }, { label: 'TEMPERATURE', value: '20.5 C', unit: 'C', bar: null, note: [] }] } as PanelView;

    const result = dashed(view).fields.map((field) => [field.value, field.unit, field.bar, field.note.length]);

    expect(result).toEqual([
      ['--', undefined, null, 0],
      ['--', undefined, null, 0],
    ]);
  });
});

describe('a panel\'s header', () => {
  /** A Klingon or Romulan header left as it was while the built-in panels beside it turn round would point the two panels opposite ways. */
  test.each(['klingon', 'romulan'] as const)('turns a %s header round with the labels on the right', (culture) => {
    const left = headerPieces(culture, false);

    const result = headerPieces(culture, true);

    expect(result).toEqual(left.slice().reverse());
  });

  /** A Starfleet bar keeps a round end on each side, so only its word moves to the right end. */
  test('moves a Starfleet word to the right end between its round ends', () => {
    const result = headerPieces(null, true);

    expect(result).toEqual(['cap', 'body', 'word', 'cap']);
  });
});
