/**
 * Specs for the parts of a Plugin panel's picture that decide something on their own.
 *
 * The watch draws every Plugin panel in the theme with its bar and a word on it, so the picture has to work out
 * that word as plugin_word.c does, the room the cell gives a single's reading, and the bar's width, or the page
 * shows a panel the wrist never draws. Worth pinning are the word for each kind of panel and missing reading, a
 * column whose reach runs past its bar, how a word wraps on a bar, how many of a culture's triangles light, and
 * a bar's round end drawn as one solid shape.
 */

import { describe, expect, test } from 'vitest';
import type { PanelView } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import type { PanelCatalogue, PanelDef } from '../../../paf/ts/readings/plugin-panels';
import { panelFit } from '../build/cells';
import { LAYOUT_KLINGON_STARDATE, LAYOUT_TACTICAL } from '../model/geometry';
import { hubPanel } from '../testing/fixtures';
import { pixelPaths, wholeLit } from './panel-preview';
import { barLine, textWidth, wrapLines } from './panel-text';
import { NOT_AVAILABLE, NO_SOURCE, barWord, dashReason, dashed } from './plugin-picture';

const HOME = '8a3f4c2e-1d5b-4e7a-9c0f-2b6d8e4a1c3f';

/** A catalogue holding the Home Hub plugin and complication 1, with complication 5 left empty. */
const CATALOGUE = {
  plugins: [{ uuid: HOME, name: 'Home Hub', sources: [] }],
  copy: {},
  complications: [
    { number: 1, label: 'Complication 1', value: 'Weather: Temperature', pick: { category: 'weather', item: 'current', index: 0, property: 'temperature' } },
    { number: 5, label: 'Complication 5', value: '' },
  ],
} as unknown as PanelCatalogue;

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

  /** A plugin the phone does not have shows NO SOURCE on the watch's bar, so the page has to say the same. */
  test('says NO SOURCE for a plugin the phone does not have', () => {
    const panel = { ...hubPanel('p1'), from: { ...(hubPanel('p1').from as NonNullable<PanelDef['from']>), plugin: { uuid: '0f0f0f0f-1111-4222-8333-444455556666', name: 'Gone' } } };

    const result = dashReason(panel, CATALOGUE);

    expect(result).toBe(NO_SOURCE);
  });

  /** The catalogue is empty until the phone answers, and every panel read NO SOURCE meanwhile though the watch named each. */
  test('gives no reason while the catalogue is empty', () => {
    const result = [dashReason(hubPanel('p1'), { plugins: [], copy: {}, complications: [] }), dashReason({ ...hubPanel('c'), from: undefined, complication: 5 } as PanelDef, { plugins: [], copy: {}, complications: [] })];

    expect(result).toEqual([null, null]);
  });

  /** A complication the Pebble app has nothing picked for reads NOT AVAILABLE on the watch. */
  test('says NOT AVAILABLE for an empty complication', () => {
    const panel = { ...hubPanel('c'), from: undefined, complication: 5 } as PanelDef;

    const result = dashReason(panel, CATALOGUE);

    expect(result).toBe(NOT_AVAILABLE);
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

describe('where a panel sits', () => {
  /** Klingon Stardate's right column reads out to 83 from its bar, and a preview cut at 66 cut a value the watch shows whole. */
  test('gives a single in Klingon Stardate\'s right column its whole reach', () => {
    const result = panelFit(LAYOUT_KLINGON_STARDATE, 'emery', 2, false);

    expect(result).toEqual({ bar: 69, reach: 83 });
  });

  /** A wide panel's bar runs from its first column to the end of its last, which is a pixel longer on the culture grids. */
  test('stretches a wide panel\'s bar across both columns', () => {
    const result = [panelFit(LAYOUT_TACTICAL, 'emery', 0, true).bar, panelFit(LAYOUT_KLINGON_STARDATE, 'emery', 0, true).bar];

    expect(result).toEqual([143, 144]);
  });
});

describe('a word on a bar', () => {
  /** The watch wraps a bar's word at its spaces and shows the first line, so a two word name too long for the bar shows its first word. */
  test('wraps at a space before breaking a word', () => {
    const result = wrapLines('LIVING ROOM', 10, textWidth('LIVING', 10) + 2);

    expect(result).toEqual(['LIVING', 'ROOM']);
  });

  /** A single word longer than the bar is broken where it runs out of room rather than spilling past the bar. */
  test('breaks a word too long for a line of its own', () => {
    const result = wrapLines('TEMPERATURE', 10, textWidth('TEMP', 10));

    expect(result[0]).toBe('TEMP');
  });
});

describe('a word too long for its bar', () => {
  /**
   * The rooms are a single's Starfleet, Klingon, and Romulan word boxes, and the words are what emery's emulator drew
   * for LIVING ROOM LAMP and LLANFAIRPWLLGWYN on each. The page showed the whole first line with no ellipsis.
   */
  test.each([
    [51, 'LIVING ROOM LAMP', 'LIVING ROO'],
    [53, 'LIVING ROOM LAMP', 'LIVING ROO'],
    [57, 'LIVING ROOM LAMP', 'LIVING ROO'],
    [51, 'LLANFAIRPWLLGWYN', 'LLANFAIRP'],
    [53, 'LLANFAIRPWLLGWYN', 'LLANFAIRPW'],
    [57, 'LLANFAIRPWLLGWYN', 'LLANFAIRPWL'],
  ])('cuts %s px of %s to %s and an ellipsis', (room, word, shown) => {
    const result = barLine(word, room);

    expect(result).toEqual({ text: shown, ellipsis: true });
  });

  /** A word that fits its bar shows whole, with no ellipsis after it. */
  test('leaves a word that fits whole', () => {
    const result = barLine('KITCHEN AND DINE', 128);

    expect(result).toEqual({ text: 'KITCHEN AND DINE', ellipsis: false });
  });
});

describe('a culture\'s gauge', () => {
  /** The last triangle waits for a full bar, so a goal never looks met early, and any reading lights the first. */
  test('keeps the last triangle for a full bar and lights the first for any reading', () => {
    const result = [wholeLit(9, 990), wholeLit(9, 1000), wholeLit(9, 10)];

    expect(result).toEqual([8, 9, 1]);
  });
});

describe('a pixel picture', () => {
  /**
   * A bar's round end drawn a row at a time showed a hairline of black between its rows once the page scaled the
   * watch, so the plugin panels' caps read as stripes where the built-in panels' are solid.
   */
  test('draws its full pixels as one path, row under row', () => {
    const result = pixelPaths(['.#', '##'], 3, 5).full;

    expect(result).toBe('M4 5h1v1h-1zM3 6h2v1h-2z');
  });

  /** The right end is the left one turned over, so a soft pixel at the left lands at the right. */
  test('turns a soft pixel over to the other side', () => {
    const result = pixelPaths(['1#', '2#'], 0, 0, true);

    expect([result.third, result.twoThirds]).toEqual(['M1 0h1v1h-1z', 'M1 1h1v1h-1z']);
  });
});
