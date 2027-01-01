/**
 * Specs for the picture names the page asks for, against the folders the phone serves.
 *
 * The phone serves only what settingsPage.assets names, so a picture the page asks for that no folder holds
 * shows blank on the phone while Chrome, reading files beside the page, shows it fine. That is the bug worth
 * pinning, with the layouts a watch never shows asking for nothing, and the frame style cards showing their
 * own Stardate.
 */
import fs from 'node:fs';
import path from 'node:path';
import { describe, expect, test } from 'vitest';
import { readSettingsPage } from '../../../paf/tools/manifest/build-manifests';
import { pageAssetFiles } from '../../../paf/tools/pkjs/own-page';
import { LAYOUT_COUNT, LAYOUT_ORBIT } from '../model/geometry';
import { layoutCard, styleCard, themePreview } from './pictures';
import data from './settings-data.g';
import { THEME_COUNT } from './theme-colours.g';

/** The face's root, where the asset paths are read from. */
const ROOT = path.resolve(import.meta.dirname, '../../..');

/** Every name the asset list serves. */
function served(): Set<string> {
  const assets = Object.entries(data.assets).map(([name, folder]) => ({ name, path: path.join(ROOT, folder), folder: true }));

  return new Set(Object.keys(pageAssetFiles(assets, 'lcars-stardate')));
}

/** Every name the page can ask for on one watch: each layout's card and its preview in every theme. */
function asked(platform: string): string[] {
  const names: (string | null)[] = [];

  for (let layout = 0; layout < LAYOUT_COUNT; layout++) {
    names.push(layoutCard(layout, platform));

    for (let theme = 0; theme < THEME_COUNT; theme++) {
      names.push(themePreview(layout, theme, platform));
    }
  }

  return names.filter((name): name is string => name !== null);
}

describe('served pictures', () => {
  /** A picture no folder serves shows blank on the phone alone. */
  test.each(['emery', 'gabbro'])('serves every picture the page asks for on %s', (platform) => {
    const names = served();

    const result = asked(platform).filter((name) => !names.has(name));

    expect(result).toEqual([]);
  });

  /** A picture served that the page never asks for is carried in the phone code for nothing. */
  test('serves no picture the page never asks for', () => {
    const wanted = new Set([...asked('emery'), ...asked('gabbro')]);

    const result = [...served()].filter((name) => !wanted.has(name));

    expect(result).toEqual([]);
  });

  /**
   * The appinfo's settingsPage.assets has to carry the asset list. A folder left out there is never
   * carried to the phone, so its pictures show blank there alone.
   */
  test('the appinfo serves every folder in the asset list', () => {
    const appinfo = JSON.parse(fs.readFileSync(path.join(ROOT, 'pebble.appinfo.json'), 'utf8'));
    const page = readSettingsPage(appinfo, 'lcars-stardate', ROOT);
    const names = new Set(Object.keys(pageAssetFiles(page ? page.assets : [], 'lcars-stardate')));

    const result = [...served()].filter((name) => !names.has(name));

    expect(result).toEqual([]);
  });
});

describe('themePreview', () => {
  /** Emery never shows Orbit, so a setup on Orbit opened from a square watch has no preview to ask for. */
  test('gives no Orbit preview on emery', () => {
    const result = themePreview(LAYOUT_ORBIT, 0, 'emery');

    expect(result).toBeNull();
  });
});

describe('styleCard', () => {
  /** The Frame Style cards show each style's Stardate, so the three cards differ only in their frames. */
  test('shows the Klingon style as Klingon Stardate', () => {
    const result = styleCard('klingon', 'gabbro');

    expect(result).toBe('cards-gabbro/klingon-stardate.png');
  });
});
