/**
 * The saved settings the model's specs read, and a short way to show what a part holds.
 *
 * Each file in exports/ is the phone's saved settings as JSON, the same text the Clay page keeps. The
 * ones named synthetic-* are made by hand in the forms the 2.1.1 Clay page saves, one for each state
 * the Clay migration has to get right. Real exports from a phone go beside them under their own names,
 * with the names and places swapped for made up ones, and the round trip specs pick them up.
 */

import { readFileSync, readdirSync } from 'node:fs';
import { fileURLToPath } from 'node:url';
import type { LibraryPanel } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import type { LcarsFace } from '../models/doc';
import { codeOf } from '../services/setup-look';

const EXPORTS = fileURLToPath(new URL('./exports/', import.meta.url));

/** One setup as a spec writes it out: its name and its code. */
export interface ShownSetup {
  name: string;
  code: string;
}

/** A part as a spec writes it out: every setup by name and code, and the three jobs. */
export interface Shown {
  setups: (ShownSetup | null)[];
  day: number;
  night: number;
  quiet: number;
}

/**
 * Every saved settings file in exports/, by name without the .json.
 *
 * @return The names, in order.
 */
export function exportNames(): string[] {
  return readdirSync(EXPORTS)
    .filter((file) => file.endsWith('.json'))
    .map((file) => file.replace(/\.json$/, ''))
    .sort();
}

/**
 * One saved settings file.
 *
 * @param name The file's name without the .json, such as synthetic-daily.
 * @return The settings by key, as the phone keeps them.
 */
export function loadExport(name: string): Record<string, unknown> {
  return JSON.parse(readFileSync(EXPORTS + name + '.json', 'utf8'));
}

/**
 * A part written out the way a spec compares it, each setup as its name and its code.
 *
 * @param face The part.
 * @return The setups and the three jobs.
 */
export function shown(face: LcarsFace): Shown {
  return {
    setups: face.setups.map((setup) => (setup ? { name: setup.name, code: codeOf(setup.look) } : null)),
    day: face.day,
    night: face.night,
    quiet: face.quiet,
  };
}

/**
 * A plugin panel reading a made up home hub's living room, at a size, with no watch number yet.
 *
 * @param id The library id.
 * @param size The panel's size.
 * @param fields The fields it reads, the temperature alone unless given.
 * @return The panel.
 */
export function hubPanel(id: string, size: LibraryPanel['size'] = '1x2', fields: string[] = ['temperature']): LibraryPanel {
  return {
    id,
    name: 'Panel ' + id,
    size,
    style: 'big',
    header: 'name',
    ownText: '',
    colours: { accent: 'theme', value: 'theme', icon: 'theme', sub: 'theme', background: 'theme' },
    border: true,
    from: { plugin: { uuid: '8a3f4c2e-1d5b-4e7a-9c0f-2b6d8e4a1c3f', name: 'Home Hub' }, source: 'home/sensors', instance: { id: 'living', label: 'Living Room' }, fields },
  };
}
