/**
 * Specs for what the Build palette offers the open setup.
 *
 * A tile the watch would never draw, offered anyway, lands a panel the wearer cannot see. The rules worth
 * pinning are the ones that take a tile away or grey it: the round watch with no heart rate sensor, the
 * clock and the date off Tactical, and a shape too big for the layout's grid. The chip order, the presets
 * each layout offers, when an empty layout offers them, and which one the Presets tab marks as worn follow.
 */

import { describe, expect, test } from 'vitest';
import { applyChange } from '../../services/apply';
import { convert } from '../../services/convert';
import type { Look } from '../../services/setup-look';
import { ID_CLOCK, ID_EMPTY, ID_HEART, ID_HRV, ID_HUMIDITY, ID_WIDE_STEPS, LAYOUT_ENGINEERING, LAYOUT_KLINGON_ENGINEERING, LAYOUT_TACTICAL } from '../../models/geometry';
import { loadExport } from '../../testing/fixtures';
import { ALL, COMPLICATIONS, NO_ROOM, ONLY_TACTICAL, PLUGINS, chipFor, chipsAt, defaultChip, isBlank, noRoomLine, presetPick, presetsFor, tilesFor, wearsPreset } from './palette';

/** Setup 1's look on a fresh install, Stardate, or moved onto a layout. */
function lookOn(layout?: number): Look {
  const fresh = convert(loadExport('synthetic-fresh-install')).face;
  const face = layout === undefined ? fresh : applyChange(fresh, { type: 'layout', setup: 0, layout }).face;
  const setup = face.setups[0];

  if (!setup) {
    throw new Error('setup 1 is empty');
  }

  return setup.look;
}

/** The ids of the tiles under All at a size. */
function idsAt(look: Look, shape: 'single' | 'tall' | 'wide' | 'full', platform: string): number[] {
  return tilesFor(look, shape, ALL, platform).map((tile) => tile.readout.id);
}

describe('the round watch', () => {
  /** The Pebble Round 2 has no heart rate sensor, so a heart rate tile there would place a panel the watch swaps out. */
  test('leaves the heart rate and HRV tiles out', () => {
    const result = idsAt(lookOn(), 'single', 'gabbro');

    expect([result.includes(ID_HEART), result.includes(ID_HRV), result.includes(ID_HUMIDITY)]).toEqual([false, false, true]);
  });

  /** A square watch has the sensor, so it keeps every heart rate tile. */
  test('keeps the heart rate tiles on emery', () => {
    const result = idsAt(lookOn(), 'single', 'emery');

    expect(result.includes(ID_HEART)).toBe(true);
  });
});

describe('greyed tiles', () => {
  /** The clock is a panel on Tactical alone, so its tile says so everywhere else rather than dropping to nowhere. */
  test('greys the clock off Tactical', () => {
    const result = tilesFor(lookOn(), 'full', 'Clock', 'emery').find((tile) => tile.readout.id === ID_CLOCK);

    expect(result && result.reason).toBe(ONLY_TACTICAL);
  });

  /** On Tactical the clock is an ordinary panel. */
  test('offers the clock on Tactical', () => {
    const result = tilesFor(lookOn(LAYOUT_TACTICAL), 'full', 'Clock', 'emery').find((tile) => tile.readout.id === ID_CLOCK);

    expect(result && result.reason).toBeUndefined();
  });

  /** Engineering is one column, so a wide panel has nowhere to go there. */
  test('greys a wide panel on Engineering', () => {
    const result = tilesFor(lookOn(LAYOUT_ENGINEERING), 'wide', ALL, 'emery').find((tile) => tile.readout.id === ID_WIDE_STEPS);

    expect(result && result.reason).toBe(NO_ROOM);
  });

  /** Every wide tile on Engineering is greyed, so without the line over them the wearer only learns why one tap at a time. */
  test('names the sizes Engineering takes over its greyed Full tiles', () => {
    const result = noRoomLine(lookOn(LAYOUT_KLINGON_ENGINEERING), 'full');

    expect(result).toBe('Engineering takes Single and Tall only.');
  });

  /** A size that fits has nothing to explain, so no line pushes its tiles down. */
  test('says nothing over a size the layout takes', () => {
    const result = noRoomLine(lookOn(LAYOUT_ENGINEERING), 'tall');

    expect(result).toBeNull();
  });

  /** A tile the setup already wears is marked, so the wearer sees it is on the watch. */
  test('marks a tile the open setup wears', () => {
    const result = tilesFor(lookOn(), 'single', 'Health', 'emery').find((tile) => tile.readout.id === ID_HEART);

    expect(result && result.placed).toBe(true);
  });
});

describe('the chips', () => {
  /** Complications and Plugins lead every size, so they sit where the wearer looks first. */
  test('puts Complications and Plugins first', () => {
    const result = chipsAt('single', 'emery').slice(0, 2).map((group) => group.name);

    expect(result).toEqual([COMPLICATIONS, PLUGINS]);
  });

  /** A group with nothing at a size would open an empty box, so it has no chip there. */
  test('leaves out a group with nothing at the size', () => {
    const result = chipsAt('single', 'emery').map((group) => group.name);

    expect(result.includes('Music')).toBe(false);
  });

  /** The page opens a size on readouts rather than on the empty Complications chip. */
  test('opens a size on its first group of readouts', () => {
    const result = defaultChip('single', 'emery');

    expect(result).toBe('Health');
  });

  /** A chip picked at one size that another size lacks falls back, rather than showing an empty box. */
  test('falls back from a chip the size does not offer', () => {
    const result = chipFor('Music', 'single', 'emery');

    expect(result).toBe('Health');
  });

  /** A size opens on Complications while picks wait for the setup, as on Gridlock, or the wearer never sees what to place. */
  test('opens a size on Complications while picked complications wait', () => {
    const result = [chipFor(undefined, 'single', 'emery', true), chipFor('Weather', 'single', 'emery', true)];

    expect(result).toEqual([COMPLICATIONS, 'Weather']);
  });
});

describe('presetsFor', () => {
  /** The Stardate layout ships with one arrangement, so an empty Stardate offers only that. */
  test('offers Stardate its one preset', () => {
    const result = presetsFor(lookOn()).map((preset) => preset.id);

    expect(result).toEqual(['default']);
  });

  /** Tactical has six arrangements, each a full set of its twelve panels. */
  test('offers Tactical all six presets', () => {
    const result = presetsFor(lookOn(LAYOUT_TACTICAL)).map((preset) => preset.id);

    expect(result).toEqual(['default', 'activity', 'weather', 'data', 'sleep', 'creator']);
  });
});

describe('isBlank', () => {
  /** A cleared layout offers its presets to start from, so a look with every cell empty has to read as blank. */
  test('reads a cleared look as blank', () => {
    const look = lookOn();
    const cleared = { ...look, panels: look.panels.map(() => ID_EMPTY) };

    const result = isBlank(cleared);

    expect(result).toBe(true);
  });

  /** A preset replaces every panel, so a look with one panel left must not offer them over it. */
  test('reads a look with one panel left as not blank', () => {
    const look = lookOn();
    const one = { ...look, panels: look.panels.map((id, cell) => (cell === 0 ? ID_HEART : ID_EMPTY)) };

    const result = isBlank(one);

    expect(result).toBe(false);
  });
});

describe('wearsPreset', () => {
  /** Every preset the Presets tab offers on Tactical has to read as worn once picked, or the tab never marks the one picked. */
  test.each(presetsFor(lookOn(LAYOUT_TACTICAL)).map((preset) => preset.id))('reads Tactical as wearing %s once it is picked', (id) => {
    const fresh = convert(loadExport('synthetic-fresh-install')).face;
    const tactical = applyChange(fresh, { type: 'layout', setup: 0, layout: LAYOUT_TACTICAL }).face;
    const picked = applyChange(tactical, { type: 'preset', setup: 0, preset: id }).face.setups[0];
    const preset = presetsFor(lookOn(LAYOUT_TACTICAL)).find((each) => each.id === id);

    const result = picked && preset ? wearsPreset(picked.look, preset) : null;

    expect(result).toBe(true);
  });

  /** A setup changed after its preset no longer wears it, so the tab must take the mark off rather than claim it. */
  test('reads a preset with one panel changed as not worn', () => {
    const look = lookOn();
    const preset = presetsFor(look)[0];
    const changed = { ...look, panels: preset.panels.map((id, cell) => (cell === 0 ? ID_EMPTY : id)) };

    const result = wearsPreset(changed, preset);

    expect(result).toBe(false);
  });
});

describe('presetPick', () => {
  /**
   * Putting on the preset a setup already wears changes nothing, and the Build page reads a change that
   * changes nothing as one with no room, so tapping the picked tile said "That panel has no room there."
   */
  test('does nothing for the preset the setup already wears', () => {
    const look = lookOn();
    const worn = { ...look, panels: presetsFor(look)[0].panels };

    const result = presetPick(worn, 0, 'default');

    expect(result).toBeNull();
  });

  /** Any other preset still goes on as one preset change, so one Undo takes it back. */
  test('puts on a preset the setup does not wear', () => {
    const result = presetPick(lookOn(LAYOUT_TACTICAL), 0, 'sleep');

    expect(result).toEqual({ type: 'preset', setup: 0, preset: 'sleep' });
  });
});
