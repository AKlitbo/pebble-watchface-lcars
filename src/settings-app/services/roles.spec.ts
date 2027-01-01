/**
 * Specs for the Day, Night, and Quiet Time jobs, and what each sends the watch.
 *
 * The watch wears the Day setup through the ordinary keys and the other two as setup codes, so every
 * job change ends on the wrist. What is worth pinning is that each job writes its setup's code, that an
 * edit to a job's setup reaches its key, and that Day on another setup rewrites the ordinary keys.
 */

import { describe, test, expect } from 'vitest';
import { applyChange } from './apply';
import { convert } from './convert';
import type { LcarsFace } from '../models/doc';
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
});
