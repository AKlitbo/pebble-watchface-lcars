/**
 * Specs for the theme colour lookup.
 *
 * The colours themselves come from the watch's theme.c, and the generator's stale check keeps them current.
 * What is left here is the theme past the last, which a setup saved by a newer page can carry.
 */
import { describe, expect, test } from 'vitest';
import { themeColours } from './colours';
import { THEME_COLOURS, THEME_COUNT } from './theme-colours.g';

describe('themeColours', () => {
  /** The watch draws a theme past the last as Classic, so the page painting it any other way would not match the wrist. */
  test('reads a theme past the last as Classic', () => {
    const result = themeColours(THEME_COUNT);

    expect(result).toBe(THEME_COLOURS[0]);
  });
});
