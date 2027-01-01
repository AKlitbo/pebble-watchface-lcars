/**
 * Specs for laying a Plugin panel's words out the way panel_plugin.c does.
 *
 * The page's picture of a panel is the wearer's only look at it before it reaches the watch. A long reading,
 * such as a birthday's name, once showed centred and cut at both ends in Big Value, and ran over its row's name
 * in Rows, while the watch steps it down and cuts it from its end. Worth pinning are the places where the two
 * could part: the size a long value steps down to, where it is cut, a row's name giving way to its value, and
 * a caption dropped for want of room. The watch lays a panel out the same way in every frame style, so the
 * layout takes none, and every shape and style is checked with long words on a square and a round watch.
 */

import { describe, test, expect } from 'vitest';
import type { PanelView } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import type { Shape } from '../model/geometry';
import type { PanelCatalogue, PanelDef } from '../../../paf/ts/readings/plugin-panels';
import { panelLayout } from './panel-layout';
import { offersIcon } from './plugin-picture';
import type { PanelWords } from './panel-layout';

const LONG = "STEPHANIE DOWDELL'S BIRTHDAY";

/** A field as the view gives it. */
function field(label: string, value: string, unit?: string, bar: number | null = null): PanelView['fields'][number] {
  return { label, value, unit, bar, note: [] };
}

/** A calendar panel whose first value runs long, with two short fields after it. */
const BIRTHDAY: PanelView = { header: 'NAME', fields: [field('NAME', LONG), field('WHEN', 'TOMORROW'), field('WHERE', 'HOME')] } as PanelView;

/** The words as text, size, left edge, and width. */
function brief(words: PanelWords[]): [string, number, number, number][] {
  return words.map((one) => [one.text, one.size, one.x, one.width]);
}

describe('a long value', () => {
  /** Big Value centred the whole name and cut it at both ends, where the watch fits it from the left and cuts its end. */
  test('steps down and is cut from its end on a tall panel', () => {
    const result = brief(panelLayout(BIRTHDAY, 'tall', false, 3, false).words)[0];

    expect(result).toEqual(['STEPHANIE DO', 12, 5, 59]);
  });

  /** The full panel's value keeps left of the other fields' column, so it is cut shorter there. */
  test('keeps left of the full panel\'s other fields', () => {
    const result = brief(panelLayout(BIRTHDAY, 'full', false, 3, false).words)[0];

    expect(result).toEqual(['STEPHANIE DOW', 12, 4, 67]);
  });

  /** A wide panel's value is kept to the 23 characters the watch holds, and its caption goes for want of room. */
  test('takes the whole of a wide panel and leaves its caption off', () => {
    const result = brief(panelLayout(BIRTHDAY, 'wide', false, 3, false).words);

    expect(result).toEqual([["STEPHANIE DOWDELL'S BIR", 14, 3, 128]]);
  });

  /** A unit the value has no room for goes before any of the value's characters do. */
  test('drops its unit before losing characters on a single panel', () => {
    const view = { header: '', fields: [field('ENERGY', '123456789012 KWH', 'KWH')] } as PanelView;

    const result = brief(panelLayout(view, 'single', false, 1, false).words);

    expect(result).toEqual([['123456789012', 12, 3, 60]]);
  });
});

describe('a row', () => {
  /** Rows drew the long value over its row's name, where the watch gives the name only what the value leaves. */
  test('leaves its name out when the value takes the whole row', () => {
    const result = brief(panelLayout(BIRTHDAY, 'tall', true, 3, false).words.filter((words) => words.foot === 23));

    expect(result).toEqual([['STEPHANIE DOWD', 10, 6, 60]]);
  });

  /** A name longer than its room is cut to it, so it stops short of the value. */
  test('cuts its name to the room its value leaves', () => {
    const result = brief(panelLayout(BIRTHDAY, 'tall', true, 3, false).words.filter((words) => words.foot === 36));

    expect(result).toEqual([
      ['TOMORROW', 12, 16, 50],
      ['W', 10, 3, 7],
    ]);
  });
});

describe('every shape and style with long words', () => {
  const shapes: Shape[] = ['single', 'tall', 'wide', 'full'];
  const cases = shapes.flatMap((shape) => [false, true].flatMap((rows) => [false, true].map((round) => ({ shape, rows, round }))));
  const long = { header: LONG, fields: [field(LONG, LONG + ' ' + LONG, 'KWH', 0.5), field(LONG, LONG, 'KWH'), field(LONG, LONG)] } as PanelView;
  // a single's reading runs to its column's right edge, which on Tactical's first column is 71 from its bar
  const widths: Record<Shape, number> = { single: 71, tall: 69, wide: 142, full: 142 };

  /** A word past the panel's edge or over another word would show on the page where the watch never draws it. */
  test.each(cases)('keeps every word inside the $shape panel and clear of the rest, rows $rows, round $round', ({ shape, rows, round }) => {
    const words = panelLayout(long, shape, rows, 3, round).words;

    const result = words.filter((one, index) => one.x < 0 || one.x + one.width > widths[shape] || words.some((other, at) => at !== index && other.foot === one.foot && other.x < one.x + one.width && one.x < other.x + other.width));

    expect(result).toEqual([]);
  });
});

describe('a panel with an icon', () => {
  const steps = { header: '', fields: [field('STEPS', '123456 STEPS', 'STEPS')] } as PanelView;
  const sky = { header: '', fields: [field('SKY', 'PARTLY CLOUDY AND COOL')] } as PanelView;

  /** The watch keeps the icon's room before the value, so a preview using the whole row would fit a value the watch cuts. */
  test('fits the wide panel\'s value in what the icon leaves', () => {
    const result = brief(panelLayout(sky, 'wide', false, 3, false, true).words);

    expect(result).toEqual([['PARTLY CLOUDY AND COOL', 12, 20, 110]]);
  });

  /** A tall panel centres its icon and value together, so the value starts after the icon rather than in the middle. */
  test('centres the tall panel\'s icon and value together', () => {
    const layout = panelLayout(steps, 'tall', false, 3, false, true);

    const result = [layout.icon, brief(layout.words)];

    expect(result).toEqual([{ x: 5, y: 18 }, [['123456', 12, 22, 30]]]);
  });

  /** A plugin that offers its reading as an icon gets one on the watch, so the page keeps its room. */
  test('is known from the plugin offering the reading as an icon', () => {
    const panel = { name: 'Steps', size: '1x4', style: 'big', header: 'name', ownText: '', colours: {}, border: true, from: { plugin: { uuid: 'fit', name: 'Fit' }, source: 'health/day', instance: { id: '#0', label: '' }, fields: ['steps'] } } as unknown as PanelDef;
    const catalogue = { plugins: [{ uuid: 'fit', name: 'Fit', sources: [{ category: 'health', items: ['day'], properties: { steps: ['numericValue', 'icon'] } }] }], copy: {}, complications: [] } as unknown as PanelCatalogue;

    const result = offersIcon(panel, catalogue);

    expect(result).toBe(true);
  });

  /** The phone can name a plugin's uuid in capitals while a panel keeps it lowercased, and the icon's room went missing. */
  test('is known from a plugin whose uuid the phone writes in capitals', () => {
    const panel = { name: 'Steps', size: '1x4', style: 'big', header: 'name', ownText: '', colours: {}, border: true, from: { plugin: { uuid: '8a3f4c2e-1d5b-4e7a-9c0f-2b6d8e4a1c3f', name: 'Fit' }, source: 'health/day', instance: { id: '#0', label: '' }, fields: ['steps'] } } as unknown as PanelDef;
    const catalogue = { plugins: [{ uuid: '8A3F4C2E-1D5B-4E7A-9C0F-2B6D8E4A1C3F', name: 'Fit', sources: [{ category: 'health', items: ['day'], properties: { steps: ['numericValue', 'icon'] } }] }], copy: {}, complications: [] } as unknown as PanelCatalogue;

    const result = offersIcon(panel, catalogue);

    expect(result).toBe(true);
  });

  /** A plugin that declares no sources is the phone's to send, and stopping on it left the whole panel undrawn. */
  test('reads a plugin with no sources as offering no icon', () => {
    const panel = { name: 'Steps', size: '1x4', style: 'big', header: 'name', ownText: '', colours: {}, border: true, from: { plugin: { uuid: 'fit', name: 'Fit' }, source: 'health/day', instance: { id: '#0', label: '' }, fields: ['steps'] } } as unknown as PanelDef;
    const catalogue = { plugins: [{ uuid: 'fit', name: 'Fit' }, { uuid: 'fit', name: 'Fit', sources: [null] }], copy: {}, complications: [] } as unknown as PanelCatalogue;

    const result = offersIcon(panel, catalogue);

    expect(result).toBe(false);
  });
});

describe('a single panel\'s room', () => {
  /** Klingon Stardate's right column reads out to 83 from its bar, so a preview cut at the bar's width cut a value the watch shows whole. */
  test('runs a single\'s value to the column\'s reach', () => {
    const view = { header: '', fields: [field('NAME', 'STEPHANIE DOWNING')] } as PanelView;

    const result = [panelLayout(view, 'single', false, 1, false, false, 71).words[0].text, panelLayout(view, 'single', false, 1, false, false, 83).words[0].text];

    expect(result[1].length).toBeGreaterThan(result[0].length);
  });
});

describe('a round watch', () => {
  /** A full panel keeps further in on a round watch so its last line clears the ring. */
  test('starts the full panel\'s value further in', () => {
    const result = panelLayout(BIRTHDAY, 'full', false, 3, true).words[0].x;

    expect(result).toBe(7);
  });
});
