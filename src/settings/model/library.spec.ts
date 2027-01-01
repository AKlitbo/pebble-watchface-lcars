/**
 * Specs for the saved setups library.
 *
 * The library is the only copy of a wearer's saved setups, and the Night and Quiet Time codes the
 * watch wears come out of it. What is worth pinning is that a damaged or missing library never
 * throws or keeps a role pointing at nothing, that an unassigned role sends the "no setup" marker,
 * and that a library lost on the phone comes back from the codes the watch still holds rather than
 * clearing them.
 */

import { describe, test, expect } from 'vitest';
import { NONE, SETUP_COUNT, readDay, readLibrary, rebuildFromCodes, roleCode, writeLibrary, writeLibraryWithDay } from './library';

// a mirrored Klingon Tactical in the Klingon theme, and the Stardate layout in Classic
const KLINGON = '21,12,0,72,64,72|84,20,20,20,23,20,0,1,85,20,20,20';
const STARDATE = '0,0,0,72,64,72|23,20,0,1';

describe('readLibrary', () => {
  /** A first run has no saved library, and the page still needs five empty rows to draw. */
  test('reads nothing saved as five empty rows with no roles', () => {
    const result = readLibrary('');

    expect(result.setups).toEqual([null, null, null, null, null]);
    expect([result.night, result.quiet]).toEqual([NONE, NONE]);
  });

  /** A damaged value must not stop the settings page building. */
  test('reads text that is not JSON as an empty library', () => {
    const result = readLibrary('{"setups": [');

    expect(result.setups.length).toBe(SETUP_COUNT);
  });

  /** A setups list that is not a list is dropped rather than read as rows. */
  test('reads a setups value that is not a list as empty rows', () => {
    const result = readLibrary('{"setups": "21,12", "night": 0}');

    expect(result.setups[0]).toBeNull();
    expect(result.night).toBe(NONE);
  });

  /** A Night role pointing at an empty row would send nothing while the picker said otherwise. */
  test('takes a role off a row that holds no setup', () => {
    const result = readLibrary(JSON.stringify({ v: 1, setups: [null, { name: '', code: KLINGON }], night: 0, quiet: 1 }));

    expect(result.night).toBe(NONE);
    expect(result.quiet).toBe(1);
  });

  /** A row whose code does not read would load half a look, so it is emptied. */
  test('empties a row whose code does not read', () => {
    const result = readLibrary(JSON.stringify({ v: 1, setups: [{ name: 'Broken', code: '21,12|84' }] }));

    expect(result.setups[0]).toBeNull();
  });

  /** A row holding numbers where text belongs must not throw while the page builds. */
  test('empties a row whose code is not text, and drops a name that is not text', () => {
    const result = readLibrary(JSON.stringify({ v: 1, setups: [{ name: 'Day', code: 21 }, { name: 7, code: KLINGON }] }));

    expect(result.setups[0]).toBeNull();
    expect(result.setups[1]).toEqual({ name: '', code: KLINGON });
  });

  /** A library saved by a later version still gives back the rows this one understands. */
  test('reads a later version for the rows it understands', () => {
    const result = readLibrary(JSON.stringify({ v: 9, setups: [{ name: 'Night', code: KLINGON, extra: true }], night: 0 }));

    expect(result.setups[0]).toEqual({ name: 'Night', code: KLINGON });
    expect(result.night).toBe(0);
  });

  /** What the page writes reads back the same, or a save would change the setups by itself. */
  test('reads back what it writes', () => {
    const library = readLibrary(JSON.stringify({ v: 1, setups: [{ name: 'Night', code: KLINGON }, null, { name: '', code: STARDATE }], night: 0, quiet: 2 }));

    const result = readLibrary(writeLibrary(library));

    expect(result).toEqual(library);
  });
});

describe('roleCode', () => {
  /** The watch wears the row a role names. */
  test('gives the code of the row a role names', () => {
    const library = readLibrary(JSON.stringify({ v: 1, setups: [{ name: '', code: KLINGON }], night: 0 }));

    const result = roleCode(library, library.night);

    expect(result).toBe(KLINGON);
  });

  /** No role sends the marker, since the watch ignores an empty string and would keep the old setup. */
  test('gives the no setup marker for a role with no row', () => {
    const result = roleCode(readLibrary(''), NONE);

    expect(result).toBe('0');
  });
});

describe('rebuildFromCodes', () => {
  /**
   * The phone lost its saved settings, so the library is empty, but the watch sent its Night and Quiet
   * Time codes back. Publishing the empty library would clear both from the watch.
   */
  test('brings back a row for each code the watch still wears', () => {
    const result = rebuildFromCodes(readLibrary(''), KLINGON, STARDATE);

    expect(result.setups[0]).toEqual({ name: '', code: KLINGON });
    expect(result.setups[1]).toEqual({ name: '', code: STARDATE });
    expect([result.night, result.quiet]).toEqual([0, 1]);
  });

  /** The same look for both roles comes back as one row, not two copies of it. */
  test('keeps one row when both roles wear the same look', () => {
    const result = rebuildFromCodes(readLibrary(''), KLINGON, KLINGON);

    expect(result.setups[1]).toBeNull();
    expect([result.night, result.quiet]).toEqual([0, 0]);
  });

  /** A library with a row in it is the wearer's own, so the codes never change it. */
  test('leaves a library with any row alone', () => {
    const library = readLibrary(JSON.stringify({ v: 1, setups: [null, null, { name: 'Day', code: STARDATE }] }));

    const result = rebuildFromCodes(library, KLINGON, '0');

    expect(result).toEqual(library);
  });

  /** A fresh install sends "0" for both, which brings back nothing. */
  test('brings back nothing from the no setup marker', () => {
    const result = rebuildFromCodes(readLibrary(''), '0', '0');

    expect(result.setups).toEqual([null, null, null, null, null]);
  });
});

describe('readDay', () => {
  /** A version 1 library has no Day row, and reading one in would give Day to a row that never had it. */
  test('reads no Day row from a version 1 library', () => {
    const raw = JSON.stringify({ v: 1, setups: [{ name: '', code: STARDATE }, null, null, null, null], day: 0, night: -1, quiet: -1 });

    const result = readDay(raw, readLibrary(raw));

    expect(result).toBe(NONE);
  });

  /** A version 2 library names its Day row, which keeps the job while it still matches the watch. */
  test('reads the Day row a version 2 library names', () => {
    const raw = JSON.stringify({ v: 2, setups: [{ name: '', code: STARDATE }, { name: '', code: KLINGON }, null, null, null], day: 1, night: -1, quiet: -1 });

    const result = readDay(raw, readLibrary(raw));

    expect(result).toBe(1);
  });

  /** A Day row that is empty or past the rows names no look, so the migration has to find Day again. */
  test.each([[3], [9], ['1x']])('reads a Day row of %j that holds no setup as none', (day) => {
    const raw = JSON.stringify({ v: 2, setups: [{ name: '', code: STARDATE }, null, null, null, null], day, night: -1, quiet: -1 });

    const result = readDay(raw, readLibrary(raw));

    expect(result).toBe(NONE);
  });
});

describe('writeLibraryWithDay', () => {
  /** A 2.1.1 page reads the rows and both roles of what this writes, so version 1's fields keep their names. */
  test('writes version 2 with the Day row beside version 1\'s fields', () => {
    const library = readLibrary(JSON.stringify({ v: 1, setups: [{ name: 'Bridge', code: KLINGON }, null, null, null, null], night: 0, quiet: -1 }));

    const result = writeLibraryWithDay(library, 0);

    expect(result).toBe('{"v":2,"setups":[{"name":"Bridge","code":"' + KLINGON + '"},null,null,null,null],"day":0,"night":0,"quiet":-1}');
  });

  /** After a downgrade the Clay page reads a version 2 library as it always did, rows and roles intact. */
  test('reads back on the Clay page with its rows and roles', () => {
    const library = readLibrary(JSON.stringify({ v: 1, setups: [{ name: 'Bridge', code: KLINGON }, { name: '', code: STARDATE }, null, null, null], night: 1, quiet: 0 }));

    const result = readLibrary(writeLibraryWithDay(library, 0));

    expect(result).toEqual(library);
  });
});
