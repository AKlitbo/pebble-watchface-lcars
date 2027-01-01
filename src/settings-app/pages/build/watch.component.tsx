/**
 * The Build watch: the open setup's real frame with each panel painted over its cell, an open slot with a
 * plus where a cell is empty, and the plugin warnings under it. The ghost that follows a drag is here too,
 * since it draws a panel at the watch's own size.
 */

import type { RefObject } from 'preact';
import { useLayoutEffect, useState } from 'preact/hooks';
import { Section } from '../../../../paf/plugins/settings/app/components/section/section.component.tsx';
import { warningPieces } from '../../../../paf/ts/plugin-sources/warnings';
import { useIndexed } from '../../../../paf/plugins/settings/app/pictures/indexed';
import { useShell } from '../../../../paf/plugins/settings/app/context.tsx';
import type { ShellAction } from '../../../../paf/plugins/settings/app/store/shell';
import { usePinnable } from '../../../../paf/plugins/settings/app/wide';
import type { TargetBox } from '../../../../paf/plugins/settings/app/target';
import type { SettingValue } from '../../../../paf/plugins/settings/app/store/values';
import { followLink, linkName } from '../../../../paf/plugins/settings/app/rows/settings-rows/settings-rows.ts';
import type { PanelTile } from '../../../../paf/plugins/settings/app/plugins/plugin-view';
import type { LcarsChange, LcarsFace } from '../../models/doc';
import { PANELS } from '../../services/plugins';
import { PluginPicture } from '../../components/plugin-picture/plugin-picture.component';
import { ID_EMPTY, cellsFor, gridFor, panelsOf, placeOf } from '../../models/geometry';
import type { Look } from '../../services/setup-look';
import { hasHeartSensor, standInFor } from '../../models/watch';
import { useBuild } from './build.context.tsx';
import { readoutOf } from '../../models/catalogue';
import type { Readout } from '../../models/catalogue';
import { pieceBox } from './cells';
import type { Box, Screen } from './cells';
import { ownerOf, sourceId } from './drop';
import type { DragSource } from './drop';
import { Layer } from './layer.component.tsx';
import { SETUPS_SHEET } from '../../../../paf/plugins/settings/app/library/setups';
import { pinnedNow, watchWidth, withPin } from './pin';
import { tilePicturePanel } from './plugin-tiles';
import { edgeReach, tapTargets } from './targets';
import { framePicture, panelPicture, underPicture } from './pictures';
import type { PanelPlace } from './pictures';
import './build.page.scss';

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

/**
 * The scale the watch is drawn at, its width on the page over its own, read again whenever the card
 * resizes. Until the screen is on the page it reads as drawn at its full width.
 */
function useDrawnScale(watch: RefObject<HTMLDivElement>, screen: Screen, width: number, drawn: boolean): number {
  const [scale, setScale] = useState(width / screen.width);

  useLayoutEffect(() => {
    const node = watch.current;

    if (!node) {
      return undefined;
    }

    const measure = () => setScale(node.getBoundingClientRect().width / screen.width);

    measure();

    if (typeof ResizeObserver === 'undefined') {
      return undefined;
    }

    const observer = new ResizeObserver(measure);

    observer.observe(node);

    return () => observer.disconnect();
  }, [watch, screen.width, drawn]);

  return scale;
}

/**
 * A slot's button and its drawing inside it, from where the button sits and the slot's drawn box, both on the
 * page. A square screen lets a button run past its edge, so the drawing is cut to the screen on its own, since a
 * panel's picture reaches a pixel past its cell.
 */
function slotStyles(hit: TargetBox, drawn: TargetBox, width: number, height: number) {
  const right = drawn.left + drawn.width - width;
  const bottom = drawn.top + drawn.height - height;

  return {
    hit: { left: hit.left + 'px', top: hit.top + 'px', width: hit.width + 'px', height: hit.height + 'px' },
    drawn: {
      left: drawn.left - hit.left + 'px',
      top: drawn.top - hit.top + 'px',
      width: drawn.width + 'px',
      height: drawn.height + 'px',
      clipPath: 'inset(' + -drawn.top + 'px ' + right + 'px ' + bottom + 'px ' + -drawn.left + 'px)',
    },
  };
}

/** The box a panel covers starting at a cell, or the cell's own box for one that cannot start there. */
function coverOf(look: Look, boxes: Box[], id: number, cell: number): Box {
  const cells = cellsFor(id, cell, gridFor(panelsOf(look.layout)));

  return (cells && pieceBox(boxes, cells)) || boxes[cell];
}

/**
 * Whether the watch draws the clock mesh, which the Clock Mesh row turns off. The watch keeps one value for
 * every look, and a value missing reads as on, the row's default.
 *
 * @param settings The values the next save writes, by key.
 * @return True unless the row is off.
 */
export function meshShows(settings: Record<string, SettingValue>): boolean {
  const value = settings.APPEARANCE_CLOCK_MESH;

  return !(value === false || value === 0 || value === '0' || value === 'false');
}

/** Asks for a picture the watch does not show yet, so it is waiting once the watch does. */
function ReadAhead({ name }: { name: string }) {
  useIndexed(name);

  return null;
}

/**
 * The watch's frame layer, with its fallback standing in while the mask is on its way or will not read.
 *
 * The frame with Clock Mesh the other way is asked for too, so turning the row over finds it waiting. The
 * phone hands a picture over only once the page asks for it, and until it comes the watch shows the theme
 * preview and each panel its stand-in, which reads as the panels round the clock changing. Asking early costs
 * one more frame layer on a Klingon or Romulan look.
 */
function FrameLayer({ look, mesh }: { look: Look; mesh: boolean }) {
  const build = useBuild();
  const picture = framePicture(look, build.platform, mesh);
  const other = framePicture(look, build.platform, !mesh).paint;
  const ahead = other && (!picture.paint || other.frame !== picture.paint.frame) ? other.frame : null;

  return (
    <>
      <Layer picture={picture} fallback={picture.fallback ? <Layer picture={picture.fallback} /> : null} />
      {ahead && <ReadAhead name={ahead} />}
    </>
  );
}

/**
 * A panel's picture, with its tint and emoji standing in while the picture is missing. A Plugin panel is drawn
 * from its library panel in the look's theme, over the frame where it is placed, since the watch paints it
 * straight onto the frame.
 */
export function PanelPicture({ id, look, place }: { id: number; look: Look; place?: PanelPlace }) {
  const build = useBuild();
  const plugin = PANELS.panelOf(build.face.library, id);

  if (plugin) {
    const under = place ? underPicture(look, build.platform, place) : null;

    return (
      <>
        {/* the watch's black stands in while the frame under the panel paints, so a fallback shot's own panel never shows through */}
        {under ? <Layer picture={under} fallback={<span class="lp-ground" aria-hidden="true" />} /> : <span class="lp-ground" aria-hidden="true" />}
        <PluginPicture panel={plugin} look={look} place={place} />
      </>
    );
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
  const picture = panelPicture(readout.id, look, build.platform, place);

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
  const { settings } = useShell<LcarsFace, LcarsChange, unknown, never>();
  const mesh = meshShows(settings);
  const { screen, boxes } = build;

  return (
    <span class={'lb-look' + (screen.width === screen.height ? ' is-round' : '')} style={{ aspectRatio: screen.width + ' / ' + screen.height }}>
      <FrameLayer look={look} mesh={mesh} />
      {boxes.map((box, cell) => {
        const id = ownerOf(look, cell) === cell ? look.panels[cell] : ID_EMPTY;
        const cover = id === ID_EMPTY ? box : coverOf(look, boxes, id, cell);

        return id === ID_EMPTY ? null : (
          <span key={cell} class="lb-look-panel" style={placed(cover, screen)}>
            <PanelPicture id={id} look={look} place={{ box: cover, mesh, cell }} />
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
  const pinnable = usePinnable();

  // wide, the watch is always in view beside the page, and on a phone on its side it scrolls with the page
  // so the pin is only drawn on an upright phone. the saved pin is left as it is for when it can pin again
  return (
    <Section id="watch" title="Watch" action={pinnable ? <WatchPin /> : undefined}>
      <BuildWatch />
      <Warnings />
    </Section>
  );
}

/**
 * The pin in the Watch section's header. It keeps the watch in view while the page scrolls, and sits up there
 * rather than under the watch, where a tile dragged up onto the watch would pass over it.
 *
 * @return The pin.
 */
export function WatchPin() {
  const { doc, set } = useShell<LcarsFace, LcarsChange, unknown, never>();
  const pin = doc.face.pin;

  return (
    <button type="button" class="lb-pin" data-part="button" aria-pressed={pin} aria-label="Keep the watch in view" title={pin ? 'The watch stays in view. Tap to let it scroll.' : 'Keep the watch in view'} onClick={() => set(withPin(!pin))}>
      <svg viewBox="0 0 24 24" aria-hidden="true">
        <path d="M9 3h6l-1 6 3 3v2h-4v6l-1 1-1-1v-6H7v-2l3-3z" />
      </svg>
      <span>{pin ? 'Pinned' : 'Pin'}</span>
    </button>
  );
}

/** Whether the main pointer is a mouse or a trackpad, which drags at once rather than after a hold as a finger does. */
function finePointer(): boolean {
  return typeof window.matchMedia === 'function' && window.matchMedia('(pointer: fine)').matches;
}

/** What the watch says to a screen reader for each cell, by the name of the panel there, or the place of an open one. */
function cellName(name: string | null, place: string): string {
  return name ? name + '. Tap for its options, or hold and drag to move it' : 'Open slot, ' + place + '. Tap to pick a panel for it';
}

/**
 * The watch: the frame layer, then each panel's layer over the cells it covers.
 *
 * @return The watch.
 */
export function BuildWatch() {
  const build = useBuild();
  const { settings, doc, dispatch } = useShell<LcarsFace, LcarsChange, unknown, ShellAction<LcarsFace, LcarsChange>>();
  const mesh = meshShows(settings);
  const { look, screen, boxes, drag } = build;
  const pinned = pinnedNow(doc.face.pin, usePinnable());
  // the card's width brings the watch down further on a narrow phone
  const width = watchWidth(screen, pinned);
  const scale = useDrawnScale(build.watch, screen, width, look !== null);

  if (!look) {
    return (
      <div class="lb-empty">
        <p>This setup is empty. Pick what it starts from in Setups.</p>
        <button type="button" class="lb-empty-button" data-part="button" onClick={() => dispatch({ type: 'sheet', sheet: SETUPS_SHEET })}>
          Open Setups
        </button>
      </div>
    );
  }

  const landing = drag && drag.moved && drag.target ? drag.target : null;
  const landingBox = landing
    ? coverOf(look, boxes, sourceId(look, drag ? drag.source : { kind: 'tile', id: ID_EMPTY }), landing.cell)
    : null;
  const lifted = drag && drag.moved && drag.source.kind === 'cell' ? drag.source.cell : -1;
  // each cell that draws its own button, with the box it covers. a cell a bigger panel covers is drawn by the
  // panel that starts above or beside it
  const slots = boxes.flatMap((box, cell) => {
    const owner = ownerOf(look, cell);

    if (owner >= 0 && owner !== cell) {
      return [];
    }

    const id = owner === cell ? look.panels[cell] : ID_EMPTY;
    const plugin = PANELS.panelOf(build.face.library, id);
    const readout = plugin ? null : drawnReadout(id, build.platform);
    const name = plugin ? plugin.name : readout ? readout.name : null;

    return [{ cell, id, name, cover: name ? coverOf(look, boxes, id, cell) : box }];
  });
  const drawn = slots.map(({ cover }) => ({ left: cover.x * scale, top: cover.y * scale, width: cover.w * scale, height: cover.h * scale }));
  const round = screen.width === screen.height;
  const hits = tapTargets(drawn, screen.width * scale, screen.height * scale, edgeReach(screen.width, screen.height));

  return (
    <div class={'lb-watch' + (round ? ' is-round' : '')}>
      {/* over the watch, as on Gridlock, so the gap a tile crosses from the palette up to the watch stays
          short and empty. pinned, it goes, so the riding card stays small */}
      {!pinned && <p class="lb-watch-help">{finePointer() ? 'Click to edit. Drag to move or remove.' : 'Tap to edit. Hold, then drag to move or remove.'}</p>}
      <div
        class="lb-screen"
        ref={build.watch}
        style={{ aspectRatio: screen.width + ' / ' + screen.height, width: 'min(100%, ' + width + 'px)' }}
        onContextMenu={(event) => event.preventDefault()}
      >
        <FrameLayer look={look} mesh={mesh} />
        {slots.map(({ cell, id, name, cover }, at) => {
          const source: DragSource = { kind: 'cell', cell };
          const style = slotStyles(hits[at], drawn[at], screen.width * scale, screen.height * scale);
          const kind =
            (name ? ' is-panel' : ' is-open') +
            (name && build.landed === cell ? ' is-landed' : '') +
            (lifted === cell ? ' is-lifted' : '');

          // the button runs past the slot for a finger and the drawing inside it stays the slot's own size
          return (
            <button
              key={cell}
              type="button"
              class={'lb-cell' + kind}
              data-cell={cell}
              style={style.hit}
              aria-label={cellName(name, placeOf(cell, gridFor(panelsOf(look.layout))))}
              onPointerDown={(event) => name && build.start(source, event as unknown as PointerEvent)}
              onClick={(event) => build.activate(source, event as unknown as MouseEvent)}
            >
              {name ? (
                <span class="lb-drawn" style={style.drawn}>
                  <PanelPicture id={id} look={look} place={{ box: cover, mesh, cell }} />
                </span>
              ) : (
                <span class="lb-plus" style={style.drawn} aria-hidden="true">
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
