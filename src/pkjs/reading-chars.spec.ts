/**
 * Specs for the characters the phone fits a Plugin panel's text to.
 *
 * The phone folds or drops every character outside these sets, so they have to be what the panel fonts
 * really hold. A font cut tighter than the set draws a reading's character as a box on the watch, and
 * nothing else notices.
 */
import { readFileSync } from 'node:fs';
import { describe, expect, test } from 'vitest';
import { PANEL_CHARS, PANEL_FONTS } from './reading-chars';

/** One font resource in the appinfo. */
interface FontResource {
  name: string;
  characterRegex?: string;
}

/** The appinfo's fonts, by name. */
function fonts(): Map<string, FontResource> {
  const appinfo = JSON.parse(readFileSync(new URL('../../pebble.appinfo.json', import.meta.url), 'utf8'));
  const media = appinfo.resources.media as FontResource[];

  return new Map(media.map((resource) => [resource.name, resource]));
}

describe('PANEL_CHARS', () => {
  /** A panel font cut to fewer characters than the phone sends would draw boxes in a plugin's reading. */
  test.each(PANEL_FONTS)('is held by %s', (name) => {
    const font = fonts().get(name);

    const result = font?.characterRegex;

    expect(font).toBeDefined();
    expect([undefined, PANEL_CHARS]).toContain(result);
  });
});
