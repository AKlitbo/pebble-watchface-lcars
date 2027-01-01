/**
 * Specs for the Day, Night, and Quiet Time jobs, and what each sends the watch.
 *
 * The watch wears the Day setup through the ordinary keys and the other two as setup codes, so every
 * job change ends on the wrist. What is worth pinning is that each job writes its setup's code, that
 * none writes the "no setup" marker, that an edit to a job's setup reaches its key, and that Day can
 * never be left with no setup.
 */

import { describe, test, expect } from 'vitest';
import { applyChange } from './apply';
import { convert } from './convert';
import type { LcarsFace } from './doc';
import { ROLE_NONE } from '../../../paf/plugins/settings/app/library/role-library';
import { writeFace } from './write';
import type { Settings } from './values';
import { loadExport } from '../testing/fixtures';

/** The everyday phone: Bridge on Setup 1 by day, the Classic Stardate on Setup 2 at night. */
function daily(): LcarsFace {
  return convert(loadExport('synthetic-daily')).face;
}

/** What a save sends for a part. */
function saved(face: LcarsFace): Settings {
  return writeFace(face) as Settings;
}

describe('the jobs', () => {
  /** Quiet Time on a setup has to send that setup's code, or the watch never switches into it. */
  test('writes the code of the setup Quiet Time goes to', () => {
    const face = daily();

    const result = applyChange(face, { type: 'role', role: 'quiet', setup: 0 });

    expect(saved(result.face).APPEARANCE_QUIET_SETUP).toBe('21,12,0,72,64,72|84,20,20,20,23,20,0,1,85,20,20,20');
  });

  /** Night on none sends the marker, since the watch ignores an empty code and would keep its last night look. */
  test('writes the marker for none when Night is taken off', () => {
    const face = daily();

    const result = applyChange(face, { type: 'role', role: 'night', setup: ROLE_NONE });

    expect(saved(result.face).APPEARANCE_NIGHT_SETUP).toBe('0');
  });

  /** An edit to the Night setup has to reach the Night key, or the watch keeps the look from before the edit. */
  test('writes an edit to the Night setup to its key', () => {
    const face = daily();

    const result = applyChange(face, { type: 'theme', setup: 1, theme: 9 });

    expect(saved(result.face).APPEARANCE_NIGHT_SETUP).toBe('0,9,0,72,64,72|23,20,0,1');
  });

  /** Day on another setup puts that look on the watch by day, through the ordinary keys. */
  test('rewrites the ordinary keys when Day goes to another setup', () => {
    const face = daily();

    const result = applyChange(face, { type: 'role', role: 'day', setup: 1 });

    expect([saved(result.face).APPEARANCE_LAYOUT, saved(result.face).APPEARANCE_THEME, saved(result.face).APPEARANCE_MIRROR_STARDATE]).toEqual(['0', '0', false]);
  });

  /** A cleared setup has no look to wear, so a job on it goes to none rather than pointing at nothing. */
  test('takes Night off a setup that is cleared', () => {
    const face = daily();

    const result = applyChange(face, { type: 'clearSetup', setup: 1 });

    expect([result.face.setups[1], result.face.night]).toEqual([null, ROLE_NONE]);
  });

  /** The watch always wears a Day setup, so Day can be handed on but never cleared or switched off. */
  test('refuses to clear the Day setup or give Day to none', () => {
    const face = daily();

    const cleared = applyChange(face, { type: 'clearSetup', setup: 0 });
    const result = applyChange(face, { type: 'role', role: 'day', setup: ROLE_NONE });

    expect([cleared.face, result.face]).toEqual([face, face]);
  });

  /** A job on an empty setup would point the watch at no look, so it is refused. */
  test('refuses a job on an empty setup', () => {
    const face = daily();

    const result = applyChange(face, { type: 'role', role: 'night', setup: 3 });

    expect(result.face).toBe(face);
  });
});
