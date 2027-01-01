/**
 * Specs for the Clay migration: what the first open of the settings app makes of a 2.1.1 phone's saved
 * setups.
 *
 * A wrong match changes what the watch shows on the wearer's first unrelated save, so each state the
 * conversion meets is pinned against a literal library: which setup holds Day, every name, every code,
 * and both roles. The saved settings come from testing/exports/, one file a state.
 */

import { describe, test, expect } from 'vitest';
import { convert, readDayKeys } from './convert';
import { NONE } from './library';
import { loadExport, shown } from '../testing/fixtures';

// the panels each family starts on, as setup codes list them
const STARDATE = '23,20,0,1';
const TACTICAL = '84,20,20,20,23,20,0,1,85,20,20,20';
const WEATHER_TACTICAL = '86,21,20,22,52,20,20,20,87,9,20,10';

// the default look, Stardate in Classic, as its code
const CLASSIC = '0,0,0,72,64,72|' + STARDATE;
// a mirrored Klingon Tactical in the Klingon theme
const BRIDGE = '21,12,0,72,64,72|' + TACTICAL;

describe('convert', () => {
  /** A wearer's everyday phone: the row holding the watch's look takes Day and nothing else moves. */
  test('gives Day to the saved setup that holds the day look', () => {
    const values = loadExport('synthetic-daily');

    const result = convert(values);

    expect(shown(result.face)).toEqual({
      setups: [{ name: 'Bridge', code: BRIDGE }, { name: '', code: CLASSIC }, null, null, null],
      day: 0,
      night: 1,
      quiet: NONE,
    });
  });

  /** Five saved rows and both roles is the fullest library 2.1.1 can hold, and every row has to come through. */
  test('keeps five saved setups and both roles while Day finds its own', () => {
    const values = loadExport('synthetic-tactical-roles');

    const result = convert(values);

    expect(shown(result.face)).toEqual({
      setups: [
        { name: 'Night Watch', code: '13,12,1,72,64,72|' + STARDATE },
        { name: 'Engineering', code: '5,9,0,72,64,64|23,20,0,1,9,10' },
        { name: 'Weather', code: '3,3,0,72,64,72|' + WEATHER_TACTICAL },
        { name: '', code: '6,7,0,69,64,72|23,20,0,1,52,20,20,20' },
        { name: 'Quiet', code: '8,4,0,72,64,72|23,20,9,0,1,10' },
      ],
      day: 2,
      night: 0,
      quiet: 4,
    });
  });

  /** A look saved in no row would be lost the moment the wearer edits a saved setup, so it gets a row of its own. */
  test('puts a day look saved in no row into the first empty setup', () => {
    const values = loadExport('synthetic-unsaved-look');

    const result = convert(values);

    expect(shown(result.face)).toEqual({
      setups: [{ name: 'Bridge', code: BRIDGE }, { name: '', code: CLASSIC }, { name: '', code: '4,7,0,72,64,64|23,20,0,1,9,10' }, null, null],
      day: 2,
      night: NONE,
      quiet: NONE,
    });
    expect(result.replaced).toBe(NONE);
  });

  /**
   * Six looks for five setups. The watch's day look wins over the last saved setup with no job, so the
   * watch never changes and the Night and Quiet Time setups are never the one lost.
   */
  test('writes the day look over the last setup with no job when all five are full', () => {
    const values = loadExport('synthetic-five-full');

    const result = convert(values);

    expect(shown(result.face)).toEqual({
      setups: [
        { name: 'Tactical', code: '2,1,0,72,64,72|' + TACTICAL },
        { name: 'Night', code: '0,12,0,72,64,72|' + STARDATE },
        { name: '', code: '4,0,0,72,64,58|23,20,0,1,9,10' },
        { name: '', code: '0,9,0,72,64,72|29,0,20,1' },
        { name: 'Quiet', code: '12,12,0,72,64,72|' + STARDATE },
      ],
      day: 3,
      night: 1,
      quiet: 4,
    });
    expect(result.replaced).toBe(3);
  });

  /** With Night on the last setup, the one before it is the last with no job, so Night's look survives. */
  test('passes over a Night setup in the last place when all five are full', () => {
    const values = loadExport('synthetic-five-full');
    const library = JSON.parse(values.APPEARANCE_SETUPS as string);

    library.night = 4;
    library.quiet = 2;
    values.APPEARANCE_SETUPS = JSON.stringify(library);

    const result = convert(values);

    expect(result.replaced).toBe(3);
    expect([result.face.day, result.face.night, result.face.quiet]).toEqual([3, 4, 2]);
  });

  /**
   * The Night row is the day look with its mirror saved in the pick and the gauges a Stardate never
   * draws saved differently. It is one look, so it is one setup with both jobs, or an edit by day would
   * not reach the night look the wearer thinks is the same.
   */
  test('gives Day and Night to one setup when the Night row is the day look', () => {
    const values = loadExport('synthetic-night-is-day');

    const result = convert(values);

    expect(shown(result.face)).toEqual({
      setups: [{ name: 'Mine', code: '1,0,0,70,70,70|' + STARDATE }, null, null, null, null],
      day: 0,
      night: 0,
      quiet: NONE,
    });
  });

  /** A damaged row or a role on an empty row must not throw on open or leave a role pointing nowhere. */
  test('empties a row whose code does not read and takes its role away', () => {
    const values = loadExport('synthetic-broken-library');

    const result = convert(values);

    expect(shown(result.face)).toEqual({
      setups: [{ name: 'Good', code: '6,1,0,72,64,72|23,20,0,1,52,20,20,20' }, { name: '', code: CLASSIC }, null, null, null],
      day: 1,
      night: NONE,
      quiet: NONE,
    });
  });

  /** After a Pebble app reinstall the watch still wears its Night and Quiet Time looks, and the page has to show them. */
  test('brings back a row for each role code when the library is lost', () => {
    const values = loadExport('synthetic-lost-library');

    const result = convert(values);

    expect(shown(result.face)).toEqual({
      setups: [{ name: '', code: '13,12,0,72,64,72|' + STARDATE }, { name: '', code: '18,14,0,72,64,72|' + STARDATE }, { name: '', code: CLASSIC }, null, null],
      day: 2,
      night: 0,
      quiet: 1,
    });
  });

  /** The page shows the library's row, so the watch has to be sent that row's look rather than the stale key. */
  test('keeps the library\'s Night row when its key holds another code', () => {
    const values = loadExport('synthetic-role-key-disagrees');

    const result = convert(values);

    expect(shown(result.face)).toEqual({
      setups: [{ name: '', code: '0,1,0,72,64,72|' + STARDATE }, { name: '', code: CLASSIC }, null, null, null],
      day: 1,
      night: 0,
      quiet: NONE,
    });
  });

  /**
   * A backup that brought only some keys leaves the library's Day setup out of step with what the watch
   * wears. The watch is the truth, so the Day setup takes the look of the ordinary keys and keeps its name.
   */
  test('gives a version 2 Day setup the look the ordinary keys hold', () => {
    const values = loadExport('synthetic-v2-day-out-of-step');

    const result = convert(values);

    expect(shown(result.face)).toEqual({
      setups: [{ name: 'Day', code: '0,7,0,72,64,72|' + STARDATE }, { name: 'Night', code: '12,12,0,72,64,72|' + STARDATE }, null, null, null],
      day: 0,
      night: 1,
      quiet: NONE,
    });
  });

  /** A version 2 Day setup that also holds Night keeps its look, so the night look on the watch does not change. */
  test('leaves a version 2 Day setup that holds Night and finds the day look a setup of its own', () => {
    const values = loadExport('synthetic-v2-day-out-of-step');
    const library = JSON.parse(values.APPEARANCE_SETUPS as string);

    library.day = 1;
    values.APPEARANCE_SETUPS = JSON.stringify(library);

    const result = convert(values);

    expect(shown(result.face).setups[1]).toEqual({ name: 'Night', code: '12,12,0,72,64,72|' + STARDATE });
    expect([result.face.day, result.face.night]).toEqual([2, 1]);
  });

  /** A version 2 library a 2.1.1 page wrote back has lost its Day row, and the page must still open with one. */
  test('finds Day again in a library a Clay page wrote back without it', () => {
    const values = loadExport('synthetic-v2-lost-day');

    const result = convert(values);

    expect(shown(result.face)).toEqual({
      setups: [{ name: '', code: CLASSIC }, { name: 'Tac', code: '2,3,0,72,64,72|' + TACTICAL }, null, null, null],
      day: 1,
      night: 0,
      quiet: NONE,
    });
  });

  /** A version 2 Day setup that still matches the ordinary keys keeps the job, even when an earlier setup matches too. */
  test('keeps a version 2 Day setup that still matches over an earlier copy', () => {
    const values = loadExport('synthetic-daily');

    values.APPEARANCE_SETUPS = JSON.stringify({ v: 2, setups: [{ name: 'Bridge', code: BRIDGE }, { name: 'Copy', code: BRIDGE }, null, null, null], day: 1, night: -1, quiet: -1 });

    const result = convert(values);

    expect(result.face.day).toBe(1);
  });

  /** A fresh install opens on the default look as Setup 1 with Day, or the page has no Day setup to draw. */
  test('opens a fresh install on the default look in the first setup', () => {
    const values = loadExport('synthetic-fresh-install');

    const result = convert(values);

    expect(shown(result.face)).toEqual({ setups: [{ name: '', code: CLASSIC }, null, null, null, null], day: 0, night: NONE, quiet: NONE });
  });
});

describe('readDayKeys', () => {
  /** A phone last saved by 1.x keeps the mirror in the pick, and losing it would flip the watch on the first save. */
  test('reads an odd pick as its plain layout mirrored', () => {
    const values = loadExport('synthetic-odd-pick');

    const result = readDayKeys(values);

    expect([result.look.layout, result.look.mirrored]).toEqual([1, true]);
  });

  /** The watch reads a pick past the layouts as Stardate, so the page must too or the two disagree. */
  test('reads a pick, theme, and labels past their choices as the watch does', () => {
    const values = loadExport('synthetic-past-layouts');

    const result = readDayKeys(values);

    expect([result.look.layout, result.look.mirrored, result.look.theme, result.look.labels, result.look.gaugeLeft]).toEqual([0, false, 0, 0, 72]);
  });

  /** One set of settings serves both watches, so a round watch's Orbit has to survive an open from a square one. */
  test('keeps an Orbit pick as Orbit', () => {
    const values = loadExport('synthetic-orbit-round');

    const result = readDayKeys(values);

    expect(result.look.layout).toBe(13);
  });

  /** The square watch has the sensor, so a heart rate or HRV pick stays saved whichever watch the page opens from. */
  test('keeps heart rate and HRV picks as they are', () => {
    const values = loadExport('synthetic-heart-round');

    const result = readDayKeys(values);

    expect(result.look.panels).toEqual([0, 20, 97, 20, 23, 20, 0, 1, 85, 20, 20, 20]);
  });

  /** A key the phone never saved must read as the watch's default, or the first save empties the watch. */
  test('reads keys never saved as their defaults', () => {
    const values = loadExport('synthetic-never-saved');

    const result = readDayKeys(values);

    expect(result.look).toEqual({ layout: 3, mirrored: false, theme: 1, labels: 0, gaugeLeft: 72, gaugeRight: 64, core: 72, panels: [23, 20, 0, 1, 52, 20, 20, 20] });
  });

  /** A list that is short, long, or damaged is read from the front as the watch reads it, so no panel jumps cells. */
  test('reads damaged panel lists the way the watch does', () => {
    const values = loadExport('synthetic-dirty-lists');

    const result = readDayKeys(values);

    expect(result.families).toEqual({
      stardate: [23, 20, 0, 1],
      tactical: [84, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20],
      engineering: [23, 20, 0, 1, 9, 10],
      transporter: [20, 20, 20, 20, 20, 20, 20, 20],
      klingonTransporter: [20, 20, 20, 20, 20, 20],
    });
  });

  /** A wrapped value or a number kept as text must read as the same choice, or a select reads as unset. */
  test('reads wrapped values and numbers in any form', () => {
    const values = loadExport('synthetic-wrapped');

    const result = readDayKeys(values);

    expect(result.look).toEqual({ layout: 3, mirrored: false, theme: 9, labels: 1, gaugeLeft: 69, gaugeRight: 65, core: 72, panels: [23, 20, 0, 1, 53, 20, 20, 20] });
    expect(result.mirrors).toEqual({ stardate: true, tactical: false, engineering: false });
  });
});
