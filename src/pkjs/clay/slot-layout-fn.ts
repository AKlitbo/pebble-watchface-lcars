/**
 * Tells the slot builder which layout the Layout picker holds, so it draws that layout's grid and
 * edits that layout's picks, and keeps each layout's Mirrored switch in step with it.
 *
 * Clay hands a component nothing but its own row, so the builder cannot read the picker itself. This
 * is the face's customClay, which Clay runs with the whole page as `this`. Once the page is built it
 * reads `APPEARANCE_LAYOUT` and the picked layout's Mirrored switch, and hands the builder the pick the
 * watch reads, the layout times two plus one when mirrored. It does that again whenever either changes.
 *
 * The picker saves the plain layouts. An odd pick reads on the watch as that layout mirrored, so one
 * found as the page opens is turned into its plain layout with that layout's Mirrored switch on, and
 * the picker's odd options come off the list.
 *
 * The Klingon layouts' first theme is Klingon, which the watch keeps at Klingon Replica's number. So
 * while one is picked, the theme pickers call that option Klingon and list it first, and switching to
 * one picks it. Klingon Replica has no frame of its own there, so it never shows by that name.
 *
 * Clay serializes this and runs it again inside the config webview, so it reaches nothing outside
 * itself: no imports and no module-scope constants. The message keys are written out here.
 */

/** The builder's element, with the hook it takes the layout through. */
type HookedElement = HTMLElement & { _sbLayout?: (layout: string) => void };

/** The bits of a Clay row this reaches. */
interface ClayRow {
  $element: ArrayLike<HookedElement | undefined>;
  get(): unknown;
  set?(value: unknown): void;
  on(event: string, handler: () => void): void;
}

/** The bits of the Clay config page this reaches. */
interface ClayPage {
  EVENTS: { AFTER_BUILD: string };
  on(event: string, handler: () => void): void;
  getItemByMessageKey(messageKey: string): ClayRow | undefined;
}

/**
 * Turns an odd pick into its layout's Mirrored switch once the page is built, then hands the picked
 * layout to the slot builder, and again on every change. A page missing the picker is left as it is.
 */
export default function slotLayout(this: ClayPage): void {
  this.on(this.EVENTS.AFTER_BUILD, () => {
    const picker = this.getItemByMessageKey('APPEARANCE_LAYOUT');

    if (!picker) {
      return;
    }

    // each layout's Mirrored switch, by the layout's number. the Transporters have a gauge down each
    // side and no switch, Klingon Engineering shares Engineering's, and Klingon Stardate shares Stardate's
    const stardate = this.getItemByMessageKey('APPEARANCE_MIRROR_STARDATE');
    const engineering = this.getItemByMessageKey('APPEARANCE_MIRROR_ENGINEERING');
    const switches = [
      stardate,
      this.getItemByMessageKey('APPEARANCE_MIRROR_TACTICAL'),
      engineering,
      undefined,
      undefined,
      engineering,
      stardate,
    ];

    const saved = parseInt(String(picker.get()), 10) || 0;
    const savedSwitch = switches[Math.floor(saved / 2)];

    if (saved % 2 === 1 && picker.set) {
      picker.set(saved - 1);

      if (savedSwitch && savedSwitch.set) {
        savedSwitch.set(true);
      }
    }

    // the mirrored picks are only listed so a saved one could be read above. off the list they go, so
    // the picker offers the plain layouts and the switches do the mirroring
    const row = picker.$element ? picker.$element[0] : undefined;
    const options = row && row.querySelectorAll ? row.querySelectorAll('option') : [];

    Array.prototype.slice.call(options).forEach((option: HTMLOptionElement) => {
      if ((parseInt(option.value, 10) || 0) % 2 === 1 && option.parentNode) {
        option.parentNode.removeChild(option);
      }
    });

    // the theme pickers relabel Klingon Replica as Klingon and lead with it while a Klingon layout is
    // picked, then put it back. the Klingon layouts are 8, 10, and 12, and the watch keeps the Klingon
    // theme at 12
    const themePickers = ['APPEARANCE_THEME', 'APPEARANCE_NIGHT_THEME', 'APPEARANCE_QUIET_THEME']
      .map((key) => this.getItemByMessageKey(key));
    const klingonPicked = (): boolean => {
      const layout = Math.floor((parseInt(String(picker.get()), 10) || 0) / 2);

      return layout >= 4 && layout <= 6;
    };

    const relabel = (): void => {
      const klingon = klingonPicked();

      themePickers.forEach((item) => {
        const el = item && item.$element ? item.$element[0] : undefined;
        const select = el && el.querySelector ? el.querySelector('select') : null;
        const option = select ? select.querySelector('option[value="12"]') : null;
        const borg = select ? select.querySelector('option[value="11"]') : null;

        if (!select || !option) {
          return;
        }

        option.textContent = klingon ? 'Klingon' : 'Klingon Replica';

        if (klingon) {
          select.insertBefore(option, select.firstChild);
        } else if (borg && borg.nextSibling !== option) {
          select.insertBefore(option, borg.nextSibling);
        }

        // a picker shows its value as the option's name, copied when the value changes, so a rename
        // has to tell it, or it keeps showing the old one
        select.dispatchEvent(new Event('change'));
      });
    };

    let wasKlingon = klingonPicked();
    // the theme picked before switching to a Klingon layout, put back on switching away again
    let themeBefore: unknown;

    picker.on('change', () => {
      const theme = themePickers[0];
      const klingon = klingonPicked();

      // the rename goes first, so a theme set below shows under its new name
      relabel();

      if (theme && theme.set && klingon && !wasKlingon) {
        // switching to a Klingon layout starts it on the Klingon theme, its own first one
        themeBefore = theme.get();
        theme.set(12);
      } else if (theme && theme.set && !klingon && wasKlingon && String(theme.get()) === '12') {
        // switching away puts back the theme from before, or Classic when the page opened on a Klingon
        // layout. a theme picked while on one stays
        theme.set(themeBefore === undefined ? 0 : themeBefore);
      }

      wasKlingon = klingon;
    });
    relabel();

    // the rest only matters with the builder on the page to tell
    const builder = this.getItemByMessageKey('APPEARANCE_SLOT_LEFT_TOP');
    const host = builder && builder.$element ? builder.$element[0] : undefined;

    if (!host || typeof host._sbLayout !== 'function') {
      return;
    }

    const push = (): void => {
      const layout = Math.floor((parseInt(String(picker.get()), 10) || 0) / 2);
      const mirror = switches[layout];
      const mirrored = Boolean(mirror) && String(mirror ? mirror.get() : '') === 'true';

      if (typeof host._sbLayout === 'function') {
        host._sbLayout(String(layout * 2 + (mirrored ? 1 : 0)));
      }
    };

    picker.on('change', push);
    [switches[0], switches[1], engineering].forEach((mirror) => {
      if (mirror) {
        mirror.on('change', push);
      }
    });
    push();
  });
}
