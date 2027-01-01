/**
 * The Add Panels section: the shared tile palette over LCARS's readouts, with the size tabs, the group
 * chips, and a Presets tab whose tiles each fill the whole layout. A layout with no panels on it also
 * offers its presets above the tabs, and Clear All sits in the section's header.
 */

import { useContext } from 'preact/hooks';
import { Section } from '../../../paf/plugins/settings/app/components/section/section.tsx';
import { TilePalette } from '../../../paf/plugins/settings/app/components/tile-palette/tile-palette.tsx';
import type { PaletteTileView } from '../../../paf/plugins/settings/app/components/tile-palette/tile-palette.tsx';
import { spanOf } from '../model/geometry';
import type { Look } from '../model/look';
import { useBuild } from './build.tsx';
import { readoutOf } from './catalogue';
import { Layer } from './layer.tsx';
import { ALL, ASPECTS, COMPLICATIONS, PLUGINS, PRESETS, SIZES, chipFor, chipsAt, isBlank, offeredAt, presetPick, presetsFor, tilesFor, wearsPreset } from './palette';
import type { Preset, Tile } from './palette';
import { BuildPicturesContext } from './pictures';
import { LookPicture } from './watch.tsx';

/** What the start card says over an empty layout's presets. */
export const START_TEXT = 'This layout is empty. Start from one of these, or tap a tile below.';

/** What a chip with no tiles says. */
function emptyText(chip: string): string {
  if (chip === COMPLICATIONS) {
    return 'No complications yet.';
  }

  return chip === PLUGINS ? 'No plugin panels yet.' : 'Nothing here comes in this size.';
}

/** What the Presets tab says along its foot. */
export const PRESETS_TEXT = 'A preset fills every panel of this layout.';

/** How many panels a count is, in words. */
function panelCount(count: number): string {
  return count + (count === 1 ? ' panel' : ' panels');
}

/** A tile's picture, from the same source as the watch's panels. */
function TilePicture({ id, look, armed }: { id: number; look: Look; armed: boolean }) {
  const build = useBuild();
  const pictures = useContext(BuildPicturesContext);
  const readout = readoutOf(id);
  const picture = pictures.panel(id, look, build.platform);
  const fallback = readout ? (
    <span class="lb-stand-in" style={{ background: readout.tint }}>
      {readout.icon}
    </span>
  ) : null;

  return (
    <span class={'lb-tile-picture' + (armed ? ' is-armed' : '')}>
      {picture ? <Layer picture={picture} fallback={fallback} /> : fallback}
    </span>
  );
}

/**
 * The Add Panels section, or nothing for an empty setup.
 *
 * @return The section.
 */
export function AddPanelsSection() {
  const build = useBuild();
  const { look, platform, size, armed } = build;

  if (!look) {
    return null;
  }

  const blank = isBlank(look);
  const pickPreset = (id: string) => {
    const next = presetPick(look, build.open, id);

    if (next) {
      build.change(next);
    }
  };
  // the Presets tab's own tiles are the same presets, so the start card stands aside while it is open
  const common = {
    start: blank && size !== PRESETS ? { text: START_TEXT, items: presetsFor(look), pick: pickPreset } : undefined,
    sizes: SIZES,
    size,
    pickSize: (key: string) => build.pickSize(key as typeof size),
    noRoom: null,
  };
  let palette;

  if (size === PRESETS) {
    const presetView = (preset: Preset): PaletteTileView => {
      const picked = wearsPreset(look, preset);

      return {
        key: 'preset-' + preset.id,
        title: preset.name,
        spoken: preset.name + ' preset' + (picked ? ', on this setup' : ''),
        picture: <LookPicture look={{ ...look, panels: preset.panels }} />,
        placed: false,
        noRoom: false,
        picked,
      };
    };

    // a preset fills the whole layout rather than one spot, so it is tapped on rather than dragged
    palette = (
      <TilePalette<Preset>
        {...common}
        chips={[]}
        chip=""
        pickChip={() => undefined}
        wide={false}
        aspect={build.screen.width + ' / ' + build.screen.height}
        tiles={presetsFor(look)}
        empty="This layout has no presets."
        view={presetView}
        onPress={() => undefined}
        onActivate={(preset) => pickPreset(preset.id)}
        status={{ text: PRESETS_TEXT }}
      />
    );
  } else {
    const shape = size;
    const chip = chipFor(build.chips[shape], shape, platform);
    const tiles = tilesFor(look, shape, chip, platform);
    const total = offeredAt(shape, platform).length;
    const armedId = armed && armed.kind === 'tile' ? armed.id : -1;
    const view = ({ readout, placed, reason }: Tile): PaletteTileView => ({
      key: 'tile-' + readout.id,
      title: readout.name,
      spoken: readout.label + (placed ? ', on this setup' : '') + (reason ? '. ' + reason : ''),
      picture: <TilePicture id={readout.id} look={look} armed={readout.id === armedId} />,
      placed,
      reason,
      noRoom: false,
    });

    palette = (
      <TilePalette<Tile>
        {...common}
        chips={chipsAt(shape, platform).map((group) => ({ name: group.name, label: group.name, iconSvg: group.iconSvg, iconColor: group.iconColor }))}
        chip={chip}
        pickChip={(name) => build.pickChip(shape, name)}
        wide={spanOf(shape).cols === 2}
        aspect={ASPECTS[shape]}
        tiles={tiles}
        empty={emptyText(chip)}
        view={view}
        onPress={(tile, event) => build.start({ kind: 'tile', id: tile.readout.id }, event)}
        onActivate={(tile, event) => build.activate({ kind: 'tile', id: tile.readout.id }, event)}
        status={{
          text: chip === ALL ? panelCount(total) : panelCount(tiles.length) + ' in ' + chip,
          all: chip !== ALL ? { label: <>Show All {total} Panels</>, onClick: () => build.pickChip(shape, ALL) } : undefined,
        }}
      />
    );
  }

  return (
    <Section
      id="add"
      title="Add Panels"
      action={
        <button type="button" class="lb-clear-all" data-part="button" disabled={blank} onClick={() => build.change({ type: 'clearAll', setup: build.open })}>
          Clear All
        </button>
      }
    >
      {palette}
    </Section>
  );
}
