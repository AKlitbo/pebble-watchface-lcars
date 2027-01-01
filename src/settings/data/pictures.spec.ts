/**
 * Specs for the picture names the page asks for, against the folders the phone serves.
 *
 * The phone serves only what settingsPage.assets names, so a picture the page asks for that no folder holds
 * shows blank on the phone while Chrome, reading files beside the page, shows it fine. That is the bug worth
 * pinning, with the layouts a watch never shows asking for nothing, and the frame style cards showing their
 * own Stardate. The names asked for include every mask, frame layer, and Classic shot the Build page's
 * picture source hands out, in every look a setup can be.
 */
import fs from 'node:fs';
import path from 'node:path';
import { describe, expect, test } from 'vitest';
import { readSettingsPage } from '../../../paf/tools/manifest/build-manifests';
import { pageAssetFiles } from '../../../paf/tools/pkjs/own-page';
import { MASK_PICTURES } from '../build/pictures';
import type { WatchPicture } from '../build/pictures';
import { READOUTS } from '../build/catalogue';
import { LAYOUT_COUNT, LAYOUT_KLINGON_TACTICAL, LAYOUT_ORBIT, LAYOUT_ROMULAN_TACTICAL, LAYOUT_TACTICAL } from '../model/geometry';
import type { Look } from '../model/look';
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

/** A look on a layout in a theme with no panels, with Bar Labels on the left or the right. */
function lookOn(layout: number, mirrored: boolean, theme: number, labels = 0): Look {
  return { layout, mirrored, theme, labels, gaugeLeft: 72, gaugeRight: 64, core: 72, panels: [] };
}

/** The pictures a picture is painted from. */
function namesOf(picture: WatchPicture | null): string[] {
  return picture ? [picture.name, ...(picture.paint ? [picture.paint.frame] : [])] : [];
}

/**
 * Every name the page can ask for on one watch: each layout's card and its preview in every theme, and the
 * Build watch's frame and every panel on it and on its own, in every theme, mirror, clock mesh, and side
 * Bar Labels puts the words on.
 */
function asked(platform: string): string[] {
  const names: (string | null)[] = [];
  const box = { x: 52, y: 4, w: 69, h: 31 };

  for (let layout = 0; layout < LAYOUT_COUNT; layout++) {
    names.push(layoutCard(layout, platform));

    for (let theme = 0; theme < THEME_COUNT; theme++) {
      names.push(themePreview(layout, theme, platform));

      for (const mirrored of [false, true]) {
        for (const mesh of [false, true]) {
          for (const labels of [0, 1]) {
            const look = lookOn(layout, mirrored, theme, labels);

            names.push(...namesOf(MASK_PICTURES.frame(look, platform, mesh)));
            names.push(...READOUTS.flatMap((readout) => namesOf(MASK_PICTURES.panel(readout.id, look, platform, { box, mesh }))));
          }
        }
      }
    }
  }

  for (const layout of [LAYOUT_TACTICAL, LAYOUT_KLINGON_TACTICAL, LAYOUT_ROMULAN_TACTICAL]) {
    for (let theme = 0; theme < THEME_COUNT; theme++) {
      for (const labels of [0, 1]) {
        names.push(...READOUTS.flatMap((readout) => namesOf(MASK_PICTURES.panel(readout.id, lookOn(layout, false, theme, labels), platform))));
      }
    }
  }

  return names.filter((name): name is string => name !== null && name !== '');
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
