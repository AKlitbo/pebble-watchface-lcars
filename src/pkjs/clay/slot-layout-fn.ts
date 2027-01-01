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
 * The builder is also told which watch the page was opened from, so it can leave out the panels that
 * watch has no sensor for.
 *
 * The Klingon layouts' first theme is Klingon, which the watch keeps at Klingon Replica's number, and
 * the Romulan layouts' is Romulan, kept at Romulan Replica's. So while one is picked, the theme picker
 * calls that option by the console's name and lists it first, and switching to one picks it. Neither
 * replica has a frame of its own there, so it never shows by that name. On a Romulan layout Klingon
 * Replica's frame is drawn in the Klingon colours, so it is called Klingon in its own place.
 *
 * The heart rate variability settings only show while an HRV panel is on the layout picked or in the Night
 * or Quiet Time setup, which are the looks the watch samples for. They stay hidden on a watch with no
 * heart rate sensor.
 *
 * Clay serializes this and runs it again inside the config webview, so it reaches nothing outside
 * itself: no imports and no module-scope constants. The message keys are written out here.
 */

/** The builder's element, with the hook it takes the layout through. */
type HookedElement = HTMLElement & { _sbLayout?: (layout: string) => void; _sbPlatform?: (platform: string) => void; _sbOnDraw?: (handler: (ids: number[]) => void) => void; _suPage?: (page: ClayPage) => void };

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
  meta?: { activeWatchInfo?: { platform?: string } | null };
  on(event: string, handler: () => void): void;
  getItemByMessageKey(messageKey: string): ClayRow | undefined;
  getItemById?(id: string): ClayRow | undefined;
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
    // side and Orbit a ring all the way round, so they have no switch, and the Klingon and Romulan Stardate, Engineering, and Tactical layouts share
    // the switches of Stardate, Engineering, and Tactical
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
      undefined,
      engineering,
      stardate,
      this.getItemByMessageKey('APPEARANCE_MIRROR_TACTICAL'),
      this.getItemByMessageKey('APPEARANCE_MIRROR_TACTICAL'),
      undefined,
      undefined,
      undefined,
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

    // the theme picker relabels a console's own theme by its name and leads with it while one of its
    // layouts is picked, then puts it back. the Klingon layouts are 8, 10, 12, 20, and 26, and the watch
    // keeps the Klingon theme at 12. the Romulan layouts are 14, 16, 18, 22, and 28, and it keeps the Romulan
    // theme at 14
    const themePickers = ['APPEARANCE_THEME']
      .map((key) => this.getItemByMessageKey(key));
    const ownTheme = (): number | null => {
      const layout = Math.floor((parseInt(String(picker.get()), 10) || 0) / 2);

      // Klingon and Romulan Tactical are layouts 10 and 11, after the other culture layouts, and their
      // Orbits are 13 and 14
      if ((layout >= 4 && layout <= 6) || layout === 10 || layout === 13) {
        return 12;
      }

      return (layout >= 7 && layout <= 9) || layout === 11 || layout === 14 ? 14 : null;
    };

    const relabel = (): void => {
      const own = ownTheme();

      themePickers.forEach((item) => {
        const el = item && item.$element ? item.$element[0] : undefined;
        const select = el && el.querySelector ? el.querySelector('select') : null;
        const klingon = select ? select.querySelector('option[value="12"]') : null;
        const romulan = select ? select.querySelector('option[value="14"]') : null;
        const borg = select ? select.querySelector('option[value="11"]') : null;
        const cardassian = select ? select.querySelector('option[value="13"]') : null;

        if (!select || !klingon || !romulan) {
          return;
        }

        // both go back to their names and places first, then the console's own leads under its name
        klingon.textContent = own === null ? 'Klingon Replica' : 'Klingon';
        romulan.textContent = own === 14 ? 'Romulan' : 'Romulan Replica';

        if (borg && borg.nextSibling !== klingon) {
          select.insertBefore(klingon, borg.nextSibling);
        }

        if (cardassian && cardassian.nextSibling !== romulan) {
          select.insertBefore(romulan, cardassian.nextSibling);
        }

        if (own !== null) {
          select.insertBefore(own === 12 ? klingon : romulan, select.firstChild);
        }

        // a picker shows its value as the option's name, copied when the value changes, so a rename
        // has to tell it, or it keeps showing the old one
        select.dispatchEvent(new Event('change'));
      });
    };

    let wasOwn = ownTheme();
    // the theme picked before switching to a Klingon or Romulan layout, put back on switching away again
    let themeBefore: unknown;

    picker.on('change', () => {
      const theme = themePickers[0];
      const own = ownTheme();

      // the rename goes first, so a theme set below shows under its new name
      relabel();

      if (theme && theme.set && own !== null && wasOwn === null) {
        // switching to a Klingon or Romulan layout starts it on the console's own theme
        themeBefore = theme.get();
        theme.set(own);
      } else if (theme && theme.set && own !== null && own !== wasOwn && String(theme.get()) === String(wasOwn)) {
        // going between the two consoles swaps one's own theme for the other's. a theme the wearer
        // picked stays
        theme.set(own);
      } else if (theme && theme.set && own === null && wasOwn !== null && String(theme.get()) === String(wasOwn)) {
        // switching away puts back the theme from before, or Classic when the page opened on one of
        // these layouts. a theme picked while on one stays
        theme.set(themeBefore === undefined ? 0 : themeBefore);
      }

      wasOwn = own;
    });
    relabel();

    // the saved setups read and set the look through the page, which a component is never handed, so
    // it goes to them here, once every row and store is built
    const setups = this.getItemByMessageKey('APPEARANCE_SETUPS');
    const setupsHost = setups && setups.$element ? setups.$element[0] : undefined;

    if (setupsHost && typeof setupsHost._suPage === 'function') {
      setupsHost._suPage(this);
    }

    const watch = this.meta ? this.meta.activeWatchInfo : null;
    const platform = watch && watch.platform ? watch.platform : '';

    // every layout on a round watch has LINK and QUIET on its frame and no glyphs, so the two switches for
    // the glyphs do nothing there. they are hidden rather than left off the page, since the phone keeps one
    // set of settings for every watch and a row left off would lose its value for the others
    if (platform === 'gabbro') {
      ['CONNECTION_BLUETOOTH_ICON', 'APPEARANCE_QUIET_TIME_ICON'].forEach((key) => {
        const item = this.getItemByMessageKey(key);
        const itemEl = item && item.$element ? item.$element[0] : undefined;

        if (itemEl) {
          itemEl.style.setProperty('display', 'none', 'important');
        }
      });
    }

    // the rest only matters with the builder on the page to tell
    const builder = this.getItemByMessageKey('APPEARANCE_SLOT_LEFT_TOP');
    const host = builder && builder.$element ? builder.$element[0] : undefined;

    if (!host || typeof host._sbLayout !== 'function') {
      return;
    }

    // the builder leaves the heart rate panels out on a watch with no sensor, so it is told which watch
    // this is before the layout draws
    if (typeof host._sbPlatform === 'function') {
      host._sbPlatform(platform);
    }

    // the HRV settings show while one of the HRV panels, readouts 97 to 107, is on a look the watch wears.
    // a setup's code lists its panels after the bar
    const isHrv = (id: number): boolean => id >= 97 && id <= 107;
    const roles = ['APPEARANCE_NIGHT_SETUP', 'APPEARANCE_QUIET_SETUP'].map((key) => this.getItemByMessageKey(key));
    const hrvRows = ['HEALTH_HRV_COUNT', 'HEALTH_HRV_STILL', 'HEALTH_HRV_WALK', 'HEALTH_HRV_SETTLE']
      .map((key) => this.getItemByMessageKey(key))
      .concat(this.getItemById ? this.getItemById('hrv-heading') : undefined);
    let dayHrv = false;

    const showHrv = (): void => {
      const roleHrv = roles.some((role) => {
        const panels = role ? String(role.get()).split('|')[1] || '' : '';

        return panels.split(',').some((id) => isHrv(parseInt(id, 10)));
      });
      const shown = platform !== 'gabbro' && (dayHrv || roleHrv);

      hrvRows.forEach((item) => {
        const itemEl = item && item.$element ? item.$element[0] : undefined;

        if (itemEl) {
          itemEl.classList.toggle('hide', !shown);
        }
      });
    };

    if (typeof host._sbOnDraw === 'function') {
      host._sbOnDraw((ids) => {
        dayHrv = ids.some(isHrv);
        showHrv();
      });
    }

    roles.forEach((role) => {
      if (role) {
        role.on('change', showHrv);
      }
    });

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
