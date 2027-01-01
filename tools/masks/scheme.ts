/**
 * LCARS's mask scheme: everything the thumbnails plugin's mask machinery needs to decode, check, and write
 * the settings page's watch and panel masks. formulas.ts holds the formulas, probes.ts the probes, plan.ts
 * the pictures, and frame-layers.ts the frame under them. The unit's paf.config.json names this file as the
 * plugin's masks setting, and `paf tool lcars-stardate masks` runs with its default export.
 *
 * There are two sets of masks on each watch:
 *
 *   watch/<style>-<layout>[-mirrored].png   the whole face on a layout with every cell empty
 *   panel/<style>-<panel>-<size>.png        one panel in one frame style, shot on that watch's Tactical
 *
 * Each is decoded from its shots under the three probes, Classic, Nemesis Blue, Classic Mono, Klingon, and
 * Voyager. It is kept only when it paints back every real look it was shot in pixel for pixel: all fifteen
 * themes for a watch picture, and Classic, Nemesis Blue, Classic Mono, Lower Decks, Klingon, Romulan, PADD, and
 * Voyager for a panel. A picture that fails either way is listed as plain in masks.json, and a spec beside the
 * masks fails until it is shot again, since the page has nothing to show in its place.
 *
 * The frame under a picture never comes from the shots. F paints the frame layer of the picture's layout in
 * the look's theme, as the watch's own frame drawing makes it on the computer, so a mask only names what the
 * watch draws over its frame.
 *
 * The crops folder holds one folder a set and look, such as watch-probe-a or panel-classic, each with one crop
 * a picture under its file name. The mask walks in paf.dev.config.json shoot them, nine looks a step, and
 * tools/masks/crop-shots.ts cuts them. With --round the crops are gabbro's, whose panels leave out the heart
 * rate and HRV ones, since the round watch draws a stand-in in their place.
 *
 * The shoot holds the emulator's own clock at the walks' date and time as a Unix time, with
 * `pebble emu-set-time 1793197500` once a second, since the calendar panels place their events against that
 * clock. Held at a time of day alone, a walk shot on another day shows other events, and the calendar panels
 * come out plain. The hold starts before the install, since the face works the events out from the clock it
 * starts on, and a face started a minute off shows its events a minute off in every shot.
 *
 * `paf tool lcars-stardate masks --search` looks for new probe palettes and writes them to
 * src/data/mask-probes.json. Run `npm run gen:masks` after it, and shoot every mask again.
 */
import type { FaceMasks, MaskRun, MaskScheme, MaskSet, ProbePalettes } from '../../paf/plugins/thumbnails/masks/scheme.ts';
import type { Watch } from '../../src/settings-app/models/settings-data.models.ts';
import { framePixels, masksDir } from './frame-layers.ts';
import { formatFormula, themeLook, type Formula, type Look, type PlainFormula } from './formulas.ts';
import { EXTRA_NAMES, EXTRA_THEMES, PANEL_EXTRA_NAMES, findPicture, LOOK_NAMES, SHOT_THEMES, type Box, type Picture } from './plan.ts';
import { DECODE_NAMES, DECODE_THEMES, LCARS_PROBES, decodeLooksOf, readPalettes, savePalettes } from './probes.ts';

/** The looks each picture is checked against, by name, after the five it is decoded from. */
const CHECK_LOOKS = ['classic', 'nemesis-blue', 'mono', 'lower-decks', 'klingon', 'romulan'];

/** The theme each check look is shot in. */
const CHECK_THEMES: Record<string, number> = Object.fromEntries([
  ...LOOK_NAMES.map((name, at) => [name, SHOT_THEMES[at]]),
  ...EXTRA_NAMES.map((name, at) => [name, EXTRA_THEMES[at]]),
]);

/**
 * A set of masks: decoded from the probes and the real themes of DECODE_THEMES, and checked against every
 * real look it is shot in.
 *
 * @param set The set's name.
 * @param looks The looks its pictures are checked against.
 */
function maskSet(set: string, looks: string[]): MaskSet {
  return {
    shots: ['probe-a', 'probe-b', 'probe-c', ...DECODE_NAMES].map((look) => `${set}-${look}`),
    checks: looks.map((look) => `${set}-${look}`),
  };
}

/** The frame under a picture's box, cut out of its layout's frame in a theme. */
function frameUnder(watch: Watch, picture: Picture, theme: number): Uint8Array {
  const frame = framePixels(watch, picture.frame, theme);
  const box: Box = picture.box;
  const pixels = new Uint8Array(box.w * box.h);

  for (let y = 0; y < box.h; y++) {
    pixels.set(frame.pixels.subarray((box.y + y) * frame.width + box.x, (box.y + y) * frame.width + box.x + box.w), y * box.w);
  }

  return pixels;
}

/**
 * Every blend of two formulas the picture shows, each over the frame, black, or another, at steps 1 and 2.
 * A soft edge is one part drawn over what was there, and these are what the decoder tries where nothing else
 * fits.
 */
function mixesOf(shown: Formula[]): Formula[] {
  const solid = shown.filter((formula): formula is PlainFormula => formula.kind !== 'blend');
  const overs = solid.filter((formula) => formula.kind !== 'frame');
  const unders: PlainFormula[] = [{ kind: 'frame' }, { kind: 'fixed', rgb: 0 }, ...overs];
  const seen = new Set<string>();
  const mixes: Formula[] = [];

  for (const over of overs) {
    for (const under of unders) {
      for (const step of [1, 2] as const) {
        const mix: Formula = { kind: 'blend', over, under, step };
        const text = formatFormula(mix);

        if (formatFormula(over) !== formatFormula(under) && !seen.has(text)) {
          seen.add(text);
          mixes.push(mix);
        }
      }
    }
  }

  return mixes;
}

/** Finds a picture the shoot takes by its file name, which is unique across the sets. */
function pictureOf(watch: Watch, file: string): Picture {
  const picture = findPicture(watch, 'watch', file) ?? findPicture(watch, 'panel', file);

  if (!picture) {
    throw new Error(`${file} is no picture the ${watch} mask shoot takes, so its frame cannot be worked out`);
  }

  return picture;
}

/**
 * LCARS's scheme for one watch.
 *
 * @param watch The watch.
 * @return The scheme.
 */
export function lcarsScheme(watch: Watch): MaskScheme<Formula, Look> {
  // a watch picture is shot in every theme, and a panel in the eight that cover its colours and every frame art
  const watchSet = maskSet('watch', [...CHECK_LOOKS, ...EXTRA_NAMES]);
  const panelSet = maskSet('panel', [...CHECK_LOOKS, ...PANEL_EXTRA_NAMES]);
  const sets: Record<string, MaskSet> = { watch: watchSet, panel: panelSet };

  return {
    ...LCARS_PROBES,
    decodeLooks(palettes: ProbePalettes, file?: string) {
      if (!file) {
        return LCARS_PROBES.decodeLooks(palettes);
      }

      const picture = pictureOf(watch, file);
      const themes = [...SHOT_THEMES.slice(0, 3), ...DECODE_THEMES];

      return decodeLooksOf(palettes, picture.style).map((look, at) => ({ ...look, frame: frameUnder(watch, picture, themes[at]) }));
    },
    mixes: mixesOf,
    palettes: readPalettes,
    sets,
    // the page shows only masks, so no shot is kept beside them
    references: {},
    referenceLooks(file) {
      const picture = pictureOf(watch, file);

      return Object.fromEntries(
        Object.entries(sets).flatMap(([set, each]) =>
          each.checks.map((variant) => {
            const theme = CHECK_THEMES[variant.slice(set.length + 1)];

            return [variant, { ...themeLook(theme, picture.style), frame: frameUnder(watch, picture, theme) }];
          })
        )
      );
    },
  };
}

/**
 * What `paf tool lcars-stardate masks` runs with.
 *
 * @param run The face, and whether the crops are the round watch's.
 * @return The scheme, the watch's resources/masks folder, and where a search keeps its palettes.
 */
export default function lcarsMasks({ round }: MaskRun): FaceMasks<Formula, Look> {
  const watch: Watch = round ? 'gabbro' : 'emery';

  return { scheme: lcarsScheme(watch), out: masksDir(watch), savePalettes };
}
