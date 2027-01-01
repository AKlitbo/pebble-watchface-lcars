/**
 * LCARS's mask formulas: what a mask pixel can be named, and the colour each name paints in a look.
 *
 * A mask names the formula behind each pixel of a watch picture, so the page can paint the picture in any
 * theme. A formula is one of these, written the way a mask's index keeps it:
 *
 *   F              the frame under the picture, its pixel from the frame layer the look carries
 *   t:<role>       one of theme.h's theme lookups, such as t:bar_cap, which the Starfleet layouts draw in
 *   c:<role>       one of CultureColours' fields, such as c:word, which the Klingon and Romulan layouts draw in
 *   #xx            a fixed colour, its 6 bit rgb as two hex digits, such as #3f for white
 *   <a>/<b>@1      a drawn over b at blend step 1 or 2, where a and b are any of the above, such as an
 *                  edge pixel of a bar's cap over the frame, c:mark/F@2
 *   F~c:<role>     the frame repainted in a culture role wherever it has a colour, and left black where it
 *                  has none, which is what a dark Klingon lamp does to the block the frame draws round it
 *
 * A look holds every role's colour for one theme on one culture's layouts, and the frame under the picture.
 * The roles come from theme-colours.g.ts, which is built from theme.c, so a mask paints in exactly the colours
 * the watch draws in. Nothing here touches node, so a settings page can paint with it.
 */
import { blend } from '../../paf/plugins/thumbnails/masks/colours.ts';
import type { MaskFormulas } from '../../paf/plugins/thumbnails/masks/scheme.ts';
import { CULTURE_ROLES, THEME_COLOURS, THEME_ROLES } from '../../src/settings-app/data/theme-colours.g.ts';
import type { CultureRole, ThemeRole } from '../../src/settings-app/data/theme-colours.g.ts';
import type { Style } from './layouts.ts';

/** A formula that is a single part, rather than one part drawn over another. */
export type PlainFormula =
  | { kind: 'frame' }
  | { kind: 'theme'; role: ThemeRole }
  | { kind: 'culture'; role: CultureRole }
  | { kind: 'fixed'; rgb: number };

/** Any formula a mask pixel can be named. */
export type Formula =
  | PlainFormula
  | { kind: 'blend'; over: PlainFormula; under: PlainFormula; step: 1 | 2 }
  | { kind: 'dim'; role: CultureRole };

/** The colours one picture is painted in, each a 6 bit rgb value. */
export type Look = {
  /** What each theme lookup gives. */
  theme: Record<ThemeRole, number>;
  /** What culture_colours_for_theme gives the picture's culture. */
  culture: Record<CultureRole, number>;
  /** The frame under the picture, one colour a pixel row by row, or null where no frame is known. */
  frame: Uint8Array | null;
};

/**
 * A 0xRRGGBB colour from theme-colours.g.ts as the 6 bit value masks paint in.
 *
 * @param hex The colour, each channel one of 00, 55, aa, ff.
 * @return Its 6 bit rgb.
 */
export function rgbOfHex(hex: number): number {
  const level = (shift: number) => Math.round(((hex >> shift) & 0xff) / 85);

  return (level(16) << 4) | (level(8) << 2) | level(0);
}

/**
 * A real theme's look on a culture's layouts, with no frame. A theme past the last reads as Classic, the same
 * as on the watch.
 *
 * @param theme The theme, 0 to 14.
 * @param style The culture the picture's layout draws in.
 * @return The look.
 */
export function themeLook(theme: number, style: Style): Look {
  const colours = THEME_COLOURS[theme] || THEME_COLOURS[0];
  const roles = (table: Record<string, number>) => Object.fromEntries(Object.entries(table).map(([role, hex]) => [role, rgbOfHex(hex)]));

  return { theme: roles(colours.theme) as Look['theme'], culture: roles(colours.cultures[style]) as Look['culture'], frame: null };
}

function formatPlain(formula: PlainFormula): string {
  switch (formula.kind) {
    case 'frame':
      return 'F';
    case 'theme':
      return 't:' + formula.role;
    case 'culture':
      return 'c:' + formula.role;
    case 'fixed':
      return '#' + formula.rgb.toString(16).padStart(2, '0');
  }
}

/**
 * A formula as the string a mask's index keeps.
 *
 * @param formula The formula.
 * @return Its string, such as `c:mark/F@2`.
 */
export function formatFormula(formula: Formula): string {
  if (formula.kind === 'dim') {
    return 'F~c:' + formula.role;
  }

  return formula.kind === 'blend' ? `${formatPlain(formula.over)}/${formatPlain(formula.under)}@${formula.step}` : formatPlain(formula);
}

function parsePlain(text: string): PlainFormula {
  if (text === 'F') {
    return { kind: 'frame' };
  }

  if (text.startsWith('t:') && (THEME_ROLES as readonly string[]).includes(text.slice(2))) {
    return { kind: 'theme', role: text.slice(2) as ThemeRole };
  }

  if (text.startsWith('c:') && (CULTURE_ROLES as readonly string[]).includes(text.slice(2))) {
    return { kind: 'culture', role: text.slice(2) as CultureRole };
  }

  if (/^#[0-3][0-9a-f]$/.test(text)) {
    return { kind: 'fixed', rgb: parseInt(text.slice(1), 16) };
  }

  throw new Error(`"${text}" is not an LCARS mask formula`);
}

/**
 * Reads a formula string back.
 *
 * @param text The string, as formatFormula writes it.
 * @return The formula. A string formatFormula would not write throws, such as a role theme.h has no lookup for.
 */
export function parseFormula(text: string): Formula {
  const dimmed = /^F~c:(\w+)$/.exec(text);

  if (dimmed && (CULTURE_ROLES as readonly string[]).includes(dimmed[1])) {
    return { kind: 'dim', role: dimmed[1] as CultureRole };
  }

  const blended = /^([^/]+)\/([^/@]+)@([12])$/.exec(text);

  if (blended) {
    return { kind: 'blend', over: parsePlain(blended[1]), under: parsePlain(blended[2]), step: Number(blended[3]) as 1 | 2 };
  }

  return parsePlain(text);
}

function evaluatePlain(formula: PlainFormula, look: Look, pixel: number): number {
  switch (formula.kind) {
    case 'frame':
      if (!look.frame) {
        throw new Error('the frame formula needs a look with a frame under the picture');
      }

      return look.frame[pixel];
    case 'theme':
      return look.theme[formula.role];
    case 'culture':
      return look.culture[formula.role];
    case 'fixed':
      return formula.rgb;
  }
}

/**
 * The colour a formula paints in a look.
 *
 * @param formula The formula.
 * @param look The colours to paint in.
 * @param pixel The pixel's place in the picture, row by row, which only the frame reads.
 * @return The 6 bit rgb colour.
 */
export function evaluateFormula(formula: Formula, look: Look, pixel: number): number {
  if (formula.kind === 'dim') {
    return evaluatePlain({ kind: 'frame' }, look, pixel) === 0 ? 0 : look.culture[formula.role];
  }

  if (formula.kind === 'blend') {
    return blend(evaluatePlain(formula.over, look, pixel), evaluatePlain(formula.under, look, pixel), formula.step);
  }

  return evaluatePlain(formula, look, pixel);
}

/**
 * Whether a formula reads the frame, whose colour changes from pixel to pixel.
 *
 * @param formula The formula.
 * @return True for F, for any blend with F in it, and for a dimmed frame.
 */
export function readsFrame(formula: Formula): boolean {
  return formula.kind === 'frame' || formula.kind === 'dim' || (formula.kind === 'blend' && (formula.over.kind === 'frame' || formula.under.kind === 'frame'));
}

/** How LCARS's formulas read, write, and paint, for the mask machinery and a settings page. */
export const LCARS_FORMULAS: MaskFormulas<Formula, Look> = {
  evaluate: evaluateFormula,
  format: formatFormula,
  parse: parseFormula,
  variesByPixel: readsFrame,
};
