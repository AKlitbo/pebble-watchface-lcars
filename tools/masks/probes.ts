/**
 * LCARS's three probe palettes, the looks a picture is decoded under, and the formulas the probes have to
 * tell apart. The search itself is the thumbnails plugin's.
 *
 * A probe gives every theme role and every culture role a colour of its own. The dev build paints a probe
 * over the frame of a real theme, Defiant, Deep Space Nine, or Borg Replica, since the frame's soft edges take
 * more colours than a probe could set. The decoder reads each pixel under the three probes and under five
 * real themes, and that run of eight colours has to name one formula. The real themes let it tell a frame
 * pixel from a black the watch draws over it, where all three probe frames happen to be black, and between
 * them they colour in the frame shapes some themes leave black.
 *
 * The palettes are committed in src/data/mask-probes.json, since every mask is shot under them, and the dev
 * build's src/c/dev/mask_probes.g.h is written from that file. A palette here is one probe's theme roles in
 * the order of THEME_ROLES, then its culture roles in the order of CULTURE_ROLES.
 */
import fs from 'node:fs';
import path from 'node:path';
import { hexFromRgb, rgbFromHex } from '../../paf/plugins/thumbnails/masks/colours.ts';
import type { ProbePalettes, ProbeScheme, ProbeShape } from '../../paf/plugins/thumbnails/masks/scheme.ts';
import { CULTURE_ROLES, THEME_ROLES } from '../../src/settings-app/data/theme-colours.g.ts';
import type { CultureRole, ThemeRole } from '../../src/settings-app/data/theme-colours.g.ts';
import { FRAME_THEMES, masksDir, type FrameIndex } from './frame-layers.ts';
import { LCARS_FORMULAS, themeLook, type Formula, type Look, type PlainFormula } from './formulas.ts';
import { PROBE_THEMES, type Style } from './plan.ts';

/** The face's root, two folders up from this file. */
const ROOT = path.resolve(import.meta.dirname, '../..');

/** Where the committed palettes are kept. */
export const PROBES_JSON = path.join(ROOT, 'src/data/mask-probes.json');

/** The probes' names, A to C. */
export const PROBE_NAMES = ['A', 'B', 'C'] as const;

/**
 * The real themes each picture is also decoded under, after the probes: Classic, Nemesis Blue, Classic Mono,
 * Klingon, and Voyager, each by the name of its look.
 */
export const DECODE_THEMES = [0, 3, 4, 12, 7];

/** The name of each of those looks, which the crops folder's variant folders end in. */
export const DECODE_NAMES = ['classic', 'nemesis-blue', 'mono', 'klingon', 'voyager'];

/**
 * The fixed colours the C draws in on the still screens: black, white, dark grey, and light grey. The search
 * keeps the probes' colours away from them.
 */
const DRAWN_FIXED = [0x00, 0x3f, 0x15, 0x2a];

/** One probe in mask-probes.json, each role's colour as css hex. */
type ProbeEntry = { theme: Record<ThemeRole, string>; culture: Record<CultureRole, string> };

/** mask-probes.json: each probe by name. */
export type ProbeFile = Record<(typeof PROBE_NAMES)[number], ProbeEntry>;

/** One probe's roles, split out of its palette. */
export type ProbeRoles = { theme: Record<ThemeRole, number>; culture: Record<CultureRole, number> };

/**
 * One probe's palette as its theme and culture roles.
 *
 * @param palette The probe's colours, theme roles then culture roles.
 * @return The roles.
 */
export function rolesOf(palette: number[]): ProbeRoles {
  if (palette.length !== THEME_ROLES.length + CULTURE_ROLES.length) {
    throw new Error(`a probe holds ${THEME_ROLES.length + CULTURE_ROLES.length} colours, not ${palette.length}`);
  }

  const theme = Object.fromEntries(THEME_ROLES.map((role, at) => [role, palette[at]])) as Record<ThemeRole, number>;
  const culture = Object.fromEntries(CULTURE_ROLES.map((role, at) => [role, palette[THEME_ROLES.length + at]])) as Record<CultureRole, number>;

  return { theme, culture };
}

/**
 * Reads mask-probes.json into palettes, checking each probe names every role.
 *
 * @param data The parsed file.
 * @return The palettes in probe order A, B, C.
 */
export function palettesFromFile(data: ProbeFile): ProbePalettes {
  return PROBE_NAMES.map((name) => {
    const entry = data[name];

    if (!entry || !entry.theme || !entry.culture) {
      throw new Error(`mask-probes.json has no probe ${name}`);
    }

    return [...THEME_ROLES.map((role) => rgbFromHex(entry.theme[role])), ...CULTURE_ROLES.map((role) => rgbFromHex(entry.culture[role]))];
  });
}

/**
 * mask-probes.json's text, laid out the way Prettier writes it, one role a line.
 *
 * @param palettes The palettes.
 * @return The file's text.
 */
export function probeFileText(palettes: ProbePalettes): string {
  const block = (names: readonly string[], colours: number[]) => names.map((role, at) => `      "${role}": "${hexFromRgb(colours[at])}"`).join(',\n');
  const probes = palettes.map((palette, probe) => {
    const theme = block(THEME_ROLES, palette.slice(0, THEME_ROLES.length));
    const culture = block(CULTURE_ROLES, palette.slice(THEME_ROLES.length));

    return `  "${PROBE_NAMES[probe]}": {\n    "theme": {\n${theme}\n    },\n    "culture": {\n${culture}\n    }\n  }`;
  });

  return '{\n' + probes.join(',\n') + '\n}\n';
}

/**
 * Writes palettes the probe search found over the committed ones.
 *
 * @param palettes The palettes.
 */
export function savePalettes(palettes: ProbePalettes): void {
  fs.writeFileSync(PROBES_JSON, probeFileText(palettes));
}

/**
 * The committed palettes.
 *
 * @return The palettes in probe order A, B, C.
 */
export function readPalettes(): ProbePalettes {
  return palettesFromFile(JSON.parse(fs.readFileSync(PROBES_JSON, 'utf8')));
}

/**
 * The eight looks a picture is decoded under, without their frames: the three probes, then the real themes
 * of DECODE_THEMES.
 *
 * @param palettes The probe palettes.
 * @param style The culture the picture's layout draws in. A Starfleet layout never draws a culture role and a
 *   Klingon one never draws a theme role on its own, so the search reads them as Klingon.
 * @return The looks.
 */
export function decodeLooksOf(palettes: ProbePalettes, style: Style): Look[] {
  return [...palettes.map((palette) => ({ ...rolesOf(palette), frame: null })), ...DECODE_THEMES.map((theme) => themeLook(theme, style))];
}

let ground: number[][] | null = null;

/**
 * The colours already on screen under each probe: the fixed colours the C draws, and every colour of its
 * frame theme in every frame on either watch, so the search keeps the probes' own colours off them.
 *
 * This only pushes the probes away from these colours. The plugin's search has no way to refuse a colour
 * outright, so a probe colour that lands on one of them shows up as a mask the reference shots refuse.
 */
function groundOf(probe: number): number[] {
  if (!ground) {
    const colours = PROBE_THEMES.map(() => new Set<number>(DRAWN_FIXED));

    for (const watch of ['emery', 'gabbro'] as const) {
      const file = path.join(masksDir(watch), 'frames.json');
      const index: FrameIndex = fs.existsSync(file) ? JSON.parse(fs.readFileSync(file, 'utf8')) : {};

      for (const themes of Object.values(index)) {
        PROBE_THEMES.forEach((theme, at) => {
          if (theme < FRAME_THEMES && themes[theme]) {
            themes[theme].colours.forEach((colour) => colours[at].add(colour));
          }
        });
      }
    }

    ground = colours.map((set) => [...set].sort((first, second) => first - second));
  }

  return ground[probe];
}

/** Three probes of every theme role and every culture role, each probe over its frame theme's colours. */
export const PROBE_SHAPE: ProbeShape = {
  count: PROBE_NAMES.length,
  groups: [THEME_ROLES.length + CULTURE_ROLES.length],
  ground: groundOf,
};

/** Every role a mask can name, theme roles first. */
export function roleFormulas(): PlainFormula[] {
  return [
    ...THEME_ROLES.map((role): PlainFormula => ({ kind: 'theme', role })),
    ...CULTURE_ROLES.map((role): PlainFormula => ({ kind: 'culture', role })),
  ];
}

let guaranteed: Formula[] | null = null;

/**
 * The formulas the probes have to tell apart: the frame, every role, every fixed colour, and each role drawn
 * over each fixed colour the C draws, at steps 1 and 2. That last covers a text edge over the black, and a
 * black word's edge over a lit box too, since black over a role at one step is the role over black at the
 * other.
 *
 * A role over another role is left off, since every pair at both steps multiplies past what three probes can
 * split. The decoder only tries one where nothing here fits, and the reference shots catch one it names wrong.
 *
 * Each role and each of those fixed colours drawn over the frame comes before the same drawn over black. The
 * watch draws a soft edge over whatever is on screen, which is the frame, and where the frame happens to be
 * black in every look the picture is decoded under, the two read the same. Over the frame is the one that stays
 * right in a theme whose frame is coloured there. These read the frame, so the search passes over them and the
 * decoder matches them pixel by pixel.
 *
 * Last comes the frame dimmed to the unlit colour wherever it has a colour, which is how a dark Klingon lamp
 * repaints its block. The block is coloured in some themes and black in others, so no fixed formula fits it.
 *
 * @return The formulas, the frame first so a frame pixel is named the frame.
 */
export function guaranteedFormulas(): Formula[] {
  if (guaranteed) {
    return guaranteed;
  }

  const roles = roleFormulas();
  const fixed = Array.from({ length: 64 }, (_unused, rgb): PlainFormula => ({ kind: 'fixed', rgb }));
  const overFrame: Formula[] = [];
  const blends: Formula[] = [];

  for (const step of [1, 2] as const) {
    for (const over of [...roles, ...DRAWN_FIXED.map((rgb): PlainFormula => ({ kind: 'fixed', rgb }))]) {
      overFrame.push({ kind: 'blend', over, under: { kind: 'frame' }, step });
    }
  }

  for (const step of [1, 2] as const) {
    for (const role of roles) {
      for (const rgb of DRAWN_FIXED) {
        const colour: PlainFormula = { kind: 'fixed', rgb };

        // a colour over a role at one step paints what the role over the colour does at the other, so only
        // the role over the colour is listed
        blends.push({ kind: 'blend', over: role, under: colour, step });
      }
    }
  }

  guaranteed = [{ kind: 'frame' }, ...roles, ...fixed, ...overFrame, ...blends, { kind: 'dim', role: 'unlit' }];
  return guaranteed;
}

/** What the probe search needs from LCARS. */
export const LCARS_PROBES: ProbeScheme<Formula, Look> = {
  ...LCARS_FORMULAS,
  formulas: guaranteedFormulas,
  decodeLooks: (palettes) => decodeLooksOf(palettes, 'klingon'),
  probes: PROBE_SHAPE,
};

/** A 6 bit colour as the watch's argb byte, with both alpha bits set. */
function argbByte(rgb: number): string {
  return '0x' + (0xc0 | rgb).toString(16).toUpperCase();
}

/**
 * The dev build's header, mask_probes.g.h: each probe's theme row and culture colours. theme.c includes it
 * after its ThemeColours type, and only in a dev build.
 *
 * A theme row's block, frame, and slat only feed the culture colours of a real theme, which a probe gives
 * outright, so they are left black.
 *
 * @param palettes The probe palettes.
 * @return The header's text.
 */
export function renderHeader(palettes: ProbePalettes): string {
  const themeFields: Record<ThemeRole, string> = {
    label_color: 'label',
    panel_accent: 'accent',
    bar_cap: 'cap',
    bar_body: 'body',
    segment_lit: 'segment',
    night_lit: 'night',
    past_hours: 'past',
    bar_flash: 'flash',
  };
  const rows = palettes.map((palette, probe) => {
    const { theme, culture } = rolesOf(palette);
    const themeRow = THEME_ROLES.map((role) => `.${themeFields[role]} = {.argb = ${argbByte(theme[role])}}`).join(', ');
    const cultureRow = CULTURE_ROLES.map((role) => `.${role} = {.argb = ${argbByte(culture[role])}}`).join(', ');

    return { themeRow: `    // probe ${PROBE_NAMES[probe]}\n    {${themeRow}},`, cultureRow: `    // probe ${PROBE_NAMES[probe]}\n    {${cultureRow}},` };
  });

  return [
    '// generated by tools/masks/generate-masks.ts from src/data/mask-probes.json',
    '// do not edit by hand: run `npm run gen:masks` after changing it',
    '/**',
    ' * @file mask_probes.g.h',
    ' * @brief The colours a dev build paints each probe theme in, to shoot the settings page\'s masks. Only',
    ' * theme.c includes it, after its ThemeColours type, and only in a dev build.',
    ' */',
    '#pragma once',
    '',
    `#define MASK_PROBE_COUNT ${palettes.length}`,
    '',
    '/** @brief Each probe\'s theme row. Block, frame, and slat only feed a real theme\'s culture colours. */',
    'static const ThemeColours MASK_PROBE_THEMES[MASK_PROBE_COUNT] = {',
    ...rows.map((row) => row.themeRow),
    '};',
    '',
    '/** @brief Each probe\'s culture colours, every field its own colour. */',
    'static const CultureColours MASK_PROBE_CULTURES[MASK_PROBE_COUNT] = {',
    ...rows.map((row) => row.cultureRow),
    '};',
    '',
  ].join('\n');
}

/** Where the dev build's header goes. */
export const PROBES_H = path.join(ROOT, 'src/c/dev/mask_probes.g.h');
