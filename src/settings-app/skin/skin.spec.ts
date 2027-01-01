/**
 * Specs for the LCARS skin.
 *
 * The skin sets the shell's colours to LCARS's own and paints the tab bar as four blocks of the frame's
 * colours with black words, and the size and area tabs as blocks of the same colours muted. A colour moved too close to its ground leaves help text or a tab's name hard to
 * read on a phone in the sun, and nothing but the contrast check notices. The colours are read out of the
 * stylesheet itself, so the check always holds the colours the page wears.
 *
 * A switch's word takes its colour from a rule of its own, so it is checked against the compiled stylesheet
 * rather than the tokens. A selector that never matches leaves the word in the colour of the rule under it,
 * which read as grey on the lit Chrome Yellow pill.
 */

import fs from 'node:fs';
import path from 'node:path';
import { JSDOM } from 'jsdom';
import postcss from 'postcss';
import * as sass from 'sass';
import { describe, expect, test } from 'vitest';
import { checkSkin, defaultTokens } from '../../../paf/plugins/settings/app/testing/skin';
import type { ContrastPair } from '../../../paf/plugins/settings/app/testing/skin';

/** The skin's first :root block, which holds every colour it sets. */
function rootBlock(): string {
  const text = fs.readFileSync(path.join(import.meta.dirname, 'skin.scss'), 'utf8');
  const block = /:root\s*\{([\s\S]*?)\n\}/.exec(text);

  return block ? block[1] : '';
}

/** Each custom property the block sets whose name starts with the prefix, by the rest of its name. */
function propertiesOf(prefix: string): Record<string, string> {
  const found: Record<string, string> = {};

  for (const match of rootBlock().matchAll(new RegExp(`--${prefix}([a-z0-9-]+):\\s*([^;]+);`, 'g'))) {
    found[match[1]] = match[2].trim();
  }

  return found;
}

const TOKENS = propertiesOf('sa-');
const LCARS = propertiesOf('lcars-');

/** The words on each tab block, the one the wearer is on included, and the count's block colour on its black pill, the same pair turned over. */
const TAB_PAIRS: ContrastPair[] = ['tab-1', 'tab-2', 'tab-3', 'tab-4', 'tab-on'].map((block) => ({
  ink: LCARS['tab-ink'],
  ground: LCARS[block],
}));

/** The words and the small size line on each size block that is not picked. The picked one is tab-on, checked above. */
const SIZE_PAIRS: ContrastPair[] = ['size-1', 'size-2', 'size-3', 'size-4'].map((block) => ({
  ink: LCARS['tab-ink'],
  ground: LCARS[block],
}));

/** Text the skin puts on a ground the shell's own pairs leave out. */
const OWN_PAIRS: ContrastPair[] = [
  // a select's choice and the Setups pill's jobs, in Rajah on the well
  { ink: 'picked', ground: 'inset' },
  // a chip's word on the well
  { ink: 'ink', ground: 'inset' },
  // a held back tile's name on the tile's black
  { ink: 'ink-off', ground: 'page' },
  // the toast's Undo on the toast
  { ink: 'picked', ground: 'panel' },
  // a pushed page's back and ⋯ marks, black on the caps at each end of its head
  { ink: LCARS['tab-ink'], ground: LCARS.cap },
];

/** The skin as the page loads it, compiled with the shell's styles it uses. */
const COMPILED = postcss.parse(
  sass.compile(path.join(import.meta.dirname, 'skin.scss'), { loadPaths: [path.join(import.meta.dirname, '../../../paf/plugins/settings/app/styles')] }).css
);

/** How much a selector outweighs another, as ids, then classes, attributes and pseudo classes, then elements. */
function weightOf(selector: string): number {
  const ids = (selector.match(/#[\w-]+/g) || []).length;
  const classes = (selector.match(/\.[\w-]+|\[[^\]]+\]|:(?!:)[\w-]+/g) || []).length;
  const elements = (selector.replace(/\[[^\]]+\]|\([^)]*\)/g, '').match(/(^|[\s>+~])[a-z][\w-]*/gi) || []).length;

  return ids * 10000 + classes * 100 + elements;
}

/**
 * The value the compiled skin gives an element for one property, from the heaviest rule that matches it and
 * the last of those, with a rule inside a media query left out, as a phone draws it. A colour token comes
 * back as its name, such as on-accent.
 */
function valueOn(element: Element, property: string): string | undefined {
  let best: { weight: number; value: string } | undefined;

  COMPILED.walkRules((rule) => {
    if (rule.parent && rule.parent.type === 'atrule') {
      return;
    }

    const declaration = rule.nodes.filter((node) => node.type === 'decl' && node.prop === property).pop();

    if (!declaration || declaration.type !== 'decl') {
      return;
    }

    rule.selectors.filter((selector) => element.matches(selector)).forEach((selector) => {
      const weight = weightOf(selector);

      if (!best || weight >= best.weight) {
        best = { weight, value: declaration.value };
      }
    });
  });

  const token = best ? /var\(--sa-([\w-]+)\)/.exec(best.value) : null;

  return token ? token[1] : best ? best.value : undefined;
}

/** A switch as the settings rows draw one, lit or off, with the word the wearer reads on its fill. */
function switchPair(lit: boolean): ContrastPair {
  const { document } = new JSDOM(
    `<button data-part="switch" role="switch" aria-checked="${lit}"><span data-part="switch-track"></span><span data-part="switch-word">On</span></button>`
  ).window;
  const button = document.querySelector('[data-part=switch]');
  const word = document.querySelector('[data-part=switch-word]');

  return { ink: (word && valueOn(word, 'color')) || 'missing', ground: (button && valueOn(button, 'background')) || 'missing' };
}

describe('the LCARS skin', () => {
  /** A token the skin leaves out falls back on the shell's blue, which would show as a stray colour on a black page. */
  test('sets every colour token the shell has', () => {
    const colours = Object.entries(defaultTokens()).filter(([, value]) => /^(#|rgba?\()/.test(value));

    const result = colours.map(([name]) => name).filter((name) => !(name in TOKENS));

    expect(result).toEqual([]);
  });

  /** Help, row text, and the picked fill all read at 4.5 to 1, and every pill's edge stands out at 3 to 1. */
  test('passes every pair the shell draws, and its own', () => {
    const result = checkSkin(TOKENS, OWN_PAIRS);

    expect(result).toEqual([]);
  });

  /** Black words on a block too dark for them, such as a deeper cap colour, leave a tab's name unreadable. */
  test.each(TAB_PAIRS)('reads black on the tab block $ground', (pair) => {
    const result = checkSkin(TOKENS, [pair]);

    expect(result).toEqual([]);
  });

  /** A muted block too dark for black words leaves a size's name and its 12 px span unreadable in the sun. */
  test.each(SIZE_PAIRS)('reads black on the size block $ground', (pair) => {
    const result = checkSkin(TOKENS, [pair]);

    expect(result).toEqual([]);
  });

  /** The shell writes a setup's jobs in ink-2, near white, which reads at about 2.5 to 1 on a muted block. */
  test('writes the setup blocks\' jobs in the blocks\' black', () => {
    const { document } = new JSDOM('<button data-part="library-tab" aria-pressed="false"></button>').window;
    const tab = document.querySelector('[data-part=library-tab]');

    const result = tab && valueOn(tab, '--sa-ink-2');

    expect(result).toBe('var(--lcars-tab-ink)');
  });

  /** The lit switch's word was grey on Chrome Yellow, which nobody could read on Bars Fill In or Charts Grow. */
  test.each([true, false])('reads the switch word on its own fill while lit is %s', (lit) => {
    const result = checkSkin(TOKENS, [switchPair(lit)]);

    expect(result).toEqual([]);
  });
});
