// @vitest-environment jsdom
/**
 * Specs for the Presets tab added after the palette's size tabs.
 *
 * The palette is the framework's and knows nothing of this tab, so the swap between the two boxes is
 * the part worth pinning: picking Presets has to show the presets and light only its own tab, and
 * picking a size tab has to bring the tiles back, or the wearer is left with nothing to drag.
 */

import { describe, test, expect } from 'vitest';
import { addPresetsTab } from './presets-tab';

/** A palette built the way the framework builds one, with a size tab that lights itself when picked. */
function palette() {
  const container = document.createElement('div');
  const wrap = document.createElement('div');
  const tabBar = document.createElement('div');
  const size = document.createElement('button');
  const box = document.createElement('div');
  const actions = document.createElement('div');

  wrap.className = 'pf-palette';
  tabBar.className = 'pf-palette-sizes';
  size.className = 'pf-palette-size active';
  size.dataset.size = '1x1';
  size.addEventListener('click', () => size.classList.add('active'));
  box.className = 'pf-palette-box';
  tabBar.appendChild(size);
  wrap.appendChild(tabBar);
  wrap.appendChild(box);
  container.appendChild(wrap);

  const tab = addPresetsTab(container, actions) as HTMLButtonElement;
  const presets = container.querySelector('.sb-presets-box') as HTMLElement;

  return { tab: tab, size: size, box: box, presets: presets, actions: actions };
}

describe('addPresetsTab', () => {
  /** The presets would sit unreachable in a hidden box if picking their tab did not show it. */
  test('shows the presets in place of the tiles', () => {
    const view = palette();

    view.tab.click();

    expect([view.presets.hidden, view.box.hidden]).toEqual([false, true]);
  });

  /** A size tab left lit beside Presets would say the tiles are showing when they are not. */
  test('lights only the Presets tab', () => {
    const view = palette();

    view.tab.click();

    expect([view.tab.classList.contains('active'), view.size.classList.contains('active')]).toEqual([true, false]);
  });

  /** Picking a size tab has to bring the tiles back, or the wearer has nothing to drag onto the face. */
  test('brings the tiles back for a size tab', () => {
    const view = palette();

    view.tab.click();
    view.size.click();

    expect([view.presets.hidden, view.box.hidden, view.tab.classList.contains('active')]).toEqual([true, false, false]);
  });

  /** The page opens on the tiles, since dragging is the main way to fill a panel. */
  test('opens on the tiles', () => {
    const view = palette();

    const result = [view.presets.hidden, view.box.hidden];

    expect(result).toEqual([true, false]);
  });
});
