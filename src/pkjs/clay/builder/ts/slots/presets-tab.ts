/**
 * Puts the preset buttons behind a Presets tab after the palette's size tabs.
 *
 * As a tab the presets sit in the palette, where the other ways to fill a panel already are, and take
 * no room beside the face until picked. The palette is the framework's and has no way to add a tab of
 * its own, so this adds one beside its size tabs and swaps its box for a box of presets. Picking a size
 * tab swaps back.
 */

/**
 * Adds the Presets tab and its box, and moves the preset buttons into it.
 *
 * A palette that is not on the page, or not built the way this expects, leaves the buttons where they
 * are, so they still work beside the face.
 *
 * @param palette The element the palette was built into.
 * @param actions The preset buttons and Clear All, moved into the new box.
 * @return The tab, or null when the palette had nowhere to put one.
 */
export function addPresetsTab(palette: HTMLElement, actions: HTMLElement): HTMLButtonElement | null {
  const foundBar = palette.querySelector<HTMLElement>('.pf-palette-sizes');
  const foundBox = palette.querySelector<HTMLElement>('.pf-palette-box');

  if (!foundBar || !foundBox || !foundBox.parentNode) {
    return null;
  }

  const tabBar = foundBar;
  const box = foundBox;

  const tab = document.createElement('button');

  tab.type = 'button';
  tab.className = 'pf-palette-size sb-presets-tab';
  tab.textContent = 'Presets';

  // a box of its own in the palette's look, so the palette's own box is left to draw its tiles
  const presets = document.createElement('div');

  presets.className = 'pf-palette-box sb-presets-box';
  presets.hidden = true;
  presets.appendChild(actions);
  foundBox.parentNode.insertBefore(presets, box.nextSibling);

  /** Shows the presets in place of the tiles, or the tiles back again. */
  function show(on: boolean): void {
    presets.hidden = !on;
    box.hidden = on;
    tab.classList.toggle('active', on);

    if (on) {
      tabBar.querySelectorAll('.pf-palette-size').forEach(function (other) {
        if (other !== tab) {
          other.classList.remove('active');
        }
      });
    }
  }

  tab.addEventListener('click', function () {
    show(true);
  });

  // a size tab lights itself through the palette's own handler, so this only has to swap the box back
  tabBar.addEventListener('click', function (event) {
    const picked = (event.target as HTMLElement).closest('.pf-palette-size');

    if (picked && picked !== tab) {
      show(false);
    }
  });

  tabBar.appendChild(tab);

  return tab;
}
