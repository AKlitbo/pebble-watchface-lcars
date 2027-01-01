/**
 * The characters a Plugin panel's words and readings can hold on this face.
 *
 * The watch draws a reading's value in Antonio 20 down to 12, and its name, unit, and caption in Antonio 12
 * and 10. Antonio 16, 14, and 12 are cut to printable ASCII without the lowercase letters, so that is
 * what every one of them holds. The phone uppercases a reading before it fits it, so nothing is lost but
 * the characters the fonts would draw as boxes.
 */

/** Antonio 16, 14, and 12's `characterRegex` in the appinfo, which the narrowest of the panel fonts hold. */
export const PANEL_CHARS = '[ -`{-~]';

/** The fonts a Plugin panel draws text in, which all have to hold PANEL_CHARS. */
export const PANEL_FONTS = ['FONT_ANTONIO_20', 'FONT_ANTONIO_16', 'FONT_ANTONIO_14', 'FONT_ANTONIO_12', 'FONT_ANTONIO_10'];
