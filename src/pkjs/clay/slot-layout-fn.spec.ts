/**
 * Specs for the page code that tells the slot builder which layout is picked.
 *
 * The builder cannot read the Layout picker or the Mirrored switches itself, so this is the only thing
 * keeping its grid and its rail in step with them. Worth pinning are the moments it has to speak, once
 * the page is built and on every change of either, that it waits for the build, since Clay has not
 * listed the rows before then, and that an odd pick found on the page becomes its plain layout with
 * the layout's Mirrored switch on, whether or not the builder is there to tell. Switching to a Klingon
 * layout picks the Klingon theme for the wearer, and a Romulan one the Romulan theme, so switching away
 * has to hand their own theme back.
 */

import { describe, test, expect } from 'vitest';
import slotLayout from './slot-layout-fn';

/** A Clay row that records changes and can be set the way Clay's manipulator sets one. */
function fakeRow(value: unknown) {
  const changes: Array<() => void> = [];

  return {
    value: value,
    $element: [],
    get: function () { return this.value; },
    set: function (next: unknown) {
      this.value = next;
      changes.forEach((handler) => handler());
    },
    on: function (event: string, handler: () => void) {
      if (event === 'change') {
        changes.push(handler);
      }
    },
  };
}

/**
 * A Clay page with the Layout picker, the Mirrored switches, the Frame Theme picker, and the builder on
 * it, recording what the builder is told.
 */
function fakePage(layout: string, hooked: boolean, mirrors = [false, false, false], themeValue: unknown = 0) {
  const handlers: Record<string, () => void> = {};
  const told: string[] = [];
  const watch: Array<{ platform: string; toldBefore: number }> = [];
  const picker = fakeRow(layout);
  const theme = fakeRow(themeValue);
  const switches = mirrors.map((on) => fakeRow(on));
  const host = hooked ? {
    _sbLayout: (value: string) => { told.push(value); },
    _sbPlatform: (platform: string) => { watch.push({ platform: platform, toldBefore: told.length }); },
  } : {};
  const builder = { $element: [host], get: () => '23', on: () => {} };
  const rows: Record<string, unknown> = {
    APPEARANCE_LAYOUT: picker,
    APPEARANCE_MIRROR_STARDATE: switches[0],
    APPEARANCE_MIRROR_TACTICAL: switches[1],
    APPEARANCE_MIRROR_ENGINEERING: switches[2],
    APPEARANCE_THEME: theme,
    APPEARANCE_SLOT_LEFT_TOP: builder,
  };
  const page = {
    EVENTS: { AFTER_BUILD: 'AFTER_BUILD' },
    on: (event: string, handler: () => void) => { handlers[event] = handler; },
    getItemByMessageKey: (key: string) => rows[key],
  };

  return {
    page: page,
    told: told,
    watch: watch,
    picker: picker,
    switches: switches,
    theme: theme,
    build: () => handlers.AFTER_BUILD(),
  };
}

describe('slotLayout', () => {
  /** Clay has not listed the rows before the build, so speaking any earlier would find no builder and leave it on Stardate. */
  test('waits for the page to be built', () => {
    const fake = fakePage('2', true);

    slotLayout.call(fake.page as never);

    expect(fake.told).toEqual([]);
  });

  /**
   * The Round 2 has no heart rate sensor, and the builder only learns which watch it is drawing for
   * here. It has to hear before the layout, or the first draw offers panels that would only show dashes.
   */
  test('tells the builder which watch it is before the layout', () => {
    const fake = fakePage('2', true);
    const page = Object.assign(fake.page, { meta: { activeWatchInfo: { platform: 'gabbro' } } });

    slotLayout.call(page as never);
    fake.build();

    expect(fake.watch).toEqual([{ platform: 'gabbro', toldBefore: 0 }]);
  });

  /**
   * Every round layout has LINK and QUIET on its frame and no glyphs, so a wearer flipping these switches
   * on a Round 2 would see nothing change. The Pebble Time 2 draws both glyphs and has to keep them.
   */
  test.each([['gabbro', ['none', 'none']], ['emery', ['', '']]])('shows the glyph switches as %s needs them', (platform, expected) => {
    const fake = fakePage('0', true);
    const shown = ['', ''];
    const rows = ['CONNECTION_BLUETOOTH_ICON', 'APPEARANCE_QUIET_TIME_ICON'];
    const find = fake.page.getItemByMessageKey;
    const page = Object.assign(fake.page, {
      meta: { activeWatchInfo: { platform: platform } },
      getItemByMessageKey: (key: string) => {
        const row = rows.indexOf(key);

        return row < 0 ? find(key) : { $element: [{ style: { setProperty: (_name: string, value: string) => { shown[row] = value; } } }] };
      },
    });

    slotLayout.call(page as never);
    fake.build();

    expect(shown).toEqual(expected);
  });

  /** A returning wearer on Tactical has to see its three grids as the page opens, not Stardate's one grid with eight of their twelve picks hidden. */
  test('hands the saved layout to the builder once the page is built', () => {
    const fake = fakePage('2', true);

    slotLayout.call(fake.page as never);
    fake.build();

    expect(fake.told).toEqual(['2']);
  });

  /** Switching the picker has to redraw the builder, or the wearer would edit the layout they just left. */
  test('hands each new pick to the builder', () => {
    const fake = fakePage('0', true);

    slotLayout.call(fake.page as never);
    fake.build();
    fake.picker.set('2');

    expect(fake.told).toEqual(['0', '2']);
  });

  /** The sketch runs its rail down the right only when the picked layout's own switch is on, and the watch reads the pick the same way. */
  test('hands the builder a mirrored pick once that layout is switched to mirrored', () => {
    const fake = fakePage('4', true);

    slotLayout.call(fake.page as never);
    fake.build();
    fake.switches[2].set(true);

    expect(fake.told).toEqual(['4', '5']);
  });

  /**
   * Klingon Stardate shares the Stardate layout's Mirrored switch on the watch, so the sketch has to
   * follow that switch too, or it shows the rail on the wrong side.
   */
  test('hands the builder a mirrored Klingon Stardate pick once Stardate is switched to mirrored', () => {
    const fake = fakePage('12', true);

    slotLayout.call(fake.page as never);
    fake.build();
    fake.switches[0].set(true);

    expect(fake.told).toEqual(['12', '13']);
  });

  /**
   * A wearer with a 13 saved has Klingon Stardate mirrored. It has to open with the Stardate switch on,
   * which Klingon Stardate reads, or the next save drops the mirror.
   */
  test('turns a saved mirrored Klingon Stardate pick into the Stardate switch', () => {
    const fake = fakePage('13', false);

    slotLayout.call(fake.page as never);
    fake.build();

    const result = { layout: fake.picker.value, mirrored: fake.switches[0].value };

    expect(result).toEqual({ layout: 12, mirrored: true });
  });

  /**
   * Romulan Stardate and Romulan Engineering share the Stardate and Engineering Mirrored switches on the
   * watch. A wearer with 19 or 17 saved has to open with that switch on, or the next save drops the mirror.
   */
  test.each([
    ['19', 18, 0],
    ['17', 16, 2],
  ])('turns a saved mirrored Romulan pick %s into its shared switch', (saved, layout, mirror) => {
    const fake = fakePage(saved, false);

    slotLayout.call(fake.page as never);
    fake.build();

    const result = { layout: fake.picker.value, mirrored: fake.switches[mirror].value };

    expect(result).toEqual({ layout: layout, mirrored: true });
  });

  /** Another layout's switch says nothing about the one on show, so Stardate mirrored leaves Tactical's sketch alone. */
  test('reads only the picked layout\'s switch', () => {
    const fake = fakePage('2', true, [true, false, false]);

    slotLayout.call(fake.page as never);
    fake.build();

    expect(fake.told).toEqual(['2']);
  });

  /**
   * A wearer with a 3 saved has Tactical mirrored, and the picker lists no 3 once the page is built. It
   * has to open as Tactical with Tactical's switch on, or the page shows no layout picked and the next
   * save drops the mirror.
   */
  test('turns a saved mirrored pick into its layout with the switch on', () => {
    const fake = fakePage('3', true);

    slotLayout.call(fake.page as never);
    fake.build();

    const result = { layout: fake.picker.value, mirrored: fake.switches[1].value, told: fake.told };

    expect(result).toEqual({ layout: 2, mirrored: true, told: ['3'] });
  });

  /** The mirrored picks are only listed so a saved one can be read, so a picker still offering them would give two ways to mirror a layout. */
  test('takes the mirrored picks off the list once the page is built', () => {
    const fake = fakePage('0', true);
    const list = ['0', '1', '2', '3', '4', '5', '6'];
    const parent = { removeChild: (option: { value: string }) => { list.splice(list.indexOf(option.value), 1); } };
    const options = list.map((value) => ({ value: value, parentNode: parent }));

    (fake.picker as { $element: unknown[] }).$element = [{ querySelectorAll: () => options }];

    slotLayout.call(fake.page as never);
    fake.build();

    expect(list).toEqual(['0', '2', '4', '6']);
  });

  /** A page whose builder failed to hang its hook still has to turn an odd pick into the switch, or it shows two ways to mirror. */
  test('turns a saved mirrored pick into the switch without the builder', () => {
    const fake = fakePage('5', false);

    slotLayout.call(fake.page as never);
    fake.build();

    const result = { layout: fake.picker.value, mirrored: fake.switches[2].value };

    expect(result).toEqual({ layout: 4, mirrored: true });
  });

  /** A page without the builder's hook must be left alone rather than throw and stop the rest of the page code. */
  test('leaves a page whose builder has no hook alone', () => {
    const fake = fakePage('1', false);

    slotLayout.call(fake.page as never);

    const result = () => fake.build();

    expect(result).not.toThrow();
  });

  /**
   * Trying a Klingon layout picks the Klingon theme. Going back has to restore the wearer's own theme,
   * or the LCARS layout comes back on Klingon Replica and their pick is lost.
   */
  test('puts the theme from before back on switching away from a Klingon layout', () => {
    const fake = fakePage('0', true, [false, false, false], 7);

    slotLayout.call(fake.page as never);
    fake.build();
    fake.picker.set(8);
    const onKlingon = fake.theme.value;

    fake.picker.set(0);

    const result = { onKlingon: onKlingon, after: fake.theme.value };

    expect(result).toEqual({ onKlingon: 12, after: 7 });
  });

  /** Klingon Stardate is a Klingon layout like the others, so picking it starts it on the Klingon theme. */
  test('picks the Klingon theme on switching to Klingon Stardate', () => {
    const fake = fakePage('0', true, [false, false, false], 7);

    slotLayout.call(fake.page as never);
    fake.build();
    fake.picker.set(12);

    expect(fake.theme.value).toBe(12);
  });

  /** Romulan Stardate's first theme is Romulan, so picking it from an LCARS layout starts it there. */
  test('picks the Romulan theme on switching to Romulan Stardate', () => {
    const fake = fakePage('0', true, [false, false, false], 7);

    slotLayout.call(fake.page as never);
    fake.build();
    fake.picker.set(18);

    expect(fake.theme.value).toBe(14);
  });

  /**
   * Going from a Klingon layout to a Romulan one with the Klingon theme still on would show the Romulan
   * frames in Klingon red. The Klingon theme gives way to the Romulan one, and the wearer's own theme
   * from before still comes back on leaving for an LCARS layout.
   */
  test('swaps the Klingon theme for the Romulan one between the consoles', () => {
    const fake = fakePage('0', true, [false, false, false], 7);

    slotLayout.call(fake.page as never);
    fake.build();
    fake.picker.set(8);
    fake.picker.set(14);
    const onRomulan = fake.theme.value;

    fake.picker.set(0);

    const result = { onRomulan: onRomulan, after: fake.theme.value };

    expect(result).toEqual({ onRomulan: 14, after: 7 });
  });

  /** A theme the wearer picked on a Romulan layout is their own choice, so moving to a Klingon layout keeps it. */
  test('keeps a theme picked on a Romulan layout when moving to a Klingon one', () => {
    const fake = fakePage('0', true, [false, false, false], 7);

    slotLayout.call(fake.page as never);
    fake.build();
    fake.picker.set(16);
    fake.theme.set(9);
    fake.picker.set(10);

    expect(fake.theme.value).toBe(9);
  });

  /** A theme picked while a Klingon layout is up is the wearer's own choice, so switching away keeps it. */
  test('keeps a theme picked while on a Klingon layout', () => {
    const fake = fakePage('0', true, [false, false, false], 7);

    slotLayout.call(fake.page as never);
    fake.build();
    fake.picker.set(10);
    fake.theme.set(9);
    fake.picker.set(4);

    expect(fake.theme.value).toBe(9);
  });

  /**
   * A page that opens on a Klingon layout has no theme from before to give back, and the Klingon theme
   * on an LCARS layout is Klingon Replica, so switching away starts on Classic.
   */
  test('starts on Classic after leaving a Klingon layout the page opened on', () => {
    const fake = fakePage('8', true, [false, false, false], 12);

    slotLayout.call(fake.page as never);
    fake.build();
    fake.picker.set(4);

    expect(fake.theme.value).toBe(0);
  });
});

describe('the HRV settings', () => {
  const NIGHT_HRV = '4,0,0,72,64,72|23,20,97,1,9,10';

  /** A page whose HRV rows record whether they are hidden, with a builder that can report new picks. */
  function hrvPage(platform: string, night: string, quiet: string, picks: number[]) {
    const fake = fakePage('0', true);
    const hidden: Record<string, boolean> = {};
    const roles: Record<string, ReturnType<typeof fakeRow>> = { APPEARANCE_NIGHT_SETUP: fakeRow(night), APPEARANCE_QUIET_SETUP: fakeRow(quiet) };
    const find = fake.page.getItemByMessageKey;
    const hrvRow = (key: string) => ({ $element: [{ classList: { toggle: (_name: string, on: boolean) => { hidden[key] = on; } } }] });
    let draw: (ids: number[]) => void = () => {};
    const host = (find('APPEARANCE_SLOT_LEFT_TOP') as { $element: Array<Record<string, unknown>> }).$element[0];

    host._sbOnDraw = (handler: (ids: number[]) => void) => {
      draw = handler;
      handler(picks);
    };

    const page = Object.assign(fake.page, {
      meta: { activeWatchInfo: { platform: platform } },
      getItemByMessageKey: (key: string) => (key.indexOf('HEALTH_HRV_') === 0 ? hrvRow(key) : roles[key] || find(key)),
      getItemById: (id: string) => (id === 'hrv-heading' ? hrvRow(id) : undefined),
    });

    slotLayout.call(page as never);
    fake.build();

    return { hidden: hidden, roles: roles, draw: (ids: number[]) => draw(ids) };
  }

  /**
   * The watch samples for the Night and Quiet Time setups as well as the day look, so a wearer whose only
   * HRV panel is in one of those still has to reach the settings. On a Round 2 they do nothing.
   */
  test.each([
    ['no HRV panel anywhere', 'emery', '0', '0', [23, 20, 0, 1], true],
    ['one on the layout', 'emery', '0', '0', [97, 20, 0, 1], false],
    ['one in the Night setup', 'emery', NIGHT_HRV, '0', [23, 20, 0, 1], false],
    ['one in the Quiet Time setup', 'emery', '0', NIGHT_HRV, [23, 20, 0, 1], false],
    ['one on the layout of a Round 2', 'gabbro', '0', '0', [97, 20, 0, 1], true],
  ])('with %s', (_name, platform, night, quiet, picks, hidden) => {
    const result = hrvPage(platform, night, quiet, picks).hidden;

    expect(result).toEqual({
      'HEALTH_HRV_COUNT': hidden, 'HEALTH_HRV_STILL': hidden, 'HEALTH_HRV_WALK': hidden, 'HEALTH_HRV_SETTLE': hidden, 'hrv-heading': hidden,
    });
  });

  /** The rows have to follow the page as it is edited, or a wearer who just placed HRV Tuning has to reopen it to find the limits. */
  test('follow a panel being placed and a setup being picked', () => {
    const page = hrvPage('emery', '0', '0', [23, 20, 0, 1]);
    const result: boolean[] = [];

    page.draw([107, 20, 20, 20]);
    result.push(page.hidden.HEALTH_HRV_COUNT);
    page.draw([23, 20, 0, 1]);
    result.push(page.hidden.HEALTH_HRV_COUNT);
    page.roles.APPEARANCE_QUIET_SETUP.set(NIGHT_HRV);
    result.push(page.hidden.HEALTH_HRV_COUNT);

    expect(result).toEqual([false, true, false]);
  });
});
