/**
 * Wiring: find the page's pieces, paint the face and the palette, and hang the hooks Clay's
 * manipulator calls.
 *
 * This is the only piece that touches Clay. Everything above it is plain functions over the panel
 * values, which is what makes them testable outside the config webview.
 *
 * The builder keeps both layouts' picks and edits the one the Layout picker holds. The face's page
 * code hands it the layout through the `_sbLayout` hook once the page is built and on every change,
 * so switching the picker redraws the grid without touching the other layout's picks.
 * A Klingon or Romulan layout also switches the panel pictures to that culture's set, so the grid and
 * the palette show the panels in the shapes its frame draws them in.
 */

import { ID_EMPTY, LAYOUT_KLINGON_TRANSPORTER, LAYOUT_TACTICAL, LAYOUT_STARDATE, LAYOUT_TRANSPORTER, LIST_LAYOUTS, UNIQUE_IDS, areaOf, cellCount, colOf, cultureOf, fitsGrid, gridFor, layoutOfPick, owners, panelsOf, railRightOfPick, rowOf, shapeOf, spanOf } from './geometry';
import type { Culture, Grid } from './geometry';
import { formatId, moveUnique, readList, readSlots, sanitize, writeList, writeStores } from './codec';
import { presetFor } from './presets';
import { hasHeartSensor, isRound, needsHeartSensor, standInFor } from './watch';
import { PALETTE_GROUPS, PALETTE_SIZES, sizeKeyOf, warningName } from './panels';
import { buildReadoutList, fillVisual, readoutById, thumbFor } from './visuals';
import type { Readout } from './visuals';
import type { ThumbSets, Thumbs } from '../../../../../../paf/ts/clay/builder/ts/types';
import { withSet } from '../../../../../../paf/ts/clay/builder/ts/shared/thumbs';
import { createPalette } from '../../../../../../paf/ts/clay/builder/ts/shared/palette';
import type { PaletteModule } from '../../../../../../paf/ts/clay/builder/ts/shared/palette';
import { createPluginWarnings } from '../../../../../../paf/ts/clay/builder/ts/shared/plugin-warnings';
import type { PluginKind } from '../../../../../../paf/ts/clay/builder/ts/shared/plugin-warnings';
import { installDrag } from './drag';
import { addPresetsTab } from './presets-tab';

/** What Clay binds initialize to. */
interface ClayContext {
  $element: HTMLElement[];
  config?: { moduleOptions?: unknown[]; moduleThumbnails?: Thumbs; moduleThumbnailSets?: ThumbSets };
  trigger: (event: string) => void;
}

/** A readout as the palette lists it, under the one size its shape comes in. */
type PaletteReadout = Readout & PaletteModule;

export function init(this: ClayContext): void {
  const root = this.$element[0];
  const cfg = this.config || {};
  // the change is fired through the bound trigger rather than through `this`
  // the nested callbacks below do not carry it
  const fireChange = this.trigger.bind(this);

  const READOUTS: Readout[] = buildReadoutList((cfg.moduleOptions || []) as never[]);
  const THUMBS: Thumbs = cfg.moduleThumbnails || {};
  // the pictures in the shapes of the picked layout's frame, Starfleet's until a Klingon or Romulan
  // layout is picked. a culture's set only holds the panels it draws differently
  let culture: Culture = null;
  let thumbs: Thumbs = THUMBS;

  const hidden = root.querySelector('.sb-value') as HTMLInputElement;
  const faceEl = root.querySelector('.sb-face') as HTMLElement;
  const slotsEl = root.querySelector('.sb-slots') as HTMLElement;

  // the panel boxes of the layout on show. the drag reads this same array, so a layout switch
  // refills it in place rather than handing out a new one
  const slotEls: HTMLElement[] = [];

  // what the page wants told after each draw, once it has asked
  let onDraw: ((ids: number[]) => void) | null = null;

  // whether the watch has a heart rate sensor, taken to be there until the page says which watch it is
  let heartSensor = true;

  let layout = LAYOUT_STARDATE;
  // each layout's picks, kept apart so editing one never touches the other
  const picks: Record<number, number[]> = {};

  picks[LAYOUT_STARDATE] = readSlots(root, hidden.value);
  LIST_LAYOUTS.forEach(function (list) {
    picks[list] = readList(root, list);
  });

  function grid(): Grid {
    return gridFor(layout);
  }

  function current(): number[] {
    return picks[layout];
  }

  /**
   * The sketch's row for a cell. Between two areas sits a thin row standing in for the frame's
   * strips, so each area starts a row further down than the last one ended.
   */
  function sketchRow(slot: number): number {
    return areaOf(slot, grid()) * (grid().rows + 1) + rowOf(slot, grid()) + 1;
  }

  /** A pick as this watch shows it. The picks themselves are never changed for it. */
  function shownFor(id: number): number {
    return heartSensor ? id : standInFor(id);
  }

  /** Builds one box a cell for the layout on show, in cell order. */
  function buildSlots(): void {
    const rows: string[] = [];

    for (let area = 0; area < grid().areas; area++) {
      if (area > 0) {
        rows.push('var(--sb-strip-h)');
      }

      for (let row = 0; row < grid().rows; row++) {
        rows.push('var(--sb-slot-h)');
      }
    }

    slotsEl.innerHTML = '';
    slotEls.length = 0;
    slotsEl.style.gridTemplateRows = rows.join(' ');
    slotsEl.style.gridTemplateColumns = 'repeat(' + grid().cols + ', minmax(0, var(--sb-slot-w)))';
    faceEl.classList.toggle('sb-tactical', layout === LAYOUT_TACTICAL);
    // Klingon Transporter has a gauge down each side, so the builder shows it with Transporter's two rails
    faceEl.classList.toggle('sb-transporter', layout === LAYOUT_TRANSPORTER || layout === LAYOUT_KLINGON_TRANSPORTER);

    for (let slot = 0; slot < cellCount(grid()); slot++) {
      const el = root.ownerDocument.createElement('div');

      el.className = 'sb-slot';
      el.dataset.slot = String(slot);

      (function (index) {
        el.addEventListener('pointerdown', function (event) {
          drag.fromSlot(index, event as PointerEvent);
        });
      })(slot);

      slotsEl.appendChild(el);
      slotEls.push(el);
    }
  }

  /**
   * Paint the panels and push the values back out.
   *
   * A big readout's box grows over the cells it fills, and the boxes it covers go away, so the
   * sketch has one box per readout the way the watch draws it.
   *
   */
  function render(): void {
    const slots = current().map(shownFor);
    const owner = owners(slots, grid());
    const placed: number[] = [];

    for (let slot = 0; slot < slotEls.length; slot++) {
      const el = slotEls[slot];
      const covered = owner[slot] >= 0 && owner[slot] !== slot;
      const span = spanOf(shapeOf(slots[slot]));
      const readout = slots[slot] === ID_EMPTY ? null : readoutById(READOUTS, slots[slot]);

      el.style.display = covered ? 'none' : '';
      el.style.gridArea = sketchRow(slot) + ' / ' + (colOf(slot, grid()) + 1) + ' / span ' + span.rows + ' / span ' + span.cols;
      fillVisual(el, readout, thumbs);
      el.classList.toggle('filled', Boolean(readout));

      if (readout) {
        placed.push(readout.value);
      }
    }

    // the clock and the date dim on a layout that keeps them in their own places, and so does a panel
    // too big for the layout's grid, since neither can go there
    const unfit = READOUTS.map(function (readout) {
      return readout.value;
    }).filter(function (value) {
      return !fitsGrid(value, grid());
    });

    palette.markPlaced((grid().placesClock ? placed : placed.concat(UNIQUE_IDS)).concat(unfit));
    warnings.update(placed.map(function (value) {
      const readout = readoutById(READOUTS, value);

      return readout ? warningName(readout.label) : '';
    }));
    publish();

    if (onDraw) {
      onDraw(current());
    }
  }

  /**
   * Hand the values to Clay: the Stardate layout's upper left through this component's own value
   * and the rest through their stores, and each list layout's picks through its one store. All of
   * them go out on every render whichever layout is on show, and only a value that moved fires a change, so opening
   * the page does not mark the settings dirty on its own.
   */
  function publish(): void {
    const own = formatId(picks[LAYOUT_STARDATE][0]);

    if (hidden.value !== own) {
      hidden.value = own;
      fireChange('change');
    }

    writeStores(root, picks[LAYOUT_STARDATE]);
    LIST_LAYOUTS.forEach(function (list) {
      writeList(root, list, picks[list]);
    });
  }

  /** Takes new picks for the layout on show. A clock or date dropped somewhere moves there. */
  function setSlots(next: number[]): void {
    picks[layout] = sanitize(moveUnique(current(), next), grid());
    render();
  }

  const drag = installDrag({
    root: root,
    readouts: READOUTS,
    getThumbs: function () {
      return thumbs;
    },
    slotEls: slotEls,
    shownFor: shownFor,
    getGrid: grid,
    getSlots: current,
    setSlots: setSlots,
  });

  // --- the palette and the warnings under the face ---

  const MODULES: PaletteReadout[] = READOUTS.map(function (readout) {
    return Object.assign({}, readout, { sizes: [sizeKeyOf(shapeOf(readout.value))] });
  });

  const palette = createPalette({
    container: root.querySelector('.sb-palette') as HTMLElement,
    modules: MODULES,
    groups: PALETTE_GROUPS,
    sizes: PALETTE_SIZES.map(function (size) {
      return { key: size.key, wide: size.wide };
    }),
    thumbFor: function (value) {
      return thumbFor(thumbs, readoutById(READOUTS, value));
    },
    onPick: function (module, size, event) {
      drag.fromPalette(module.value, event);
    },
  });

  // the presets and Clear All go behind a tab of their own after the size tabs
  addPresetsTab(root.querySelector('.sb-palette') as HTMLElement, root.querySelector('.sb-actions') as HTMLElement);

  const panelKinds: Partial<Record<string, PluginKind>> = {};

  READOUTS.forEach(function (readout) {
    if (readout.plugin) {
      panelKinds[warningName(readout.label)] = readout.plugin;
    }
  });

  const warnings = createPluginWarnings({
    root: root,
    after: root.querySelector('.sb-face-wrap') as HTMLElement,
    panelKinds: panelKinds,
  });

  /** Puts a layout on show: its grid and its picks. */
  const presetBtns = root.querySelectorAll('.sb-preset');

  function showLayout(next: number): void {
    layout = next;

    // a layout shows only the preset buttons it has an arrangement for, so the Stardate layout's
    // short face keeps just Default and Clear All
    for (let i = 0; i < presetBtns.length; i++) {
      const btn = presetBtns[i] as HTMLElement;

      btn.style.display = presetFor(layout, btn.getAttribute('data-preset') || '') ? '' : 'none';
    }

    buildSlots();
    render();
  }

  // --- actions ---

  for (let i = 0; i < presetBtns.length; i++) {
    presetBtns[i].addEventListener('click', function (event) {
      const id = (event.currentTarget as HTMLElement).getAttribute('data-preset') || '';
      const preset = presetFor(layout, id);

      if (preset) {
        setSlots(preset);
      }
    });
  }

  const clear = root.querySelector('.sb-btn-clear');

  if (clear) {
    clear.addEventListener('click', function () {
      const empty: number[] = [];

      while (empty.length < cellCount(grid())) {
        empty.push(ID_EMPTY);
      }

      setSlots(empty);
    });
  }

  // --- the hooks ---
  // the manipulator speaks the Stardate layout's upper-left slot only, which is this component's
  // message key. the other three and Tactical's list are stores it knows nothing about, so they
  // get read and written around it

  interface Hooked extends HTMLElement {
    _sbSet?: (value: string) => void;
    _sbGet?: () => string;
    _sbLayout?: (value: string) => void;
    _sbPlatform?: (platform: string) => void;
    _sbReload?: () => void;
    _sbOnDraw?: (handler: (ids: number[]) => void) => void;
  }
  const hooked = root as Hooked;

  hooked._sbSet = function (value: string): void {
    picks[LAYOUT_STARDATE] = readSlots(root, value);
    render();
  };

  hooked._sbGet = function (): string {
    return formatId(picks[LAYOUT_STARDATE][0]);
  };

  // the face's page code calls this with the watch the page was opened from. one with no heart rate
  // sensor loses those panels from the palette, which draws from this same list
  hooked._sbPlatform = function (platform: string): void {
    faceEl.classList.toggle('sb-round', isRound(platform));
    heartSensor = hasHeartSensor(platform);

    if (heartSensor) {
      return;
    }

    for (let index = MODULES.length - 1; index >= 0; index--) {
      if (needsHeartSensor(MODULES[index].value)) {
        MODULES.splice(index, 1);
      }
    }

    palette.redraw();
    render();
  };

  // the face's page code calls this with the Layout picker's value, which Clay hands over as text. a
  // mirrored pick draws the same panels as its layout, with the sketch's rail down the right
  hooked._sbLayout = function (value: string): void {
    const pick = parseInt(value, 10) || 0;
    const next = panelsOf(layoutOfPick(pick));

    faceEl.classList.toggle('sb-mirror', railRightOfPick(pick));

    const nextCulture = cultureOf(layoutOfPick(pick));
    const cultureMoved = nextCulture !== culture;

    if (cultureMoved) {
      culture = nextCulture;
      thumbs = withSet(THUMBS, cfg.moduleThumbnailSets, culture);
      palette.redraw();
    }

    if (next !== layout) {
      showLayout(next);
    } else if (cultureMoved) {
      render();
    }
  };

  /** Every layout's picks, read again from the page. */
  function readAll(): Record<number, number[]> {
    const all: Record<number, number[]> = {};

    all[LAYOUT_STARDATE] = readSlots(root, hidden.value);
    LIST_LAYOUTS.forEach(function (list) {
      all[list] = readList(root, list);
    });
    return all;
  }

  // the saved setups write the stores behind the builder's back when one is loaded, so it reads every
  // layout's picks again and redraws
  hooked._sbReload = function (): void {
    const all = readAll();

    Object.keys(all).forEach(function (key) {
      picks[Number(key)] = all[Number(key)];
    });
    render();
  };

  // the face's page code hands over a function here to hear the picks of the layout on show, now and after
  // every draw, so it can hide the settings that only matter to a panel that is not placed
  hooked._sbOnDraw = function (handler: (ids: number[]) => void): void {
    onDraw = handler;
    handler(current());
  };

  showLayout(LAYOUT_STARDATE);

  // the stores may be built after this component and then the reads above saw nothing. pick them up
  // once the page has finished. the mosaic builder keeps the same safety net
  setTimeout(function () {
    const late = readAll();
    const moved = function (layoutId: number): boolean {
      return late[layoutId].some(function (id, slot) { return id !== picks[layoutId][slot]; });
    };

    const layouts = [LAYOUT_STARDATE].concat(LIST_LAYOUTS);

    if (layouts.some(moved)) {
      layouts.forEach(function (layoutId) {
        picks[layoutId] = late[layoutId];
      });
      render();
    }
  }, 0);
}
