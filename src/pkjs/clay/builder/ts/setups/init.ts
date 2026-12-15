/**
 * Wiring: draw the five rows and the two role pickers, and hang the hooks Clay's manipulator and the
 * face's customClay call.
 *
 * This is the only piece that touches Clay. A component is handed nothing but its own row, so the face's
 * customClay hands it the page through `_suPage` once the page is built. Until then the rows show what
 * the library holds but cannot save or load, and nothing is written back, so a page still building can
 * never clear a wearer's setups.
 */

import { NAME_MAX, cleanName, decodeSetup, encodeSetup, nameFor } from './codec';
import { NONE, SETUP_COUNT, emptyLibrary, readLibrary, rebuildFromCodes, roleCode, writeLibrary } from './library';
import type { Library } from './library';
import { applyCurrent, pictureFor, readCurrent } from './current';
import type { Page } from './current';
import { isRound } from '../slots/watch';

/** What Clay binds initialize to. */
interface ClayContext {
  $element: HTMLElement[];
  trigger: (event: string) => void;
}

/** The store each role's code rides to the watch on, found by its own class. */
const NIGHT_STORE = 'lc-night';
const QUIET_STORE = 'lc-quiet';

export function init(this: ClayContext): void {
  const root = this.$element[0];
  const doc = root.ownerDocument || document;
  // the change is fired through the bound trigger rather than through `this`, which the nested
  // callbacks below do not carry
  const fireChange = this.trigger.bind(this);

  const hidden = root.querySelector('.su-value') as HTMLInputElement;
  const rowsEl = root.querySelector('.su-rows') as HTMLElement;
  const nightEl = root.querySelector('.su-night') as HTMLSelectElement;
  const quietEl = root.querySelector('.su-quiet') as HTMLSelectElement;
  const nightValue = root.querySelector('.su-night-value') as HTMLElement;
  const quietValue = root.querySelector('.su-quiet-value') as HTMLElement;

  let library: Library = emptyLibrary();
  let page: Page | null = null;

  /** A store on the page by its class, or null while the page has none. */
  function store(cls: string): HTMLInputElement | null {
    return doc.querySelector('.' + cls) as HTMLInputElement | null;
  }

  /** Writes a store, with a change event so Clay notices. One already holding the text is left alone. */
  function writeStore(cls: string, text: string): void {
    const input = store(cls);

    if (input && input.value !== text) {
      input.value = text;
      input.dispatchEvent(new Event('change'));
    }
  }

  /**
   * Hands the library to Clay through this component's own value, and the Night and Quiet Time codes
   * to their stores. Only a value that moved fires a change, so opening the page does not mark the
   * settings dirty on its own. Nothing goes out before the page has been handed over.
   */
  function publish(): void {
    if (!page) {
      return;
    }

    const text = writeLibrary(library);

    if (hidden.value !== text) {
      hidden.value = text;
      fireChange('change');
    }

    writeStore(NIGHT_STORE, roleCode(library, library.night));
    writeStore(QUIET_STORE, roleCode(library, library.quiet));
  }

  /** The name a row shows: the one the wearer gave it, or the one its look gives. */
  function rowName(row: number): string {
    const entry = library.setups[row];
    const setup = entry ? decodeSetup(entry.code) : null;

    return entry && setup ? entry.name || nameFor(setup) : '';
  }

  /** Shows a role picker's choice beside its name, the way Clay's own select rows do. */
  function showRole(select: HTMLSelectElement, value: HTMLElement): void {
    const chosen = select.options[select.selectedIndex];

    value.textContent = chosen ? chosen.textContent : '';
  }

  /** Fills a role picker with None and every saved row, on the row it names. */
  function fillRole(select: HTMLSelectElement, chosen: number): void {
    select.innerHTML = '';

    const none = doc.createElement('option');

    none.value = String(NONE);
    none.textContent = 'None';
    select.appendChild(none);

    library.setups.forEach(function (entry, row) {
      if (entry) {
        const option = doc.createElement('option');

        option.value = String(row);
        option.textContent = (row + 1) + '. ' + rowName(row);
        select.appendChild(option);
      }
    });

    select.value = String(chosen);
    showRole(select, select === nightEl ? nightValue : quietValue);
  }

  /** Builds one button. */
  function button(label: string, onClick: () => void, enabled: boolean): HTMLButtonElement {
    const el = doc.createElement('button');

    el.type = 'button';
    el.className = 'sb-btn';
    el.textContent = label;
    el.disabled = !enabled;
    el.addEventListener('click', onClick);
    return el;
  }

  /** Draws every row and both role pickers from the library. */
  function render(): void {
    rowsEl.innerHTML = '';

    for (let row = 0; row < SETUP_COUNT; row++) {
      const entry = library.setups[row];
      const setup = entry ? decodeSetup(entry.code) : null;
      const rowEl = doc.createElement('div');
      const pic = doc.createElement('div');
      const main = doc.createElement('div');
      const name = doc.createElement('input');
      const btns = doc.createElement('div');

      rowEl.className = 'su-row' + (setup ? '' : ' su-empty');
      pic.className = 'su-pic';

      // a background rather than an image, so an empty row shows a plain box rather than a broken picture
      const shot = setup && page ? pictureFor(page, setup) : '';

      if (shot) {
        pic.style.backgroundImage = 'url("' + shot + '")';
      }

      main.className = 'su-main';
      name.className = 'su-name';
      name.type = 'text';
      name.maxLength = NAME_MAX;
      name.disabled = !setup;
      name.value = entry ? entry.name : '';
      name.placeholder = setup ? nameFor(setup) : 'Empty';

      (function (index) {
        name.addEventListener('change', function () {
          const kept = library.setups[index];

          // only the role pickers carry the name elsewhere. redrawing the rows would swap out a button
          // the wearer is tapping as the field loses focus
          if (kept) {
            kept.name = cleanName(name.value);
            fillRole(nightEl, library.night);
            fillRole(quietEl, library.quiet);
            publish();
          }
        });
      })(row);

      btns.className = 'su-btns';
      btns.appendChild(button('Save', saveCurrent.bind(null, row), Boolean(page)));
      btns.appendChild(button('Load', load.bind(null, row), Boolean(page && setup)));
      btns.appendChild(button('Clear', clear.bind(null, row), Boolean(page && setup)));

      main.appendChild(name);
      main.appendChild(btns);
      rowEl.appendChild(pic);
      rowEl.appendChild(main);
      rowsEl.appendChild(rowEl);
    }

    fillRole(nightEl, library.night);
    fillRole(quietEl, library.quiet);
  }

  /** Keeps the look on the page in a row, over whatever the row held, keeping its name. */
  function saveCurrent(row: number): void {
    if (!page) {
      return;
    }

    const kept = library.setups[row];

    library.setups[row] = { name: kept ? kept.name : '', code: encodeSetup(readCurrent(page, root)) };
    render();
    publish();
  }

  /** Puts a row's look back on the page. */
  function load(row: number): void {
    const entry = library.setups[row];
    const setup = entry ? decodeSetup(entry.code) : null;

    if (page && setup) {
      applyCurrent(page, root, setup);
    }
  }

  /** Empties a row, and takes it off any role it held. */
  function clear(row: number): void {
    library.setups[row] = null;
    library.night = library.night === row ? NONE : library.night;
    library.quiet = library.quiet === row ? NONE : library.quiet;
    render();
    publish();
  }

  nightEl.addEventListener('change', function () {
    library.night = parseInt(nightEl.value, 10);
    showRole(nightEl, nightValue);
    publish();
  });

  quietEl.addEventListener('change', function () {
    library.quiet = parseInt(quietEl.value, 10);
    showRole(quietEl, quietValue);
    publish();
  });

  // --- the hooks ---

  interface Hooked extends HTMLElement {
    _suSet?: (value: string) => void;
    _suGet?: () => string;
    _suPage?: (clayPage: Page) => void;
  }
  const hooked = root as Hooked;

  // Clay restores the saved library through this
  hooked._suSet = function (value: string): void {
    library = readLibrary(value);
    // kept as it will be written, so a library that only needed tidying is not sent as a change
    hidden.value = writeLibrary(library);
    render();
  };

  hooked._suGet = function (): string {
    return writeLibrary(library);
  };

  // the face's customClay hands the page over once it is built, with every store in place. a library
  // lost on the phone comes back from the codes the watch still sent, before anything is written
  hooked._suPage = function (clayPage: Page): void {
    const night = store(NIGHT_STORE);
    const quiet = store(QUIET_STORE);

    const watch = clayPage.meta ? clayPage.meta.activeWatchInfo : null;

    // the rows' pictures take the shape of the watch's screen
    root.classList.toggle('su-round', isRound(watch && watch.platform ? watch.platform : ''));
    page = clayPage;
    library = rebuildFromCodes(readLibrary(hidden.value), night ? night.value : '', quiet ? quiet.value : '');
    render();
    publish();
  };

  render();
}
