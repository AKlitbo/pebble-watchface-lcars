/**
 * Specs for the setup code, one whole look as the text the watch and the settings page both read.
 *
 * The page writes these codes and the watch reads them in look.c, which has no host spec of its own.
 * The literal codes here are the examples both sides are checked against, so the panel counts per
 * layout family and the refusal of a damaged code are what is worth pinning. A code the watch half
 * reads would draw a layout with another layout's panels.
 */

import { describe, test, expect } from 'vitest';
import { NO_SETUP, cleanName, decodeSetup, encodeSetup, nameFor, panelCountFor } from './codec';

// a mirrored Klingon Tactical in the Klingon theme, with the clock, Sensors, and the stardate placed
const KLINGON_TACTICAL_MIRRORED = '21,12,0,72,64,72|84,20,20,20,23,20,0,1,85,20,20,20';

// the Stardate layout in Classic with its four panels: Sensors, empty, heart rate, and steps
const STARDATE_CLASSIC = '0,0,0,72,64,72|23,20,0,1';

describe('encodeSetup', () => {
  /** The watch reads the pick, the theme, the labels, the gauges, and the core in that order, then the panels. */
  test('writes the look in the order the watch reads it', () => {
    const setup = { pick: 21, theme: 12, labels: 0, gaugeLeft: 72, gaugeRight: 64, core: 72, panels: [84, 20, 20, 20, 23, 20, 0, 1, 85, 20, 20, 20] };

    const result = encodeSetup(setup);

    expect(result).toBe(KLINGON_TACTICAL_MIRRORED);
  });
});

describe('decodeSetup', () => {
  /** A code read back has to be the same look, or a saved Night setup would come back changed. */
  test('reads a mirrored Klingon Tactical code back to the same look', () => {
    const result = decodeSetup(KLINGON_TACTICAL_MIRRORED);

    expect(result).toEqual({ pick: 21, theme: 12, labels: 0, gaugeLeft: 72, gaugeRight: 64, core: 72, panels: [84, 20, 20, 20, 23, 20, 0, 1, 85, 20, 20, 20] });
  });

  /** Stardate keeps four panels, so a code carrying four is whole. */
  test('reads a Stardate code with its four panels', () => {
    const result = decodeSetup(STARDATE_CLASSIC);

    expect(result?.panels).toEqual([23, 20, 0, 1]);
  });

  /** A Stardate pick with Tactical's twelve panels would draw the wrong layout's panels, so it is refused. */
  test('refuses a code whose panel count does not match its layout', () => {
    const result = decodeSetup('0,0,0,72,64,72|84,20,20,20,23,20,0,1,85,20,20,20');

    expect(result).toBeNull();
  });

  /** A theme past the fifteen would load no frame on the watch. */
  test('refuses a code with a theme past the last one', () => {
    const result = decodeSetup('0,15,0,72,64,72|23,20,0,1');

    expect(result).toBeNull();
  });

  /** A pick past the twenty four would read as some other layout. */
  test('refuses a code with a pick past the last one', () => {
    const result = decodeSetup('30,0,0,72,64,72|23,20,0,1');

    expect(result).toBeNull();
  });

  /** A panel the catalogue has no readout for would draw as an empty labelled panel. */
  test('refuses a code with a panel past the catalogue', () => {
    const result = decodeSetup('0,0,0,72,64,72|23,20,0,108');

    expect(result).toBeNull();
  });

  /** A code cut short in the middle of a save is refused whole rather than read as half a look. */
  test('refuses a code cut short', () => {
    const result = decodeSetup('21,12,0,72,64,72|84,20,20');

    expect(result).toBeNull();
  });

  /** The marker for no setup, and an empty store, both read as no setup. */
  test.each([NO_SETUP, '', undefined])('reads %s as no setup', (code) => {
    const result = decodeSetup(code);

    expect(result).toBeNull();
  });

  /**
   * Picks 7, 9, and 15 are a Transporter's odd neighbours and draw unmirrored on the watch today. They
   * are valid picks, so a setup holding one has to load.
   */
  test.each([
    [7, '7,0,0,72,64,72|20,20,20,20,20,20,20,20'],
    [9, '9,0,0,72,64,72|20,20,20,20,20,20'],
    [15, '15,0,0,72,64,72|20,20,20,20,20,20'],
  ])('keeps pick %i', (pick, code) => {
    const result = decodeSetup(code);

    expect(result?.pick).toBe(pick);
  });
});

describe('panelCountFor', () => {
  /** Each family's panel count, which the watch has to agree with to read a code. */
  test.each([
    [0, 4], [2, 12], [4, 6], [6, 8], [8, 6], [14, 6], [20, 12], [24, 4], [26, 4], [28, 4],
  ])('pick %i carries %i panels', (pick, count) => {
    const result = panelCountFor(pick);

    expect(result).toBe(count);
  });
});

describe('nameFor', () => {
  /**
   * A setup with no name of its own shows its layout, its mirror, and its theme, by the name the theme
   * picker gives that theme beside a Klingon layout, or the row and the picker would disagree.
   */
  test('names a Klingon setup with the theme name the picker uses beside it', () => {
    const result = nameFor(decodeSetup(KLINGON_TACTICAL_MIRRORED)!);

    expect(result).toBe('Klingon Tactical Mirrored, Klingon');
  });

  /** Beside a Starfleet layout the theme keeps its replica name, as the picker shows it there. */
  test('keeps the replica name beside a Starfleet layout', () => {
    const result = nameFor(decodeSetup('2,12,0,72,64,72|84,20,20,20,23,20,0,1,85,20,20,20')!);

    expect(result).toBe('Tactical, Klingon Replica');
  });
});

describe('cleanName', () => {
  /** A long name would make a save too big for the watch's inbox, which then drops the whole save. */
  test('cuts a name to twenty four characters', () => {
    const result = cleanName('  Starfleet Command by Night Shift  ');

    expect(result).toBe('Starfleet Command by Nig');
  });
});
