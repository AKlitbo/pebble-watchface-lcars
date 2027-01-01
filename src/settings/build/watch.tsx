/**
 * The Build watch: the open setup's real frame with each panel painted over its cell, an open slot with a
 * plus where a cell is empty, and the plugin warnings under it. The ghost that follows a drag is here too,
 * since it draws a panel at the watch's own size.
 */

import { useContext } from 'preact/hooks';
import { Section } from '../../../paf/plugins/settings/app/components/section/section.tsx';
import { warningPieces } from '../../../paf/ts/clay/builder/ts/shared/plugin-warnings';
import { useShell } from '../../../paf/plugins/settings/app/context.tsx';
import { followLink, linkName } from '../../../paf/plugins/settings/app/rows/settings-rows/settings-rows.ts';
import type { PanelTile } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import type { LcarsChange, LcarsFace } from '../model/doc';
import { panelOfId } from '../model/plugins';
import { PluginPicture } from '../plugins/plugin-picture';
import { ID_EMPTY, cellsFor, gridFor, panelsOf } from '../model/geometry';
import type { Look } from '../model/look';
import { hasHeartSensor, standInFor } from '../model/watch';
import { useBuild } from './build.tsx';
import { readoutOf } from './catalogue';
import type { Readout } from './catalogue';
import { pieceBox } from './cells';
import type { Box, Screen } from './cells';
import { ownerOf, sourceId } from './drop';
import type { DragSource } from './drop';
import { Layer } from './layer.tsx';
import { tilePicturePanel } from './plugin-tiles';
import { BuildPicturesContext } from './pictures';
import './build.scss';

/**
 * The readout this watch draws for a pick, the stand-in on a watch with no heart rate sensor.
 *
 * @param id The pick.
 * @param platform The watch.
 * @return The readout, or null for Empty.
 */
export function drawnReadout(id: number, platform: string): Readout | null {
  return id === ID_EMPTY ? null : readoutOf(hasHeartSensor(platform) ? id : standInFor(id));
}

/** A box as a place on the screen, in parts of the screen, so the watch scales with its card. */
function placed(box: Box, screen: Screen) {
  return {
    left: (box.x / screen.width) * 100 + '%',
    top: (box.y / screen.height) * 100 + '%',
    width: (box.w / screen.width) * 100 + '%',
    height: (box.h / screen.height) * 100 + '%',
  };
}

/** The box a panel covers starting at a cell, or the cell's own box for one that cannot start there. */
function coverOf(look: Look, boxes: Box[], id: number, cell: number): Box {
  const cells = cellsFor(id, cell, gridFor(panelsOf(look.layout)));

  return (cells && pieceBox(boxes, cells)) || boxes[cell];
}

/**
 * A panel's picture, with its tint and emoji standing in while the picture is missing. A Plugin panel is drawn
 * from its library panel in the look's theme.
 */
export function PanelPicture({ id, look }: { id: number; look: Look }) {
  const build = useBuild();
  const pictures = useContext(BuildPicturesContext);
  const plugin = panelOfId(build.face.library, id);

  if (plugin) {
    return <PluginPicture panel={plugin} look={look} />;
  }

  const readout = drawnReadout(id, build.platform);

  if (!readout) {
    return null;
  }

  const fallback = (
    <span class="lb-stand-in" style={{ background: readout.tint }} aria-hidden="true">
      {readout.icon}
    </span>
  );
  const picture = pictures.panel(readout.id, look, build.platform);

  return picture ? <Layer picture={picture} fallback={fallback} /> : fallback;
}

/**
 * A look drawn as the watch would wear it, the frame and then each panel over the cells it covers, with
 * nothing to tap. The Presets tab draws each preset this way on the open setup's frame.
 *
 * @param props The look.
 * @return The picture.
 */
export function LookPicture({ look }: { look: Look }) {
  const build = useBuild();
  const pictures = useContext(BuildPicturesContext);
  const { screen, boxes } = build;

  return (
    <span class={'lb-look' + (screen.width === screen.height ? ' is-round' : '')} style={{ aspectRatio: screen.width + ' / ' + screen.height }}>
      <Layer picture={pictures.frame(look, build.platform)} />
      {boxes.map((box, cell) => {
        const id = ownerOf(look, cell) === cell ? look.panels[cell] : ID_EMPTY;

        return id === ID_EMPTY ? null : (
          <span key={cell} class="lb-look-panel" style={placed(coverOf(look, boxes, id, cell), screen)}>
            <PanelPicture id={id} look={look} />
          </span>
        );
      })}
    </span>
  );
}

/**
 * The Watch section: the watch and the plugin warnings under it.
 *
 * @return The section.
 */
export function WatchSection() {
  return (
    <Section id="watch" title="Watch">
      <BuildWatch />
      <Warnings />
    </Section>
  );
}

/** What the watch says to a screen reader for each cell, by the name of the panel there. */
function cellName(name: string | null, waiting: boolean): string {
  if (!name) {
    return waiting ? 'Open slot. Tap to place it here' : 'Open slot. Tap to pick a panel for it';
  }

  return name + (waiting ? '. Tap to place it here' : '. Tap for its options, or hold and drag to move it');
}

/**
 * The watch: the frame layer, then each panel's layer over the cells it covers.
 *
 * @return The watch.
 */
export function BuildWatch() {
  const build = useBuild();
  const pictures = useContext(BuildPicturesContext);
  const { look, screen, boxes, drag, armed } = build;

  if (!look) {
    return <p class="lb-empty">This setup is empty. Pick what it starts from in Setups.</p>;
  }

  const landing = drag && drag.moved && drag.target ? drag.target : null;
  const landingBox = landing
    ? coverOf(look, boxes, sourceId(look, drag ? drag.source : { kind: 'tile', id: ID_EMPTY }), landing.cell)
    : null;
  const lifted = drag && drag.moved && drag.source.kind === 'cell' ? drag.source.cell : -1;
  const waiting = armed !== null;

  return (
    <div class={'lb-watch' + (screen.width === screen.height ? ' is-round' : '')}>
      <div
        class="lb-screen"
        ref={build.watch}
        style={{ aspectRatio: screen.width + ' / ' + screen.height }}
        onContextMenu={(event) => event.preventDefault()}
      >
        <Layer picture={pictures.frame(look, build.platform)} />
        {boxes.map((box, cell) => {
          const owner = ownerOf(look, cell);

          // a cell a bigger panel covers is drawn by the panel that starts above or beside it
          if (owner >= 0 && owner !== cell) {
            return null;
          }

          const id = owner === cell ? look.panels[cell] : ID_EMPTY;
          const plugin = panelOfId(build.face.library, id);
          const readout = plugin ? null : drawnReadout(id, build.platform);
          const name = plugin ? plugin.name : readout ? readout.name : null;
          const source: DragSource = { kind: 'cell', cell };
          const swapping = armed && armed.kind === 'swap' && armed.cell === cell;
          const kind =
            (name ? ' is-panel' : ' is-open') +
            (swapping ? ' is-waiting' : '') +
            (lifted === cell ? ' is-lifted' : '');

          return (
            <button
              key={cell}
              type="button"
              class={'lb-cell' + kind}
              data-cell={cell}
              style={placed(name ? coverOf(look, boxes, id, cell) : box, screen)}
              aria-label={cellName(name, waiting)}
              onPointerDown={(event) => name && build.start(source, event as unknown as PointerEvent)}
              onClick={(event) => build.activate(source, event as unknown as MouseEvent)}
            >
              {name ? (
                <PanelPicture id={id} look={look} />
              ) : (
                <span class="lb-plus" aria-hidden="true">
                  +
                </span>
              )}
            </button>
          );
        })}
        {landing && landingBox && (
          <span
            class={'lb-landing' + (landing.ok ? '' : ' is-refused')}
            style={placed(landingBox, screen)}
            aria-hidden="true"
          />
        )}
      </div>
    </div>
  );
}

/** The plugin warnings for the open setup's panels, each a line under the watch. */
function Warnings() {
  const { warnings } = useBuild();
  const { host } = useShell<LcarsFace, LcarsChange, unknown, never>();

  if (warnings.length === 0) {
    return null;
  }

  // a suggested plugin is a link to its store listing, which the phone opens outside the settings page
  return (
    <div class="lb-warnings" role="status">
      {warnings.map((warning, index) => (
        <p key={index} class="lb-warning">
          {warningPieces(warning).map((piece, at) => {
            if (typeof piece === 'string') {
              return piece;
            }

            const link = { label: piece.name, url: piece.listing };

            return (
              <a key={at} class="lb-warning-link" href={link.url} target="_blank" rel="noopener" aria-label={linkName(link)} onClick={followLink((url) => host.openLink(url), link)}>
                {piece.name}
              </a>
            );
          })}
        </p>
      ))}
    </div>
  );
}

/**
 * The panel following a drag, at the watch's size, with what letting go would do.
 *
 * @return The ghost, or nothing while no drag is on.
 */
export function Ghost() {
  const build = useBuild();
  const { drag, look, boxes, screen } = build;
  const node = build.watch.current;

  if (!drag || !drag.moved || !look || !node) {
    return null;
  }

  const id = sourceId(look, drag.source);
  const start = drag.target ? drag.target.cell : drag.source.kind === 'cell' ? drag.source.cell : 0;
  const box = cellsFor(id, start, gridFor(panelsOf(look.layout))) ? coverOf(look, boxes, id, start) : boxes[0];
  const scale = node.getBoundingClientRect().width / screen.width;
  const off = drag.source.kind === 'cell' && !drag.inside;
  const hint = off ? 'Let go to remove' : drag.target && !drag.target.ok ? 'No room here' : '';

  if (!box) {
    return null;
  }

  return (
    <div
      class={'lb-ghost' + (off ? ' is-leaving' : '')}
      style={{ left: drag.x + 'px', top: drag.y + 'px', width: box.w * scale + 'px', height: box.h * scale + 'px' }}
      aria-hidden="true"
    >
      {drag.source.kind === 'tile' && drag.source.tile ? <TileGhost tile={drag.source.tile} look={look} /> : <PanelPicture id={id} look={look} />}
      {hint && <span class="lb-ghost-hint">{hint}</span>}
    </div>
  );
}

/** A complication or plugin panel tile's picture while it is dragged, which has no number of its own yet. */
function TileGhost({ tile, look }: { tile: PanelTile; look: Look }) {
  const { face } = useBuild();
  const panel = tilePicturePanel(face.library, tile);

  return panel ? <PluginPicture panel={panel} look={look} /> : null;
}
