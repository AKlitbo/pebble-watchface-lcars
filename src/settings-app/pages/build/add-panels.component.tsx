/**
 * The Add Panels section: the shared tile palette over LCARS's readouts, with the size tabs, the group
 * chips, and a Presets tab whose tiles each fill the whole layout. A layout with no panels on it also
 * offers its presets above the tabs, and Clear All sits in the section's header. As on Gridlock, a size the
 * setup has no open slot for says so over its dimmed tiles, the Complications chip counts the picked
 * complications the setup lacks and a size opens on it while any wait, and the Plugins chip offers a new
 * plugin panel.
 */

import { useEffect } from 'preact/hooks';
import { ClearAll } from '../../../../paf/plugins/settings/app/components/section/clear-all.component.tsx';
import { Section } from '../../../../paf/plugins/settings/app/components/section/section.component.tsx';
import { TilePalette } from '../../../../paf/plugins/settings/app/components/tile-palette/tile-palette.component.tsx';
import type { PaletteTileView } from '../../../../paf/plugins/settings/app/components/tile-palette/tile-palette.component.tsx';
import { spanOf } from '../../models/geometry';
import type { Shape } from '../../models/geometry';
import { firstOpenCell } from '../../services/apply';
import type { Look } from '../../services/setup-look';
import { useShell } from '../../../../paf/plugins/settings/app/context.tsx';
import type { PluginPageAction } from '../../../../paf/plugins/settings/app/plugins/page-state';
import { newEditId } from '../../../../paf/plugins/settings/app/plugins/editor/plugin-editor.ts';
import { usePlugins } from '../../../../paf/plugins/settings/app/plugins/ports';
import { waitingPicks } from '../../../../paf/plugins/settings/app/plugins/tabs';
import type { PickAt } from '../../face';
import { noRoomText } from '../../services/apply';
import { SHAPE_SIZES, shapeId } from '../../services/plugins';
import type { LcarsChange, LcarsFace } from '../../models/doc';
import { PluginPicture } from '../../components/plugin-picture/plugin-picture.component';
import { useBuild } from './build.context.tsx';
import { tapTile } from './drop';
import { panelTilesFor } from './plugin-tiles';
import type { PanelTileView } from './plugin-tiles';
import { readoutOf } from '../../models/catalogue';
import { Layer } from './layer.component.tsx';
import { ALL, ASPECTS, COMPLICATIONS, PLUGINS, PRESETS, SIZES, chipFor, chipsAt, isBlank, noRoomLine, offeredAt, presetPick, presetsFor, tilesFor, wearsPreset } from './palette';
import type { Preset, Tile } from './palette';
import { panelPicture } from './pictures';
import { LookPicture } from './watch.component.tsx';

/** One tile of the palette: one of the face's own readouts, or a complication or plugin panel from the library. */
type Entry = { kind: 'readout'; tile: Tile } | { kind: 'panel'; tile: PanelTileView };

/** What the start card says over an empty layout's presets. */
export const START_TEXT = 'This layout is empty. Start from one of these, or tap a tile below.';

/** What a chip with no tiles says, Gridlock's words for a wearer with no plugin panels of their own yet. */
function emptyText(chip: string, ownPanels: boolean): string {
  return chip === PLUGINS && !ownPanels ? 'No plugin panels yet.' : 'Nothing here comes in this size.';
}

/** What the Presets tab says along its foot. */
export const PRESETS_TEXT = 'A preset fills every panel of this layout.';

/** How many panels a count is, in words. */
function panelCount(count: number): string {
  return count + (count === 1 ? ' panel' : ' panels');
}

/** Whether a setup has an open slot a panel of a shape fits. */
function firstOpen(look: Look, shape: Shape): boolean {
  return firstOpenCell(look, shapeId(shape)) >= 0;
}

/** A tile's picture, from the same source as the watch's panels. */
function TilePicture({ id, look }: { id: number; look: Look }) {
  const build = useBuild();
  const readout = readoutOf(id);
  const picture = panelPicture(id, look, build.platform);
  const fallback = readout ? (
    <span class="lb-stand-in" style={{ background: readout.tint }}>
      {readout.icon}
    </span>
  ) : null;

  return (
    <span class="lb-tile-picture">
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
  const shell = useShell<LcarsFace, LcarsChange, unknown, PluginPageAction<number, PickAt>>();
  const { look, platform, size } = build;
  const shape = size === PRESETS ? null : size;
  const { ports } = usePlugins();
  const waiting = waitingPicks(ports, build.face, build.open, shell.catalogue);
  const chip = shape ? chipFor(build.chips[shape], shape, platform, waiting.length > 0) : '';

  // a size that opened on Complications keeps it, so placing the last pick never swaps the tiles under the finger
  useEffect(() => {
    if (shape && chip === COMPLICATIONS && !build.chips[shape]) {
      build.pickChip(shape, COMPLICATIONS);
    }
  }, [shape, chip, shape ? build.chips[shape] : undefined]);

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
        noRoom={null}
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
  } else if (shape) {
    const input = { face: build.face, look, catalogue: shell.catalogue, readings: shell.written.readings };
    const libraryTiles = panelTilesFor(input, shape, ALL);
    const readouts = chip === COMPLICATIONS || chip === PLUGINS ? [] : tilesFor(look, shape, chip, platform);
    const panels = panelTilesFor(input, shape, chip);
    const entries: Entry[] = [...readouts.map((tile): Entry => ({ kind: 'readout', tile })), ...panels.map((tile): Entry => ({ kind: 'panel', tile }))];
    const total = offeredAt(shape, platform).length + libraryTiles.length;
    // why nothing of this size goes on: a shape the layout's grid cannot hold, or a setup with no open slot for it
    const noRoom = noRoomLine(look, shape) || (firstOpen(look, shape) ? null : noRoomText(shape));
    // a panel tile held back starts no drag the model would turn away, and says why once it is tapped. the press
    // comes first on every touch, a scroll too, so only the tap says it
    const held = (tile: PanelTileView, tapped: boolean) => {
      if (tile.reason && tapped) {
        build.toast(tile.reason);
      }

      return Boolean(tile.reason);
    };
    const source = (entry: Entry) => (entry.kind === 'readout' ? { kind: 'tile' as const, id: entry.tile.readout.id } : { kind: 'tile' as const, id: shapeId(shape), tile: entry.tile.tile });
    // a tile with no slot to go to is dimmed under the no room line, unless a tap would still place it, as the
    // clock's other size does by taking the place of the one there
    const dimmed = (entry: Entry, placed: boolean, reason?: string) => Boolean(noRoom) && !placed && !reason && Boolean(tapTile(build.face, build.open, source(entry)).note);
    const view = (entry: Entry): PaletteTileView => {
      if (entry.kind === 'readout') {
        const { readout, placed, reason } = entry.tile;
        const away = dimmed(entry, placed, reason);

        return {
          key: 'tile-' + readout.id,
          title: readout.name,
          spoken: readout.label + (placed ? ', on this setup' : '') + (away ? '. ' + noRoom : '') + (reason ? '. ' + reason : ''),
          picture: <TilePicture id={readout.id} look={look} />,
          placed,
          reason,
          noRoom: away,
        };
      }

      const tile = entry.tile;
      const away = dimmed(entry, tile.placed, tile.reason);

      return {
        key: tile.key,
        title: tile.title,
        spoken: (tile.spoken || tile.title) + (tile.line ? ', ' + tile.line : '') + (tile.placed ? ', on this setup' : '') + (away ? '. ' + noRoom : '') + (tile.reason ? '. ' + tile.reason : ''),
        picture: (
          <span class="lb-tile-picture">
            <PluginPicture panel={tile.panel} look={look} />
          </span>
        ),
        placed: tile.placed,
        reason: tile.reason,
        noRoom: away,
      };
    };

    palette = (
      <TilePalette<Entry>
        {...common}
        noRoom={noRoom}
        chips={chipsAt(shape, platform).map((group) => ({
          name: group.name,
          label: group.name,
          iconSvg: group.iconSvg,
          iconColor: group.iconColor,
          count: group.name === COMPLICATIONS ? { value: waiting.length, spoken: waiting.length + ' to place' } : undefined,
        }))}
        chip={chip}
        pickChip={(name) => build.pickChip(shape, name)}
        action={chip === PLUGINS ? { label: '+ New Plugin Panel', onClick: () => shell.dispatch({ type: 'edit', id: newEditId(SHAPE_SIZES[shape]) }) } : undefined}
        wide={spanOf(shape).cols === 2}
        aspect={ASPECTS[shape]}
        tiles={entries}
        empty={emptyText(chip, build.face.library.some((panel) => panel.complication === undefined && Boolean(panel.id)))}
        view={view}
        onPress={(entry, event) => !(entry.kind === 'panel' && held(entry.tile, false)) && build.start(source(entry), event)}
        onActivate={(entry, event) => !(entry.kind === 'panel' && held(entry.tile, true)) && build.activate(source(entry), event)}
        status={{
          text: chip === ALL ? panelCount(total) : panelCount(entries.length) + ' in ' + chip,
          all: chip !== ALL ? { label: <>Show All {total} Panels</>, onClick: () => build.pickChip(shape, ALL) } : undefined,
        }}
      />
    );
  }

  return (
    <Section
      id="add"
      title="Add Panels"
      action={<ClearAll disabled={blank} onClear={() => build.change({ type: 'clearAll', setup: build.open })} />}
    >
      {palette}
    </Section>
  );
}
