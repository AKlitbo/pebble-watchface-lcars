/**
 * The look on the settings page as a setup, and a setup put back onto the page.
 *
 * The look is spread over the Layout picker, each family's Mirrored switch, Frame Theme, Bar Labels,
 * the gauges and the power core, and the panel builder with its stores. Saving reads them all, and Load
 * sets them back in an order the page's own reactions cannot undo.
 */

import { readList, readSlots, writeList, writeStores } from '../slots/codec';
import { LAYOUT_ENGINEERING, LAYOUT_KLINGON_ENGINEERING, LAYOUT_KLINGON_ORBIT, LAYOUT_KLINGON_STARDATE, LAYOUT_KLINGON_TACTICAL, LAYOUT_KLINGON_TRANSPORTER, LAYOUT_ORBIT, LAYOUT_ROMULAN_ENGINEERING, LAYOUT_ROMULAN_ORBIT, LAYOUT_ROMULAN_STARDATE, LAYOUT_ROMULAN_TACTICAL, LAYOUT_ROMULAN_TRANSPORTER, LAYOUT_STARDATE, LAYOUT_TACTICAL, LAYOUT_TRANSPORTER, layoutOfPick, panelsOf, railRightOfPick } from '../slots/geometry';
import { isRound } from '../slots/watch';
import type { Setup } from './codec';

/** The bits of a Clay row this reaches. */
export interface PageItem {
  get(): unknown;
  set(value: unknown): void;
  $element?: ArrayLike<HTMLElement & { _sbReload?: () => void }>;
  config?: { previews?: unknown };
}

/** The bits of the Clay page this reaches. */
export interface Page {
  /** What Clay holds of the watch the page was opened from. */
  meta?: { activeWatchInfo?: { platform?: string } | null };
  getItemByMessageKey(messageKey: string): PageItem | undefined;
}

/** The slot builder's own message key, the Stardate layout's upper-left panel. */
export const SLOT_BUILDER_KEY = 'APPEARANCE_SLOT_LEFT_TOP';

/**
 * The Mirrored switch a layout shares, or null for the Transporters and Orbits, which have none. Each Klingon and
 * Romulan layout shares its Starfleet family's.
 *
 * @param layout One of the LAYOUT_ numbers.
 * @return The switch's message key, or null.
 */
export function mirrorKeyFor(layout: number): string | null {
  if ([LAYOUT_STARDATE, LAYOUT_KLINGON_STARDATE, LAYOUT_ROMULAN_STARDATE].indexOf(layout) >= 0) {
    return 'APPEARANCE_MIRROR_STARDATE';
  }

  if ([LAYOUT_TACTICAL, LAYOUT_KLINGON_TACTICAL, LAYOUT_ROMULAN_TACTICAL].indexOf(layout) >= 0) {
    return 'APPEARANCE_MIRROR_TACTICAL';
  }

  if ([LAYOUT_ENGINEERING, LAYOUT_KLINGON_ENGINEERING, LAYOUT_ROMULAN_ENGINEERING].indexOf(layout) >= 0) {
    return 'APPEARANCE_MIRROR_ENGINEERING';
  }

  return null;
}

/** Whether a layout draws the two rail gauges. */
function hasGauges(layout: number): boolean {
  return [LAYOUT_TRANSPORTER, LAYOUT_KLINGON_TRANSPORTER, LAYOUT_ROMULAN_TRANSPORTER].indexOf(layout) >= 0;
}

/** Whether a layout draws the power core. */
function hasCore(layout: number): boolean {
  return [LAYOUT_ENGINEERING, LAYOUT_KLINGON_ENGINEERING, LAYOUT_ROMULAN_ENGINEERING].indexOf(layout) >= 0;
}

/** A row's value as a number, 0 when the row is missing or holds none. */
function numberOf(page: Page, key: string): number {
  const item = page.getItemByMessageKey(key);

  return item ? parseInt(String(item.get()), 10) || 0 : 0;
}

/** A switch's value. Clay hands a toggle back as a boolean or as its text. */
function isOn(page: Page, key: string | null): boolean {
  const item = key ? page.getItemByMessageKey(key) : undefined;

  return Boolean(item) && String(item ? item.get() : '') === 'true';
}

/** Sets a row when the page has it. */
function setRow(page: Page, key: string | null, value: unknown): void {
  const item = key ? page.getItemByMessageKey(key) : undefined;

  if (item) {
    item.set(value);
  }
}

/**
 * The look the page holds, as a setup. The Layout picker saves the plain layout, so its family's
 * Mirrored switch is folded into the pick.
 *
 * @param page The Clay page.
 * @param root Any element on the page, for finding the panel stores.
 * @return The look.
 */
export function readCurrent(page: Page, root: HTMLElement): Setup {
  const layout = layoutOfPick(numberOf(page, 'APPEARANCE_LAYOUT'));
  const mirrored = isOn(page, mirrorKeyFor(layout));
  const family = panelsOf(layout);
  const builder = page.getItemByMessageKey(SLOT_BUILDER_KEY);

  return {
    pick: layout * 2 + (mirrored ? 1 : 0),
    theme: numberOf(page, 'APPEARANCE_THEME'),
    labels: numberOf(page, 'APPEARANCE_BAR_LABELS'),
    gaugeLeft: numberOf(page, 'APPEARANCE_GAUGE_LEFT'),
    gaugeRight: numberOf(page, 'APPEARANCE_GAUGE_RIGHT'),
    core: numberOf(page, 'APPEARANCE_ENGINEERING_CORE'),
    panels: family === LAYOUT_STARDATE ? readSlots(root, String(builder ? builder.get() : '')) : readList(root, family),
  };
}

/**
 * Puts a setup back onto the page, so it becomes the look the page saves.
 *
 * The order matters. The panels go into their stores first, and the panel builder reads them straight
 * away, since a Layout change makes it redraw and write its own picks back over every store. Then the
 * Mirrored switch and the Layout pick, since the page answers a Layout change by putting on the Klingon
 * or Romulan theme, or the one from before. Only then the theme, so the setup's own theme wins. The
 * gauges are only set for a layout that draws them and the core for one that draws it, so loading a
 * Stardate setup leaves another layout's gauges alone. Last, the panel builder reads every store again.
 *
 * @param page The Clay page.
 * @param root Any element on the page, for finding the panel stores.
 * @param setup The look to put on.
 */
export function applyCurrent(page: Page, root: HTMLElement, setup: Setup): void {
  const layout = layoutOfPick(setup.pick);
  const family = panelsOf(layout);
  const builder = page.getItemByMessageKey(SLOT_BUILDER_KEY);
  const host = builder && builder.$element ? builder.$element[0] : undefined;
  const reload = function (): void {
    if (host && typeof host._sbReload === 'function') {
      host._sbReload();
    }
  };

  // setting the builder's own key reads the Stardate stores back in. a list layout's store needs the
  // builder told, or its redraw on the Layout change below writes the old picks back
  if (family === LAYOUT_STARDATE) {
    writeStores(root, setup.panels);
    setRow(page, SLOT_BUILDER_KEY, String(setup.panels[0]));
  } else {
    writeList(root, family, setup.panels);
    reload();
  }

  setRow(page, mirrorKeyFor(layout), railRightOfPick(setup.pick));
  setRow(page, 'APPEARANCE_LAYOUT', layout * 2);
  setRow(page, 'APPEARANCE_THEME', setup.theme);
  setRow(page, 'APPEARANCE_BAR_LABELS', setup.labels);

  if (hasGauges(layout)) {
    setRow(page, 'APPEARANCE_GAUGE_LEFT', setup.gaugeLeft);
    setRow(page, 'APPEARANCE_GAUGE_RIGHT', setup.gaugeRight);
  }

  if (hasCore(layout)) {
    setRow(page, 'APPEARANCE_ENGINEERING_CORE', setup.core);
  }

  reload();
}

/**
 * The picture a setup's row shows: the theme preview for its layout and theme, from the one copy the
 * Frame Theme row already carries. A mirrored pick shows its plain layout's, as the theme gallery does.
 *
 * @param page The Clay page.
 * @param setup The look.
 * @return A data url, or an empty string when there is none.
 */
export function pictureFor(page: Page, setup: Setup): string {
  const themeRow = page.getItemByMessageKey('APPEARANCE_THEME');
  const previews = (themeRow && themeRow.config ? themeRow.config.previews : null) as Record<string, Record<string, unknown>> | null;
  const plain = setup.pick - (setup.pick % 2);
  const watch = page.meta ? page.meta.activeWatchInfo : null;
  // a watch that is not round shows its style's Stardate for an Orbit, so that is the picture
  const stands: Record<number, number> = { [LAYOUT_ORBIT]: LAYOUT_STARDATE, [LAYOUT_KLINGON_ORBIT]: LAYOUT_KLINGON_STARDATE, [LAYOUT_ROMULAN_ORBIT]: LAYOUT_ROMULAN_STARDATE };
  const stand = isRound(watch && watch.platform ? watch.platform : '') ? undefined : stands[layoutOfPick(setup.pick)];
  const even = stand === undefined ? plain : stand * 2;
  const byTheme = previews ? previews[String(even)] : null;
  const entry = byTheme ? byTheme[String(setup.theme)] : null;
  let pictures: unknown = [];

  if (Array.isArray(entry)) {
    pictures = entry;
  } else if (entry && typeof entry === 'object') {
    // a map by watch. the phone cuts the page to the watch it opens on, so the first is the one
    const names = Object.keys(entry);

    pictures = names.length ? (entry as Record<string, unknown>)[names[0]] : [];
  }

  const shot = Array.isArray(pictures) ? pictures[0] : undefined;

  return typeof shot === 'string' && shot.indexOf('data:image/') === 0 ? shot : '';
}
