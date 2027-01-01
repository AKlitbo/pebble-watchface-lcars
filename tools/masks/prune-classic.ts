/**
 * Keeps only the Classic shots the settings page shows: one for each picture masks.json lists as plain.
 *
 * The masks tool copies the Classic shot of every picture beside the masks, since the masks and the shots they
 * are checked against come from one shoot. The page shows a Classic shot only where a picture has no mask, so
 * the rest would ride in the phone code for nothing. Run it through npm run masks:prune after every run of the
 * masks tool, then npm run gen:settings-data, which serves the folders left. A spec checks nothing else is kept.
 */
import fs from 'node:fs';
import path from 'node:path';
import type { Watch } from '../../src/settings/data/types.ts';
import { masksDir } from './frame-layers.ts';

/** The watches with masks. */
const WATCHES: Watch[] = ['emery', 'gabbro'];

/**
 * Every Classic shot on a watch the page never shows, from the face's root.
 *
 * @param watch The watch.
 * @return Each shot's path, such as `resources/masks/emery/classic/panel/starfleet-heart-slot.png`.
 */
export function unshownShots(watch: Watch): string[] {
  const dir = masksDir(watch);
  const plain = new Set<string>(JSON.parse(fs.readFileSync(path.join(dir, 'masks.json'), 'utf8')).plain);
  const classic = path.join(dir, 'classic');
  const sets = fs.existsSync(classic) ? fs.readdirSync(classic) : [];

  return sets.flatMap((set) => fs.readdirSync(path.join(classic, set)).filter((file) => !plain.has(`${set}/${file}`)).map((file) => path.join(classic, set, file)));
}

// every Node the face's engines allow has import.meta.main
if (import.meta.main) {
  let removed = 0;

  for (const watch of WATCHES) {
    for (const file of unshownShots(watch)) {
      fs.rmSync(file);
      removed++;
    }
  }

  console.log(`Removed ${removed} Classic shots no plain picture shows`);
}
