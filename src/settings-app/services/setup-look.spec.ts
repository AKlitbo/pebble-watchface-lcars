/**
 * Specs for a look and the facts about a layout it depends on.
 *
 * The migration finds the Day setup by comparing looks, so what is worth pinning is which differences
 * count: a mirror saved as a switch or in the pick is the same look, gauges a layout never draws do not
 * count, and a look read from a code and written back is the same text, or each save would change the
 * role codes the watch holds.
 */

import { describe, test, expect } from 'vitest';
import { decodeSetup, encodeSetup } from './codec';
import { familyOf, lookOf, mirrorFamilyOf, sameLook, setupOf } from './setup-look';
import type { Look } from './setup-look';
import { LAYOUT_KLINGON_ORBIT, LAYOUT_ROMULAN_TRANSPORTER, LAYOUT_TRANSPORTER } from '../models/geometry';

/** A look from its code. */
function look(code: string): Look {
  const setup = decodeSetup(code);

  if (!setup) {
    throw new Error('the code ' + code + ' does not read');
  }

  return lookOf(setup);
}

describe('lookOf and setupOf', () => {
  /** The role codes are the watch's, so a code read and written back has to be the same text. */
  test.each([
    '0,0,0,72,64,72|23,20,0,1',
    '21,12,0,72,64,72|84,20,20,20,23,20,0,1,85,20,20,20',
    '7,3,1,69,64,72|23,20,0,1,52,20,20,20',
    '26,12,0,72,64,72|23,20,0,1',
  ])('writes %s back as the same text', (code) => {
    const parts = decodeSetup(code);

    const result = parts ? encodeSetup(setupOf(lookOf(parts))) : '';

    expect(result).toBe(code);
  });
});

describe('sameLook', () => {
  /** A mirror saved as the family's switch and one saved in the pick draw the same, so they have to match. */
  test('matches a mirrored look however the mirror was saved', () => {
    const fromCode = look('1,0,0,72,64,72|23,20,0,1');
    const fromKeys = Object.assign(look('0,0,0,72,64,72|23,20,0,1'), { mirrored: true });

    const result = sameLook(fromCode, fromKeys);

    expect(result).toBe(true);
  });

  /** A Stardate look draws no gauges, so gauges saved differently must not make two copies of one look. */
  test('matches looks that differ only in gauges the layout does not draw', () => {
    const result = sameLook(look('0,0,0,72,64,72|23,20,0,1'), look('0,0,0,70,70,70|23,20,0,1'));

    expect(result).toBe(true);
  });

  /** Transporter draws its gauges, so a different gauge is a different look. */
  test('tells apart Transporter looks with different gauges', () => {
    const result = sameLook(look('6,0,0,72,64,72|23,20,0,1,52,20,20,20'), look('6,0,0,69,64,72|23,20,0,1,52,20,20,20'));

    expect(result).toBe(false);
  });

  /** A Transporter has no mirrored frame, so an odd pick on one draws the same as the even one. */
  test('matches an odd Transporter pick with the plain one', () => {
    const result = sameLook(look('7,0,0,72,64,72|23,20,0,1,52,20,20,20'), look('6,0,0,72,64,72|23,20,0,1,52,20,20,20'));

    expect(result).toBe(true);
  });

  /** One panel moved is a different face on the wrist. */
  test('tells apart looks with one panel moved', () => {
    const result = sameLook(look('0,0,0,72,64,72|23,20,0,1'), look('0,0,0,72,64,72|23,20,1,0'));

    expect(result).toBe(false);
  });
});

describe('the families', () => {
  /** Romulan Transporter edits Klingon Transporter's six panels, so its setups have to share them. */
  test('puts Romulan Transporter in Klingon Transporter\'s family', () => {
    const result = familyOf(LAYOUT_ROMULAN_TRANSPORTER);

    expect(result).toBe('klingonTransporter');
  });

  /** The Orbits have the Stardate layout's four panels. */
  test('puts the Orbits in the Stardate family', () => {
    const result = familyOf(LAYOUT_KLINGON_ORBIT);

    expect(result).toBe('stardate');
  });

  /** Transporter's gauges run down both sides, so it has no Mirrored switch to write. */
  test('gives Transporter no Mirrored switch', () => {
    const result = mirrorFamilyOf(LAYOUT_TRANSPORTER);

    expect(result).toBeNull();
  });
});
