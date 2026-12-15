/**
 * The Layout picker, split into the console a layout belongs to and the layout itself.
 *
 * A dropdown of every layout gets longer with each console the face adds. This shows a Console dropdown
 * instead, then a row of buttons for that console's layouts, so each list stays short. A console with
 * one layout shows no buttons.
 *
 * It saves nothing of its own. The page keeps the Layout dropdown, a plain select under
 * APPEARANCE_LAYOUT, and this row hides it once the page is built and drives it. That keeps the build's
 * count of the layout picks, which only reads plain choice rows, and keeps the saved pick exactly what
 * the dropdown saved. The page's customClay still reaches the dropdown the same way. The item names the
 * row it drives in `controls`. The console and the button come from that row's pick with its mirrored
 * bit dropped.
 *
 * Switching console keeps the layout's name where the new console has one, so Engineering stays on
 * Engineering when going from Starfleet to Klingon. Otherwise it takes the console's first layout.
 *
 * A round watch's own layouts show no button on any other. The phone keeps one set of settings for every
 * watch, so one can still be the saved pick there, and the line under the buttons then says what this watch
 * shows for it.
 *
 * The line under the buttons says what the picked layout is, one short sentence each, rather than one
 * paragraph describing every layout at once.
 *
 * IMPORTANT: initialize is serialized (via .toString()) and run inside the Clay config webview, a
 * separate JS context. It must be self-contained and must NOT reference anything from this module's
 * scope. The imports here are type-only, so they erase and never ship.
 */

import type { ClayOption } from '../../../paf/ts/clay/types';

/**
 * One layout a console offers, by the pick the watch reads, with the line shown while it is picked. A round
 * one is only offered on a round watch.
 */
export type ConsoleLayout = ClayOption & { hint?: string; round?: boolean };

/** One console and the layouts it offers, with the colour its bar takes while it is picked. */
export interface ConsoleFamily {
  label: string;
  colour?: string;
  layouts: ConsoleLayout[];
}

/** The row the picker drives, the page's own Layout dropdown. */
export interface ConsoleTarget {
  $element?: ArrayLike<HTMLElement | undefined>;
  get(): unknown;
  set?(value: unknown): void;
  on(event: string, handler: () => void): void;
}

/** The Clay row context initialize binds to. */
export interface ConsolePickerContext {
  $element: HTMLElement[];
  config: {
    label?: string;
    description?: string;
    controls?: string;
    families?: ConsoleFamily[];
  };
}

/** The Clay config instance initialize is handed as its second argument. */
export interface ConsolePickerClay {
  meta?: { activeWatchInfo?: { platform?: string } | null };
  EVENTS?: { AFTER_BUILD: string };
  on?(event: string, handler: () => void): void;
  getItemByMessageKey?(messageKey: string): ConsoleTarget | undefined;
}

export default {
  /** The component type name, matched by a Clay config item's own `type: 'consolePicker'`. */
  name: 'consolePicker',

  // the Console dropdown is a bar in the console's colour, the chosen name large with an arrow beside it
  // over an unseen native select, so it reads as the heading the layout buttons sit under. the buttons
  // and their line sit under it. Clay needs a value to hold, so the row keeps a hidden one, though with
  // no messageKey nothing saves it
  template: [
    '<div class="component component-select lcars-console">',
    '  <label class="tap-highlight lcars-console-bar">',
    '    <span class="label lcars-console-label"></span>',
    '    <span class="value"></span>',
    '    <select class="lcars-console-family"></select>',
    '  </label>',
    '  <div class="lcars-console-layouts"></div>',
    '  <input type="hidden" class="lcars-console-pick" data-manipulator-target>',
    '  <div class="description lcars-console-desc" style="display:none;"></div>',
    '</div>',
  ].join(''),

  // the buttons sit two to a row in equal columns, since four in one row cut ENGINEERING and
  // TRANSPORTER short on a phone. Clay insets a select row's label and description 12px from its edge
  // but leaves the row itself unpadded, so the buttons take the same inset to line up under the label.
  // they take the page's narrow LCARS lettering where the page carries it, and the lettering shrinks
  // with the screen
  // the lit one takes Clay's orange. the bar takes the console's colour, with black lettering and a black
  // arrow, so it stands apart from the grey buttons under it
  style: [
    '.lcars-console .lcars-console-bar { display: flex; align-items: center; justify-content: space-between; margin: 0.5rem 12px 0.6rem; padding: 0.55rem 1.1rem; background: #ff9c00; border-radius: 1.6rem; }',
    '.lcars-console .lcars-console-bar .lcars-console-label { color: #000000; font-family: LcarsAntonio, "Arial Narrow", sans-serif; font-size: 14px; letter-spacing: 0.08em; text-transform: uppercase; }',
    '.lcars-console .lcars-console-bar .value { color: #000000; font-family: LcarsAntonio, "Arial Narrow", sans-serif; font-size: clamp(18px, 5.5vw, 24px); letter-spacing: 0.04em; text-transform: uppercase; padding-right: 1.4rem; }',
    '.lcars-console .lcars-console-bar .value:after { border-top-color: #000000; }',
    '.lcars-console .lcars-console-layouts { display: grid; grid-template-columns: repeat(2, minmax(0, 1fr)); gap: 0.4rem; margin: 0.2rem 12px 0.7rem; }',
    '.lcars-console .lcars-console-layouts:empty { display: none; }',
    '.lcars-console .lcars-console-btn { width: 100%; min-width: 0; margin: 0; box-sizing: border-box; padding: 0.5rem 0.2rem; font: inherit; font-family: LcarsAntonio, "Arial Narrow", sans-serif; font-size: clamp(11px, 3.4vw, 16px); letter-spacing: 0.02em; white-space: nowrap; overflow: hidden; text-overflow: ellipsis; color: #ececec; background: #333333; border: 2px solid #5b5b5b; border-radius: 1.2rem; cursor: pointer; }',
    '.lcars-console .lcars-console-btn.lcars-console-on { color: #000000; background: #ff4700; border-color: #ff4700; }',
  ].join(''),

  manipulator: 'val',

  /**
   * Builds the Console dropdown, then once the page is built hides the Layout dropdown it drives and
   * redraws the buttons for whichever pick that dropdown holds.
   *
   * A `function` expression, never shorthand method syntax, since Clay serialises a component by
   * writing `key:` and the function's own toString.
   */
  initialize: function (this: ConsolePickerContext, _minified?: unknown, clay?: ConsolePickerClay): void {
    // eslint-disable-next-line @typescript-eslint/no-this-alias
    const self = this;
    const root = self.$element && self.$element[0];

    if (!root) {
      return;
    }

    const config = self.config || {};
    const families = config.families || [];
    const watch = clay && clay.meta ? clay.meta.activeWatchInfo : null;
    const onRound = Boolean(watch) && (watch || {}).platform === 'gabbro';
    const family = root.querySelector('.lcars-console-family') as HTMLSelectElement;
    const valueSpan = root.querySelector('.value') as HTMLElement;
    const bar = root.querySelector('.lcars-console-bar') as HTMLElement;
    const buttons = root.querySelector('.lcars-console-layouts') as HTMLElement;
    const desc = root.querySelector('.lcars-console-desc') as HTMLElement;
    let target: ConsoleTarget | undefined;
    // the console the buttons were last drawn for
    let drawnFamily = -1;

    (root.querySelector('.lcars-console-label') as HTMLElement).textContent = config.label || 'Console';

    families.forEach(function (entry, index) {
      const el = document.createElement('option');

      el.value = 'f' + index;
      el.className = 'item-select-option';
      el.textContent = entry.label;
      family.appendChild(el);
    });

    /** The pick the Layout dropdown holds with its mirrored bit dropped, which is what the buttons are keyed by. */
    function plainPick(): number {
      const value = target ? parseInt(String(target.get()), 10) || 0 : 0;

      return value - (value % 2);
    }

    /** The console holding a pick, or the first one when none does. */
    function familyOf(value: number): number {
      for (let index = 0; index < families.length; index++) {
        if (families[index].layouts.some((layout) => Number(layout.value) === value)) {
          return index;
        }
      }

      return 0;
    }

    /** Saves a pick in the Layout dropdown, which raises its change for the page and for sync below. */
    function choose(value: number): void {
      if (target && target.set) {
        target.set(value);
      }
    }

    /** Shows the console the pick belongs to, lights its layout's button, and gives its line. */
    function sync(): void {
      const value = plainPick();
      const index = familyOf(value);
      const entry = families[index];

      family.value = 'f' + index;
      valueSpan.textContent = entry ? entry.label : '';
      bar.style.backgroundColor = (entry && entry.colour) || '';

      // the picked layout's own line, or the row's description for a layout without one
      const picked = entry ? entry.layouts.filter((layout) => Number(layout.value) === value)[0] : undefined;
      const away = picked && picked.round && !onRound;
      const line = (picked && (away ? picked.label + ' is only on the Pebble Round 2. This watch shows Stardate in its place.' : picked.hint)) || config.description || '';

      desc.textContent = line;
      desc.style.display = line ? 'block' : 'none';

      // a tap within one console only moves the light. redrawing the buttons would take the tapped one
      // off the page while it holds focus, and the phone's web view then scrolls back to the top
      if (index !== drawnFamily) {
        drawnFamily = index;
        draw(entry);
      }

      Array.prototype.slice.call(buttons.children).forEach(function (button: HTMLElement) {
        const lit = Number(button.getAttribute('data-value')) === value;

        button.className = lit ? 'lcars-console-btn lcars-console-on' : 'lcars-console-btn';
        button.setAttribute('aria-pressed', lit ? 'true' : 'false');
      });
    }

    /** Draws a button for each of a console's layouts, or none for a console with one. */
    function draw(entry: ConsoleFamily | undefined): void {
      while (buttons.firstChild) {
        buttons.removeChild(buttons.firstChild);
      }

      // a console with one layout has nothing to choose between
      if (!entry || entry.layouts.length < 2) {
        return;
      }

      entry.layouts.filter((layout) => onRound || !layout.round).forEach(function (layout) {
        const button = document.createElement('button');

        button.type = 'button';
        button.className = 'lcars-console-btn';
        button.textContent = layout.label;
        button.setAttribute('data-value', String(layout.value));
        button.addEventListener('click', function () {
          if (Number(layout.value) !== plainPick()) {
            choose(Number(layout.value));
          }
        });
        buttons.appendChild(button);
      });
    }

    family.addEventListener('change', function () {
      const entry = families[parseInt(family.value.slice(1), 10) || 0];

      if (!entry || !entry.layouts.length) {
        return;
      }

      // keep the layout's name where the new console has it, such as Engineering to Klingon Engineering
      const current = families[familyOf(plainPick())];
      const was = current ? current.layouts.filter((layout) => Number(layout.value) === plainPick())[0] : undefined;
      const same = was ? entry.layouts.filter((layout) => layout.label === was.label && (onRound || !layout.round))[0] : undefined;

      choose(Number((same || entry.layouts[0]).value));
    });

    sync();

    // the Layout dropdown is only reachable once the page is built, since Clay lists the rows then
    const page = clay;
    const controls = config.controls;

    if (controls && page && page.on && page.EVENTS && page.getItemByMessageKey) {
      const getItem = page.getItemByMessageKey;

      page.on(page.EVENTS.AFTER_BUILD, function () {
        target = getItem(controls);

        if (!target) {
          return;
        }

        const row = target.$element ? target.$element[0] : undefined;

        if (row) {
          row.style.display = 'none';
        }

        // Clay raises this for a pick here, for its own restore of the saved value, and for the page
        // turning a saved mirrored pick into its plain layout
        target.on('change', sync);
        sync();
      });
    }
  },
};
