/**
 * Specs for the Antonio widths the settings page fits a Plugin panel's words by.
 *
 * The page cuts and steps a long reading down by these widths, so a table out of step with the watch's fonts
 * puts the cut somewhere the watch does not. The fonts only exist once the face is built, so the check runs
 * whenever a build is there and is skipped on a fresh clone.
 */

import fs from 'node:fs';
import { describe, test, expect } from 'vitest';
import { BUILT_FONTS, WIDTHS_FILE, widthsText } from './generate-widths.ts';

describe.skipIf(!fs.existsSync(BUILT_FONTS))('the antonio widths', () => {
  /** A font change without gen:antonio-widths would leave the page cutting long readings where the watch does not. */
  test('match the fonts the build made', () => {
    const result = widthsText();

    expect(result).toBe(fs.readFileSync(WIDTHS_FILE, 'utf8'));
  });
});
