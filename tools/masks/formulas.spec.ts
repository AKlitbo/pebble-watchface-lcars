/**
 * Specs for LCARS's mask formulas.
 *
 * A mask file keeps each formula as a string, and the page paints from that string, so what is worth pinning
 * is that every kind reads back as what was written, that a role theme.h no longer has is refused rather than
 * painted as some other colour, that a soft edge over the frame takes each pixel's own frame colour, and that a
 * dimmed lamp block stays black where the frame leaves it black.
 */
import { describe, expect, test } from 'vitest';
import { evaluateFormula, formatFormula, parseFormula, readsFrame, rgbOfHex, type Look } from './formulas.ts';
import { themeLook } from './formulas.ts';

/** Classic on a Klingon layout, over a frame of two pixels, Picton Blue then black. */
function classicOver(frame: number[]): Look {
  return { ...themeLook(0, 'klingon'), frame: Uint8Array.from(frame) };
}

describe('parseFormula', () => {
  /** A formula that read back as another would paint every pixel it names in the wrong colour. */
  test.each(['F', 't:bar_cap', 'c:off_word', '#3f', 't:panel_accent/#00@1', 'c:mark/F@2', '#00/F@1', 'F~c:unlit'])('reads %s back as written', (text) => {
    const result = formatFormula(parseFormula(text));

    expect(result).toBe(text);
  });

  /** A role renamed in theme.h would otherwise paint its pixels in whatever the page took the name for. */
  test.each(['t:bar_glow', 'c:label_color', '#40', 'F/F@3', 'F~t:bar_cap'])('refuses %s', (text) => {
    expect(() => parseFormula(text)).toThrow();
  });
});

describe('evaluateFormula', () => {
  /** Classic's Klingon word is its label colour, Chrome Yellow, as theme.c's culture colours give it. */
  test('paints a culture role in the theme the look is for', () => {
    const result = evaluateFormula(parseFormula('c:word'), classicOver([0x1b, 0]), 0);

    expect(result).toBe(rgbOfHex(0xffaa00));
  });

  /** A mark's soft edge over the frame has to blend into the frame under that pixel, not the one beside it. */
  test('blends over each pixel of the frame on its own', () => {
    const look = classicOver([0x1b, 0x00]);
    const edge = parseFormula('#3f/F@1');

    const result = [evaluateFormula(edge, look, 0), evaluateFormula(edge, look, 1)];

    expect(result).toEqual([0x2b, 0x15]);
  });

  /**
   * A dark Klingon lamp repaints its block only where the frame colours it, so a theme that leaves the block
   * black has to keep it black rather than show the unlit colour there.
   */
  test('dims the frame only where it has a colour', () => {
    const look = classicOver([0x1b, 0x00]);
    const dimmed = parseFormula('F~c:unlit');

    const result = [evaluateFormula(dimmed, look, 0), evaluateFormula(dimmed, look, 1)];

    expect(result).toEqual([0x15, 0x00]);
  });

  /** The decoder matches a formula that reads the frame pixel by pixel, so one that reads it has to say so. */
  test.each([
    ['F', true],
    ['c:mark/F@2', true],
    ['#00/F@1', true],
    ['F~c:unlit', true],
    ['t:bar_cap/#00@1', false],
    ['c:word', false],
  ])('says whether %s reads the frame', (text, expected) => {
    const result = readsFrame(parseFormula(text));

    expect(result).toBe(expected);
  });
});
