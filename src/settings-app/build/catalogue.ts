/**
 * Every readout the Build page offers, with what the palette and the plugin warnings need to know of it:
 * its name, its shape, the group chip it sits under, the plugin it reads, and the stem its pictures are
 * filed under.
 *
 * The ids and names come from readouts.ts and the rest from module-meta, so a readout is described in one
 * place. Empty is left out, since clearing a panel is what dragging it off the watch does.
 */

import moduleMeta from './module-meta';
import type { LcarsModuleMeta } from './module-meta';
import { ID_EMPTY, shapeOf } from '../model/geometry';
import type { Shape } from '../model/geometry';
import { BIG_PANELS, OPS_OPTIONS } from './readouts';

/** A kind of data a readout can read from a Pebble app plugin. */
export type PluginKind = NonNullable<LcarsModuleMeta['plugin']>;

/** One readout as the Build page knows it. */
export interface Readout {
  id: number;
  /** Its name as the Clay page lists it, with the bar's word in brackets, such as Humidity (ATMOS). */
  label: string;
  /** Its name without the bar's word, which a tile and a sheet show. */
  name: string;
  shape: Shape;
  /** The group chip it sits under, or Other for one module-meta has no row for. */
  group: string;
  plugin?: PluginKind;
  /** Its pictures' file stem, such as humidity, or empty for one with no pictures. */
  slug: string;
  /** Its emoji and tint, which stand in while its picture is missing. */
  icon: string;
  tint: string;
}

/** The group a readout sits under when module-meta has no row for it. */
export const OTHER_GROUP = 'Other';

/**
 * A readout's label without the bar's word in brackets, so a warning reads "Now Playing needs a music
 * plugin" rather than naming the bar's label too.
 *
 * @param label The readout's label.
 * @return The label up to its bracketed word.
 */
export function plainName(label: string): string {
  return label.replace(/\s*\([^)]*\)\s*$/, '');
}

/** Every readout but Empty, the big ones first, as the Clay page orders them. */
export const READOUTS: Readout[] = [...BIG_PANELS, ...OPS_OPTIONS]
  .filter((option) => option.value !== ID_EMPTY)
  .map((option) => {
    const meta: LcarsModuleMeta | undefined = moduleMeta[option.label];
    const readout: Readout = {
      id: option.value,
      label: option.label,
      name: plainName(option.label),
      shape: shapeOf(option.value),
      group: meta ? meta.group : OTHER_GROUP,
      slug: meta && meta.slug ? meta.slug : '',
      icon: meta && meta.icon ? meta.icon : '·',
      tint: meta && meta.blockColor ? meta.blockColor : '#999999',
    };

    if (meta && meta.plugin) {
      readout.plugin = meta.plugin;
    }

    return readout;
  });

const BY_ID = new Map(READOUTS.map((readout) => [readout.id, readout]));

/**
 * A readout by its id.
 *
 * @param id The OpsId.
 * @return The readout, or null for Empty or an id the catalogue has no readout for.
 */
export function readoutOf(id: number): Readout | null {
  return BY_ID.get(id) || null;
}
