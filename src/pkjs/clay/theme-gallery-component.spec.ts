// @vitest-environment jsdom
/**
 * Specs for the Frame Theme picker drawn as a grid of watch shots.
 *
 * The tiles stand in for the dropdown, so a tap has to save the theme the way the dropdown did. The
 * tiles are drawn from the hidden select's options, which is how the page's rename of Klingon Replica
 * to Klingon reaches them. Each tile also has to show the picked layout, since a theme looks different
 * on every layout.
 */

import { describe, test, expect } from 'vitest';
import themeGallery from './theme-gallery-component';

const SHOT_A = 'data:image/png;base64,AAAA';
const SHOT_B = 'data:image/png;base64,BBBB';

/** Builds the gallery the way Clay does, with a Layout sibling it reaches once the page is built. */
function open(saved: number, layout: number) {
  const holder = document.createElement('div');

  holder.innerHTML = themeGallery.template;

  const root = holder.firstChild as HTMLElement;
  const pick = root.querySelector('.lcars-gallery-pick') as HTMLSelectElement;
  const siblingChanges: Array<() => void> = [];
  const sibling = {
    value: layout,
    get: function () { return this.value; },
    on: (event: string, handler: () => void) => { siblingChanges.push(handler); },
  };
  let afterBuild = (): void => {};
  const context = {
    $element: [root],
    config: {
      label: 'Frame Theme',
      options: [{ label: 'Classic', value: 0 }, { label: 'Voyager', value: 7 }, { label: 'Klingon Replica', value: 12 }],
      previews: { '0': { '0': [SHOT_A], '7': [SHOT_A] }, '4': { '0': [SHOT_B], '7': [SHOT_B] } },
      previewsByKey: 'APPEARANCE_LAYOUT',
      hints: { 'Classic': 'From the shows.', 'Klingon Replica': 'My take on Klingon screens.', 'Klingon': 'My take on a Klingon console.' },
    },
    on: (event: string, handler: () => void) => {
      if (event === 'change') {
        pick.addEventListener('change', handler);
      }
    },
  };
  const page = {
    EVENTS: { AFTER_BUILD: 'AFTER_BUILD' },
    on: (event: string, handler: () => void) => { afterBuild = handler; },
    getItemByMessageKey: () => sibling,
  };

  themeGallery.initialize.call(context, undefined, page);
  pick.value = String(saved);
  pick.dispatchEvent(new Event('change'));
  afterBuild();

  return {
    pick: pick,
    tiles: () => Array.prototype.slice.call(root.querySelectorAll('.lcars-gallery-tile')) as HTMLElement[],
    names: () => Array.prototype.slice.call(root.querySelectorAll('.lcars-gallery-name')).map((el: HTMLElement) => el.textContent),
    lit: () => (root.querySelector('.lcars-gallery-on .lcars-gallery-name') as HTMLElement | null)?.textContent,
    line: () => (root.querySelector('.lcars-gallery-desc') as HTMLElement).textContent,
    switchLayout: (next: number) => {
      sibling.value = next;
      siblingChanges.forEach((handler) => handler());
    },
  };
}

describe('themeGallery', () => {
  /**
   * The phone keeps one set of settings for both watches, so an Orbit pick can be open on a watch that is not
   * round. That watch shows Stardate, and pictures of rings there would promise a face it cannot draw.
   */
  test("shows Stardate's pictures for an Orbit pick on a watch that is not round", () => {
    const gallery = open(0, 24);

    const result = gallery.tiles()[0].querySelector('img')?.src;

    expect(result).toBe(SHOT_A);
  });

  /** The tiles are the only way to pick a theme, so a tap has to save it like the dropdown did. */
  test('saves the theme of a tapped tile', () => {
    const gallery = open(0, 0);

    gallery.tiles()[1].click();

    expect(gallery.pick.value).toBe('7');
  });

  /** A wearer opening the page has to see their saved theme lit, or they cannot tell what they have. */
  test('lights the saved theme', () => {
    const gallery = open(7, 0);

    const result = gallery.lit();

    expect(result).toBe('Voyager');
  });

  /**
   * On a Klingon layout the page renames Klingon Replica to Klingon and moves it first, then raises the
   * select's change. Tiles drawn from a stale copy would still offer a Klingon Replica that has no frame there.
   */
  test('follows a renamed and reordered option', () => {
    const gallery = open(0, 0);
    const option = gallery.pick.querySelector('option[value="12"]') as HTMLOptionElement;

    option.textContent = 'Klingon';
    gallery.pick.insertBefore(option, gallery.pick.firstChild);
    gallery.pick.dispatchEvent(new Event('change'));

    expect(gallery.names()).toEqual(['Klingon', 'Classic', 'Voyager']);
  });

  /** A theme looks different on every layout, so the shots have to follow the Layout picked above. */
  test('shows the picked layout in each tile', () => {
    const gallery = open(0, 0);

    gallery.switchLayout(4);

    expect((gallery.tiles()[0].querySelector('img') as HTMLImageElement).src).toBe(SHOT_B);
  });

  /** A mirrored pick has no shots of its own, so it borrows the plain layout's rather than showing empty tiles. */
  test('shows the plain layout for a mirrored pick', () => {
    const gallery = open(0, 5);

    const result = (gallery.tiles()[0].querySelector('img') as HTMLImageElement).src;

    expect(result).toBe(SHOT_B);
  });

  /** The line says whether a theme is from the shows, so it has to follow a tap or it vouches for the wrong one. */
  test('shows the line of the picked theme', () => {
    const gallery = open(0, 0);

    gallery.tiles()[2].click();

    expect(gallery.line()).toBe('My take on Klingon screens.');
  });

  /** On a Klingon layout Klingon Replica is renamed Klingon, its own theme there, so the line has to follow the new name. */
  test('shows the line for the name a renamed theme takes', () => {
    const gallery = open(12, 8);
    const option = gallery.pick.querySelector('option[value="12"]') as HTMLOptionElement;

    option.textContent = 'Klingon';
    gallery.pick.dispatchEvent(new Event('change'));

    expect(gallery.line()).toBe('My take on a Klingon console.');
  });

  /**
   * Redrawing every tile on a tap took the tapped one off the page while it held focus, and the phone
   * scrolled back to the top of the settings. A tap has to keep the same tiles and only move the light.
   */
  test('keeps the tapped tile on the page', () => {
    const gallery = open(0, 0);
    const tapped = gallery.tiles()[1];

    tapped.click();

    expect(gallery.tiles()[1]).toBe(tapped);
  });
});
