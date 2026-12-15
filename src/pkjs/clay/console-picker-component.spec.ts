// @vitest-environment jsdom
/**
 * Specs for the Layout picker split into a console and its layouts.
 *
 * The picker drives the page's Layout dropdown, one pick the watch reads as a layout and its
 * mirroring, while showing it as two choices. Worth pinning is that the two always agree with the
 * pick: a saved pick, mirrored or not, opens on the right console and button, and every choice saves
 * the pick it names. Switching console keeps the layout where it can, so an Engineering wearer
 * trying Klingon stays on Engineering.
 */

import { describe, test, expect } from 'vitest';
import consolePicker, { type ConsoleFamily } from './console-picker-component';

const FAMILIES: ConsoleFamily[] = [
  {
    label: 'Starfleet',
    layouts: [
      { label: 'Stardate', value: 0, hint: 'The classic frame.' },
      { label: 'Tactical', value: 2, hint: 'Panels you can move.' },
      { label: 'Engineering', value: 4 },
      { label: 'Transporter', value: 6 },
      { label: 'Orbit', value: 24, round: true, hint: 'Two rings.' },
    ],
  },
  { label: 'Klingon', layouts: [{ label: 'Engineering', value: 10 }, { label: 'Transporter', value: 8 }] },
  { label: 'Solo', layouts: [{ label: 'Transporter', value: 12 }] },
  { label: 'Romulan', layouts: [{ label: 'Transporter', value: 14 }, { label: 'Engineering', value: 16 }] },
];

/** Builds the picker the way Clay does, then the page around it, with a Layout dropdown holding a saved pick. */
function open(saved: number, platform = 'emery') {
  const holder = document.createElement('div');

  holder.innerHTML = consolePicker.template;

  const root = holder.firstChild as HTMLElement;
  const changes: Array<() => void> = [];
  const dropdown = document.createElement('div');
  const layout = {
    value: saved as unknown,
    $element: [dropdown],
    get: function () { return this.value; },
    set: function (next: unknown) {
      this.value = next;
      changes.forEach((handler) => handler());
    },
    on: (event: string, handler: () => void) => {
      if (event === 'change') {
        changes.push(handler);
      }
    },
  };
  let afterBuild = (): void => {};
  const page = {
    EVENTS: { AFTER_BUILD: 'AFTER_BUILD' },
    meta: { activeWatchInfo: { platform: platform } },
    on: (event: string, handler: () => void) => { afterBuild = handler; },
    getItemByMessageKey: (key: string) => (key === 'APPEARANCE_LAYOUT' ? layout : undefined),
  };
  const context = { $element: [root], config: { label: 'Console', controls: 'APPEARANCE_LAYOUT', families: FAMILIES } };

  consolePicker.initialize.call(context, undefined, page);
  afterBuild();

  return {
    layout: layout,
    dropdown: dropdown,
    family: root.querySelector('.lcars-console-family') as HTMLSelectElement,
    shown: () => (root.querySelector('.value') as HTMLElement).textContent,
    buttons: () => Array.prototype.slice.call(root.querySelectorAll('.lcars-console-btn')) as HTMLButtonElement[],
    lit: () => (root.querySelector('.lcars-console-on') as HTMLElement | null)?.textContent,
    line: () => (root.querySelector('.lcars-console-desc') as HTMLElement).textContent,
  };
}

describe('consolePicker', () => {
  /**
   * Orbit is only drawn on a round watch. Offering it on a Pebble Time 2 would save a pick that watch shows as
   * Stardate, which reads as a broken button.
   */
  test.each([['gabbro', true], ['emery', false]])('offers a round layout on %s: %s', (platform, offered) => {
    const picker = open(0, platform);

    const result = picker.buttons().map((button) => button.textContent);

    expect(result.includes('Orbit')).toBe(offered);
  });

  /**
   * The phone keeps one set of settings for both watches, so a pick made for a Round 2 can be open on a
   * Pebble Time 2. The page has to say why no button is lit rather than describe rings that are not there.
   */
  test('says what this watch shows for a round pick it has no layout for', () => {
    const picker = open(24);

    const result = [picker.shown(), picker.line()];

    expect(result).toEqual(['Starfleet', 'Orbit is only on the Pebble Round 2. This watch shows Stardate in its place.']);
  });

  /** A Klingon wearer opening the page must see Klingon and Transporter, or the next save puts them back on Starfleet. */
  test('opens on the console and layout of the saved pick', () => {
    const picker = open(8);

    const result = [picker.shown(), picker.lit()];

    expect(result).toEqual(['Klingon', 'Transporter']);
  });

  /** A mirrored pick is odd, so the mirrored bit has to drop or Engineering Mirrored would light nothing. */
  test('reads a mirrored pick as its plain layout', () => {
    const picker = open(5);

    const result = [picker.shown(), picker.lit()];

    expect(result).toEqual(['Starfleet', 'Engineering']);
  });

  /** The button is the only way to reach a layout, so it has to save the pick the watch reads for it. */
  test('saves the pick of a tapped layout', () => {
    const picker = open(0);

    picker.buttons()[1].click();

    expect(picker.layout.value).toBe(2);
  });

  /** Trying Klingon from Engineering should land on Klingon Engineering, not throw the wearer onto another layout. */
  test('keeps the layout name when switching console', () => {
    const picker = open(4);

    picker.family.value = 'f1';
    picker.family.dispatchEvent(new Event('change'));

    expect(picker.layout.value).toBe(10);
  });

  /**
   * The name decides, not the button's place, so a Klingon Engineering wearer trying Romulan lands on
   * Romulan Engineering even though Romulan lists it second.
   */
  test('keeps the layout name between two non-Starfleet consoles', () => {
    const picker = open(10);

    picker.family.value = 'f3';
    picker.family.dispatchEvent(new Event('change'));

    expect(picker.layout.value).toBe(16);
  });

  /** A console without the layout falls back to its first, so a Stardate wearer trying Klingon gets Klingon Engineering. */
  test('takes the first layout when the new console lacks the name', () => {
    const picker = open(0);

    picker.family.value = 'f1';
    picker.family.dispatchEvent(new Event('change'));

    expect(picker.layout.value).toBe(10);
  });

  /** A console with one layout has nothing to pick between, so a lone button would only be noise. */
  test('shows no buttons for a console with one layout', () => {
    const picker = open(12);

    const result = picker.buttons();

    expect(result).toHaveLength(0);
  });

  /** The line under the buttons says what the picked layout is, so it has to follow a tap or it describes the wrong one. */
  test('shows the line of the picked layout', () => {
    const picker = open(0);

    picker.buttons()[1].click();

    expect(picker.line()).toBe('Panels you can move.');
  });

  /** The dropdown stays on the page only so the build counts its picks, so the wearer must never see both. */
  test('hides the Layout dropdown it drives', () => {
    const picker = open(0);

    const result = picker.dropdown.style.display;

    expect(result).toBe('none');
  });

  /** Redrawing the buttons on a tap took the tapped one off the page, and the phone scrolled back to the top. */
  test('keeps the tapped button on the page', () => {
    const picker = open(0);
    const tapped = picker.buttons()[1];

    tapped.click();

    expect(picker.buttons()[1]).toBe(tapped);
  });
});
