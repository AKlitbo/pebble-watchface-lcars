/**
 * The Frame Theme picker as a grid of small watch shots, one per theme, tapped to choose.
 *
 * Fifteen themes in a dropdown means reading names to find a look. This lays every theme out as a
 * tile with its picture and name, and lights the chosen one. The shots come from the same file the
 * framework's themePreview takes, nested by the Layout pick through previewsByKey, so each tile shows
 * the picked layout in that theme.
 *
 * The choice saves through a hidden select wired to Clay's built-in "val" manipulator, so
 * APPEARANCE_THEME saves the way the dropdown did and the page's customClay still reaches it. The tiles
 * are drawn from that select's own options, in their order and with their names. So when customClay
 * renames an option and moves it to the front, which it does for the Klingon theme, the tiles follow
 * once it raises the select's change.
 *
 * The line under the tiles is the picked theme's own, looked up by the name its tile shows, so a theme
 * renamed on one layout can say something of its own there. The row's description stands in for a
 * theme with no line.
 *
 * IMPORTANT: initialize is serialized (via .toString()) and run inside the Clay config webview, a
 * separate JS context. It must be self-contained and must NOT reference anything from this module's
 * scope. The imports here are type-only, so they erase and never ship.
 */

import type { ClayOption, ThemePreviewPictures } from '../../../paf/ts/clay/types';

/** A sibling control the gallery reads through previewsByKey and watches for a change. */
export interface ThemeGallerySibling {
  get(): unknown;
  on(event: string, handler: () => void): void;
}

/** The Clay row context initialize binds to. */
export interface ThemeGalleryContext {
  $element: HTMLElement[];
  config: {
    label?: string;
    description?: string;
    options?: ClayOption[];
    previews?: Record<string, Record<string, ThemePreviewPictures>>;
    previewsByKey?: string;
    hints?: Record<string, string>;
  };
  on(event: string, handler: () => void): void;
}

/** The Clay config instance initialize is handed as its second argument. */
export interface ThemeGalleryClay {
  meta?: { activeWatchInfo?: { platform?: string } };
  EVENTS?: { AFTER_BUILD: string };
  on?(event: string, handler: () => void): void;
  getItemByMessageKey?(messageKey: string): ThemeGallerySibling | undefined;
}

export default {
  /**
   * The framework's theme picker's own name, so a row of `type: 'themePreview'` draws this instead.
   * The build counts a theme row's choices only for the types it knows, and the watch keeps a saved
   * theme in range by that count, so the row keeps the framework's type and this takes its place. A
   * face's components register after the framework's, and Clay keeps the last one under a name.
   */
  name: 'themePreview',

  template: [
    '<div class="component lcars-gallery">',
    '  <span class="label lcars-gallery-label"></span>',
    '  <div class="lcars-gallery-grid" role="radiogroup"></div>',
    '  <select class="lcars-gallery-pick" data-manipulator-target style="display:none;"></select>',
    '  <div class="description lcars-gallery-desc" style="display:none;"></div>',
    '</div>',
  ].join(''),

  // three tiles a row on a phone. a tile shrinks to its column rather than stretching to the shot's own
  // width, and the shot is shrunk to fit, so it is smoothed rather than left pixelated. the chosen tile
  // takes Clay's orange round it
  style: [
    '.lcars-gallery { display: block; }',
    '.lcars-gallery .lcars-gallery-label { display: block; padding-bottom: 0.5rem; }',
    '.lcars-gallery .lcars-gallery-grid { display: grid; grid-template-columns: repeat(auto-fill, minmax(5.6rem, 1fr)); gap: 0.6rem; margin-bottom: 0.4rem; }',
    '.lcars-gallery .lcars-gallery-tile { display: flex; flex-direction: column; align-items: stretch; gap: 0.35rem; padding: 0.3rem; font: inherit; color: #ececec; background: #2f2f2f; border: 2px solid #484848; border-radius: 0.4rem; cursor: pointer; text-align: center; min-width: 0; overflow: hidden; }',
    '.lcars-gallery .lcars-gallery-tile.lcars-gallery-on { border-color: #ff4700; background: #414141; }',
    '.lcars-gallery .lcars-gallery-img { display: block; width: 100%; max-width: 100%; min-width: 0; height: auto; aspect-ratio: 200 / 228; background: #000000; border-radius: 0.2rem; }',
    '.lcars-gallery .lcars-gallery-img.lcars-gallery-round { aspect-ratio: 1; border-radius: 50%; }',
    '.lcars-gallery .lcars-gallery-name { font-size: 0.75em; line-height: 1.25; overflow-wrap: anywhere; }',
  ].join(''),

  manipulator: 'val',

  /**
   * Builds the hidden select, then draws a tile per option and keeps them in step with the chosen
   * theme and the sibling's pick.
   *
   * A `function` expression, never shorthand method syntax, since Clay serialises a component by
   * writing `key:` and the function's own toString.
   */
  initialize: function (this: ThemeGalleryContext, _minified?: unknown, clay?: ThemeGalleryClay): void {
    // eslint-disable-next-line @typescript-eslint/no-this-alias
    const self = this;
    const root = self.$element && self.$element[0];

    if (!root) {
      return;
    }

    const watchInfo = clay && clay.meta ? clay.meta.activeWatchInfo : undefined;
    const platform = watchInfo && watchInfo.platform ? watchInfo.platform : '';
    const config = self.config || {};
    const previews = config.previews || {};
    const previewsByKey = config.previewsByKey;
    let sibling: ThemeGallerySibling | undefined;
    const pick = root.querySelector('.lcars-gallery-pick') as HTMLSelectElement;
    const grid = root.querySelector('.lcars-gallery-grid') as HTMLElement;

    (root.querySelector('.lcars-gallery-label') as HTMLElement).textContent = config.label || 'Theme';

    const hints = config.hints || {};
    const desc = root.querySelector('.lcars-gallery-desc') as HTMLElement;

    (config.options || []).forEach(function (option) {
      const el = document.createElement('option');

      el.value = String(option.value);
      el.textContent = option.label;
      pick.appendChild(el);
    });

    /** The shots for each theme under the sibling's pick. A mirrored pick has none of its own, so it
     * falls back to the plain layout's. */
    function themeMap(): Record<string, ThemePreviewPictures> {
      if (!previewsByKey) {
        return previews as unknown as Record<string, ThemePreviewPictures>;
      }

      if (!sibling) {
        return {};
      }

      const picked = parseInt(String(sibling.get()), 10) || 0;
      // a watch that is not round shows its style's Stardate for an Orbit pick, so its shots are Stardate's
      const stands: Record<number, number> = { 24: 0, 26: 12, 28: 18 };
      const value = platform === 'gabbro' || !(picked in stands) ? picked : stands[picked];
      const nested = previews[String(value)] || previews[String(value - (value % 2))];

      return nested && typeof nested === 'object' ? nested : {};
    }

    /** The first shot a theme has for this watch, or for any watch the map does carry. */
    function firstShot(entry: ThemePreviewPictures | undefined): string {
      let pictures: unknown = [];

      if (Array.isArray(entry)) {
        pictures = entry;
      } else if (entry && typeof entry === 'object') {
        const names = Object.keys(entry);

        pictures = entry[platform] && entry[platform].length ? entry[platform] : names.length ? entry[names[0]] : [];
      }

      const shot = Array.isArray(pictures) ? pictures[0] : undefined;

      // only a data url the generator wrote. anything else is left off rather than drawn broken
      return typeof shot === 'string' && shot.indexOf('data:image/') === 0 ? shot : '';
    }

    /** Draws a tile for each option, in the select's order and under its current name. */
    // what the tiles were last drawn from: each option's value and name, and the sibling's pick
    let drawn = '';

    /** Lights the chosen tile and gives its line, and redraws the tiles only when what they show changed. */
    function sync(): void {
      const map = themeMap();
      const chosen = pick.options[pick.selectedIndex];
      const line = (chosen && hints[chosen.textContent || '']) || config.description || '';
      const options: HTMLOptionElement[] = Array.prototype.slice.call(pick.options);
      const wanted = (sibling ? String(sibling.get()) : '') + '|' + options.map((option) => option.value + '=' + option.textContent).join(',');

      desc.textContent = line;
      desc.style.display = line ? 'block' : 'none';

      // a tap only moves the light. redrawing every tile would take the tapped one off the page
      // while it holds focus, and the phone's web view then scrolls back to the top
      if (wanted !== drawn) {
        drawn = wanted;
        draw(map, options);
      }

      Array.prototype.slice.call(grid.children).forEach(function (tile: HTMLElement) {
        const lit = tile.getAttribute('data-value') === pick.value;

        tile.className = lit ? 'lcars-gallery-tile lcars-gallery-on' : 'lcars-gallery-tile';
        tile.setAttribute('aria-checked', lit ? 'true' : 'false');
      });
    }

    /** Draws a tile for each option, in the select's order and under its current name, all at once. */
    function draw(map: Record<string, ThemePreviewPictures>, options: HTMLOptionElement[]): void {
      const tiles = document.createDocumentFragment();

      options.forEach(function (option) {
        const tile = document.createElement('button');
        const shot = firstShot(map[option.value]);

        tile.type = 'button';
        tile.className = 'lcars-gallery-tile';
        tile.setAttribute('role', 'radio');
        tile.setAttribute('data-value', option.value);

        if (shot) {
          const img = document.createElement('img');

          // a round watch's shot is a square with the corners outside its screen
          img.className = platform === 'gabbro' ? 'lcars-gallery-img lcars-gallery-round' : 'lcars-gallery-img';
          img.alt = '';
          img.src = shot;
          tile.appendChild(img);
        }

        const name = document.createElement('span');

        name.className = 'lcars-gallery-name';
        name.textContent = option.textContent || '';
        tile.appendChild(name);

        tile.addEventListener('click', function () {
          if (pick.value !== option.value) {
            pick.value = option.value;
            pick.dispatchEvent(new Event('change'));
          }
        });
        tiles.appendChild(tile);
      });

      // the old tiles go and the new ones land in the same moment, so the page never shrinks between
      while (grid.firstChild) {
        grid.removeChild(grid.firstChild);
      }

      grid.appendChild(tiles);
    }

    sync();

    // Clay raises this for a tap here, for its own restore of the saved value, and for a rename that
    // customClay announces with the select's change
    self.on('change', sync);

    // the sibling is only reachable once the page is built, since Clay lists the controls then
    const page = clay;

    if (previewsByKey && page && page.on && page.EVENTS && page.getItemByMessageKey) {
      const getItem = page.getItemByMessageKey;

      page.on(page.EVENTS.AFTER_BUILD, function () {
        sibling = getItem(previewsByKey);

        if (sibling) {
          sibling.on('change', sync);
        }

        sync();
      });
    }
  },
};
