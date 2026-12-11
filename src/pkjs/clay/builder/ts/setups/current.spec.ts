// @vitest-environment jsdom
/**
 * Specs for reading the look off the settings page and putting a saved setup back onto it.
 *
 * The look is spread over many rows, and the page reacts to some of them: a Layout change puts on the
 * Klingon or Romulan theme. So what is worth pinning is that Save folds the family's Mirrored switch
 * into the pick, that Load sets the theme after the Layout pick so the setup's own theme wins, and that
 * Load leaves alone the gauges and core of layouts the setup does not draw.
 */

import { describe, test, expect, beforeEach } from 'vitest';
import { applyCurrent, readCurrent } from './current';
import type { Page, PageItem } from './current';

/** Puts the panel builder's stores on the page the way the config does. */
function mountStores(values: Record<string, string>): HTMLElement {
  document.body.innerHTML = '';

  Object.keys(values).forEach((cls) => {
    const input = document.createElement('input');

    input.className = 'pf-hidden-store ' + cls;
    input.value = values[cls];
    document.body.appendChild(input);
  });

  const root = document.createElement('div');

  document.body.appendChild(root);
  return root;
}

/**
 * A page of rows by message key that records the order rows are set in. Setting the Layout pick onto a
 * Klingon layout puts on the Klingon theme, as the face's customClay does.
 */
function fakePage(values: Record<string, unknown>): { page: Page; order: string[]; values: Record<string, unknown> } {
  const order: string[] = [];
  const items: Record<string, PageItem> = {};

  Object.keys(values).forEach((key) => {
    items[key] = {
      get: () => values[key],
      set: (value: unknown) => {
        values[key] = value;
        order.push(key);

        // Klingon Tactical is layout 10, saved as the pick 20
        if (key === 'APPEARANCE_LAYOUT' && value === 20) {
          values.APPEARANCE_THEME = 12;
        }
      },
    };
  });

  return { page: { getItemByMessageKey: (key) => items[key] }, order, values };
}

/** A Starfleet day look on Stardate in Classic, with every row the look spans. */
function dayLook(): Record<string, unknown> {
  return {
    APPEARANCE_LAYOUT: 0,
    APPEARANCE_MIRROR_STARDATE: false,
    APPEARANCE_MIRROR_TACTICAL: true,
    APPEARANCE_MIRROR_ENGINEERING: false,
    APPEARANCE_THEME: 0,
    APPEARANCE_BAR_LABELS: 0,
    APPEARANCE_GAUGE_LEFT: 2,
    APPEARANCE_GAUGE_RIGHT: 1,
    APPEARANCE_ENGINEERING_CORE: 2,
    APPEARANCE_SLOT_LEFT_TOP: '23',
  };
}

/**
 * The fake page with a panel builder on it that behaves as the real one does: it keeps its own copy of
 * Tactical's picks, takes them from the store on a reload, and writes them back over the store whenever
 * the Layout changes.
 */
function pageWithBuilder(values: Record<string, unknown>): { page: Page; builderPicks: () => string } {
  const { page } = fakePage(values);
  let picks = '';
  const host = document.createElement('div') as HTMLElement & { _sbReload?: () => void };
  const store = (): HTMLInputElement => document.querySelector('.sb-tac') as HTMLInputElement;

  picks = store().value;

  host._sbReload = () => { picks = store().value; };

  const wrapped: Page = {
    getItemByMessageKey: (key) => {
      const item = page.getItemByMessageKey(key);

      if (key === 'APPEARANCE_SLOT_LEFT_TOP' && item) {
        return Object.assign({}, item, { $element: [host] });
      }

      if (key === 'APPEARANCE_LAYOUT' && item) {
        return Object.assign({}, item, {
          set: (value: unknown) => {
            item.set(value);
            store().value = picks;
          },
        });
      }

      return item;
    },
  };

  return { page: wrapped, builderPicks: () => picks };
}

beforeEach(() => {
  document.body.innerHTML = '';
});

describe('readCurrent', () => {
  /** The picker saves the plain layout, so a Save that missed the switch would lose the mirror. */
  test('folds the family\'s Mirrored switch into the pick', () => {
    const root = mountStores({ 'sb-tac': '84,20,20,20,23,20,0,1,85,20,20,20' });
    const { page } = fakePage(Object.assign(dayLook(), { APPEARANCE_LAYOUT: 20 }));

    const result = readCurrent(page, root);

    expect(result.pick).toBe(21);
    expect(result.panels).toEqual([84, 20, 20, 20, 23, 20, 0, 1, 85, 20, 20, 20]);
  });

  /** The Stardate layout keeps its upper-left panel on the builder's own key and the rest on stores. */
  test('reads the Stardate layout\'s four panels from the builder and its stores', () => {
    const root = mountStores({ 'sb-lb': '20', 'sb-rt': '0', 'sb-rb': '1' });
    const { page } = fakePage(dayLook());

    const result = readCurrent(page, root);

    expect(result.panels).toEqual([23, 20, 0, 1]);
  });
});

describe('applyCurrent', () => {
  /**
   * Loading a Klingon Tactical setup in Classic onto a Stardate day look. The page puts on the Klingon
   * theme when the Layout changes, so the setup's theme has to be set after the pick to come out as Classic.
   */
  test('sets the theme after the Layout pick, so the setup\'s theme wins', () => {
    const root = mountStores({ 'sb-tac': '' });
    const { page, values } = fakePage(dayLook());
    const setup = { pick: 21, theme: 0, labels: 1, gaugeLeft: 72, gaugeRight: 64, core: 72, panels: [84, 20, 20, 20, 23, 20, 0, 1, 85, 20, 20, 20] };

    applyCurrent(page, root, setup);

    expect(values.APPEARANCE_THEME).toBe(0);
    expect(values.APPEARANCE_LAYOUT).toBe(20);
    expect(values.APPEARANCE_MIRROR_TACTICAL).toBe(true);
  });

  /** The panels go in before the pick, so the builder draws the setup's panels when the layout changes. */
  test('writes the panels, then the mirror, then the pick, then the theme', () => {
    const root = mountStores({ 'sb-tac': '' });
    const { page, order } = fakePage(dayLook());
    const setup = { pick: 20, theme: 12, labels: 0, gaugeLeft: 72, gaugeRight: 64, core: 72, panels: [84, 20, 20, 20, 23, 20, 0, 1, 85, 20, 20, 20] };

    applyCurrent(page, root, setup);

    expect((document.querySelector('.sb-tac') as HTMLInputElement).value).toBe('84,20,20,20,23,20,0,1,85,20,20,20');
    expect(order.slice(0, 3)).toEqual(['APPEARANCE_MIRROR_TACTICAL', 'APPEARANCE_LAYOUT', 'APPEARANCE_THEME']);
  });

  /**
   * Loading Klingon Tactical from a Stardate day look. The panel builder redraws on a Layout change and
   * writes its own picks back over every store, so a Load that did not have it read the store first got
   * the right layout with the wearer's old Tactical panels.
   */
  test('keeps the setup\'s panels through the builder\'s redraw on the Layout change', () => {
    const root = mountStores({ 'sb-tac': '84,20,20,20,20,20,20,20,85,20,20,20' });
    const { page, builderPicks } = pageWithBuilder(dayLook());
    const setup = { pick: 20, theme: 12, labels: 0, gaugeLeft: 72, gaugeRight: 64, core: 72, panels: [84, 20, 20, 20, 23, 20, 0, 1, 85, 20, 20, 20] };

    applyCurrent(page, root, setup);

    expect((document.querySelector('.sb-tac') as HTMLInputElement).value).toBe('84,20,20,20,23,20,0,1,85,20,20,20');
    expect(builderPicks()).toBe('84,20,20,20,23,20,0,1,85,20,20,20');
  });

  /** A Stardate setup has no gauges or core, so loading it keeps the ones set for other layouts. */
  test('leaves the gauges and the core alone for a Stardate setup', () => {
    const root = mountStores({ 'sb-lb': '20', 'sb-rt': '0', 'sb-rb': '1' });
    const { page, values } = fakePage(dayLook());
    const setup = { pick: 0, theme: 3, labels: 0, gaugeLeft: 72, gaugeRight: 64, core: 72, panels: [23, 20, 0, 1] };

    applyCurrent(page, root, setup);

    expect([values.APPEARANCE_GAUGE_LEFT, values.APPEARANCE_GAUGE_RIGHT, values.APPEARANCE_ENGINEERING_CORE]).toEqual([2, 1, 2]);
  });

  /** A Transporter setup does bring its gauges, since they are part of how it looks. */
  test('sets the gauges for a Transporter setup', () => {
    const root = mountStores({ 'sb-trn': '' });
    const { page, values } = fakePage(dayLook());
    const setup = { pick: 6, theme: 0, labels: 0, gaugeLeft: 72, gaugeRight: 64, core: 72, panels: [23, 20, 0, 1, 52, 20, 20, 20] };

    applyCurrent(page, root, setup);

    expect([values.APPEARANCE_GAUGE_LEFT, values.APPEARANCE_GAUGE_RIGHT]).toEqual([72, 64]);
  });
});
