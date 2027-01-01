/**
 * Builds the watch's own theme code on the computer and reads every colour it gives back, so the settings
 * page paints in exactly what the watch draws in, with nothing copied out of the C by hand.
 *
 * src/c/theme/theme.c only needs pebble.h for GColor and the colour names, and settings_schema.h for the
 * theme count. Both are swapped for small headers written into a folder of their own: the colour names
 * come from src/frames/frame_colours.h, which holds the SDK's values, and the count is read out of the
 * real settings_schema.h. The printer is written from theme.h too, one line for each lookup it declares
 * and each field of CultureColours, so a new role there reaches the table with no edit here.
 */
import { execFileSync } from 'node:child_process';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';

/** The face's root, two folders up from this file. */
const ROOT = path.resolve(import.meta.dirname, '../..');

/** The header that declares every lookup, and the file that answers them. */
const THEME_H = 'src/c/theme/theme.h';
const THEME_C = 'src/c/theme/theme.c';

/** Where the theme count is kept, and the SDK's colour values. */
const SCHEMA_H = 'src/c/settings_schema.h';
const FRAME_COLOURS_H = 'src/frames/frame_colours.h';

/** The charge levels a level lookup is printed at. The watch hears its battery in steps of 10. */
export const LEVELS = [0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100];

/** What theme.h declares, read off its text. */
export interface ThemeHeader {
  /** Each lookup that takes only the theme, by its name less `_for_theme`, such as `bar_cap`. */
  themeRoles: string[];
  /** Each lookup that also takes a charge level, such as `battery_fill`. */
  levelRoles: string[];
  /** Each field of CultureColours, such as `word`. */
  cultureRoles: string[];
  /** The Culture enum's names in order, lower case and without `CULTURE_`, such as `starfleet`. */
  cultures: string[];
  /** Each theme the header names by number, such as `KLINGON_THEME`. */
  namedThemes: Record<string, number>;
}

/** One theme's colours, each as 0xRRGGBB. */
export interface ThemeRow {
  theme: Record<string, number>;
  levels: Record<string, number[]>;
  cultures: Record<string, Record<string, number>>;
}

/** Everything the build reads back. */
export interface ThemeTable {
  header: ThemeHeader;
  count: number;
  rows: ThemeRow[];
}

/**
 * Reads the lookups, the culture fields, the cultures, and the numbered themes out of theme.h.
 *
 * A colour lookup in a form the printer cannot call is refused rather than left out, since a role missing
 * from the table would leave the page painting it in some other role's colour.
 *
 * @param text theme.h's text.
 * @return What it declares.
 */
export function readThemeHeader(text: string): ThemeHeader {
  const themeRoles: string[] = [];
  const levelRoles: string[] = [];

  for (const match of text.matchAll(/^GColor\s+(\w+)\s*\(([^)]*)\);/gm)) {
    const [, name, args] = match;
    const role = name.replace(/_for_theme$/, '');
    const plain = args.replace(/\s+/g, ' ').trim();

    if (role !== name && plain === 'uint8_t theme') {
      themeRoles.push(role);
    } else if (role !== name && plain === 'uint8_t theme, int level') {
      levelRoles.push(role);
    } else {
      throw new Error(`${THEME_H} declares ${name}(${plain}), which the colour table cannot call. Teach tools/settings-data/theme-colours.ts its form`);
    }
  }

  const struct = /typedef struct\s*\{([^}]*)\}\s*CultureColours;/.exec(text);
  const cultureEnum = /typedef enum\s*\{([^}]*)\}\s*Culture;/.exec(text);

  if (!struct || !cultureEnum) {
    throw new Error(`${THEME_H} has no CultureColours struct or Culture enum for the colour table to read`);
  }

  // each field sits on a line of its own, and the printer checks the struct's size against the count
  const cultureRoles = [...struct[1].matchAll(/^\s*GColor\s+(\w+);/gm)].map((match) => match[1]);
  const cultures = [...cultureEnum[1].matchAll(/^\s*CULTURE_(\w+)/gm)].map((match) => match[1].toLowerCase());
  const namedThemes = Object.fromEntries([...text.matchAll(/^#define\s+(\w+_THEME)\s+(\d+)\s*$/gm)].map((match) => [match[1], Number(match[2])]));

  return { themeRoles, levelRoles, cultureRoles, cultures, namedThemes };
}

/**
 * The pebble.h the theme code builds against on the computer: GColor as the one byte the SDK keeps it in,
 * and a name for each of the 64 colours, each the SDK's own value from frame_colours.h.
 *
 * @param frameColours frame_colours.h's text.
 * @return The header's text.
 */
export function pebbleShim(frameColours: string): string {
  const names = [...frameColours.matchAll(/^#define\s+(GColor\w+)ARGB8\s/gm)].map((match) => match[1]);

  return [
    '#pragma once',
    '#include <stdbool.h>',
    '#include <stdint.h>',
    '#include "frame_colours.h"',
    'typedef union { uint8_t argb; } GColor8;',
    'typedef GColor8 GColor;',
    'static inline bool gcolor_equal(GColor8 one, GColor8 other) { return one.argb == other.argb; }',
    ...names.map((name) => `#define ${name} ((GColor8){.argb = ${name}ARGB8})`),
    '',
  ].join('\n');
}

/**
 * The settings_schema.h the theme code builds against, holding only the theme count read from the real one.
 *
 * @param schema settings_schema.h's text.
 * @return The header's text.
 */
export function schemaShim(schema: string): string {
  const count = /^#define\s+LCARS_THEME_COUNT\s+(\d+)/m.exec(schema);

  if (!count) {
    throw new Error(`${SCHEMA_H} has no LCARS_THEME_COUNT for the colour table to read`);
  }

  return `#pragma once\n#define LCARS_THEME_COUNT ${count[1]}\n`;
}

/**
 * The printer's C. It prints one line for each colour, as the theme, the culture or `-` for a theme lookup,
 * the role, and the colour's argb byte, and the theme count first.
 *
 * @param header What theme.h declares.
 * @return The printer's text.
 */
export function printerSource(header: ThemeHeader): string {
  const lines = [
    '#include <stdio.h>',
    '#include "theme.h"',
    '#include "settings_schema.h"',
    // a field the header reader missed, such as two declared on one line, stops the build here
    `_Static_assert(sizeof(CultureColours) == ${header.cultureRoles.length} * sizeof(GColor), "CultureColours has a field the colour table does not print");`,
    'int main(void)',
    '{',
    '    printf("count %d\\n", LCARS_THEME_COUNT);',
    '    for (int theme = 0; theme < LCARS_THEME_COUNT; theme++)',
    '    {',
    ...header.themeRoles.map((role) => `        printf("%d - ${role} %d\\n", theme, ${role}_for_theme(theme).argb);`),
    ...header.levelRoles.map((role) => `        for (int level = 0; level <= 100; level += 10) printf("%d - ${role} %d %d\\n", theme, ${role}_for_theme(theme, level).argb, level);`),
    ...header.cultures.flatMap((culture) => [
      '        {',
      `            CultureColours colours = culture_colours_for_theme(CULTURE_${culture.toUpperCase()}, theme);`,
      ...header.cultureRoles.map((role) => `            printf("%d ${culture} ${role} %d\\n", theme, colours.${role}.argb);`),
      '        }',
    ]),
    '    }',
    '    return 0;',
    '}',
    '',
  ];

  return lines.join('\n');
}

/**
 * A GColor8 byte as 0xRRGGBB. Each channel's two bits stand for 0x00, 0x55, 0xAA, or 0xFF.
 *
 * @param argb The byte, two bits each of alpha, red, green, and blue.
 * @return The colour.
 */
export function rgbOf(argb: number): number {
  const level = (shift: number) => ((argb >> shift) & 3) * 0x55;

  return (level(4) << 16) | (level(2) << 8) | level(0);
}

/**
 * Reads the printer's lines back into one row for each theme.
 *
 * @param output What the printer printed.
 * @param header What theme.h declares.
 * @return The theme count and the rows.
 */
export function readPrinted(output: string, header: ThemeHeader): { count: number; rows: ThemeRow[] } {
  const lines = output.trim().split('\n');
  const count = Number(/^count (\d+)$/.exec(lines[0])?.[1]);
  const rows: ThemeRow[] = Array.from({ length: count }, () => ({
    theme: {},
    levels: Object.fromEntries(header.levelRoles.map((role) => [role, []])),
    cultures: Object.fromEntries(header.cultures.map((culture) => [culture, {}])),
  }));

  for (const line of lines.slice(1)) {
    const [theme, culture, role, argb, level] = line.split(' ');
    const row = rows[Number(theme)];
    const colour = rgbOf(Number(argb));

    if (level !== undefined) {
      row.levels[role][LEVELS.indexOf(Number(level))] = colour;
    } else if (culture === '-') {
      row.theme[role] = colour;
    } else {
      row.cultures[culture][role] = colour;
    }
  }

  return { count, rows };
}

/**
 * Builds theme.c with the printer in a folder of its own, using the computer's C compiler, and reads back
 * every colour it gives each theme.
 *
 * @return The header's roles, the theme count, and each theme's colours.
 */
export function buildThemeTable(): ThemeTable {
  const read = (file: string) => fs.readFileSync(path.join(ROOT, file), 'utf8');
  const header = readThemeHeader(read(THEME_H));
  const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'theme-colours-'));

  try {
    const printer = path.join(dir, 'print');

    fs.writeFileSync(path.join(dir, 'pebble.h'), pebbleShim(read(FRAME_COLOURS_H)));
    fs.writeFileSync(path.join(dir, 'settings_schema.h'), schemaShim(read(SCHEMA_H)));
    fs.writeFileSync(path.join(dir, 'print.c'), printerSource(header));

    // the shims come first on the path, so theme.c's settings_schema.h is the small one, and src/c stays off it
    execFileSync(
      'cc',
      ['-std=c11', '-Wall', '-Wextra', '-Werror', '-O2', `-I${dir}`, '-Isrc/c/theme', '-Isrc/frames', path.join(dir, 'print.c'), THEME_C, '-o', printer],
      { cwd: ROOT, stdio: ['ignore', 'inherit', 'inherit'] }
    );

    const output = execFileSync(printer, { encoding: 'utf8', maxBuffer: 1 << 22 });

    return { header, ...readPrinted(output, header) };
  } finally {
    fs.rmSync(dir, { recursive: true, force: true });
  }
}
