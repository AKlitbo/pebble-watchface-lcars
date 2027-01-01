/**
 * The Build page's shared state for the setup open in the builder: the drag, the tile or panel waiting on a
 * tap, the open panel sheet, and the palette's picks.
 *
 * BuildProvider holds it for the watch, the Layout section, Add Panels, the panel sheet, and the ghost, so
 * the app's frame can place each where it wants: the watch where it docks or rides, the sections on the
 * home page, and the ghost over everything. Every edit is one of the model's changes on the open setup, so
 * Undo steps back through each.
 */

import { createContext } from 'preact';
import type { ComponentChildren, RefObject } from 'preact';
import { useContext, useMemo, useRef, useState } from 'preact/hooks';
import { EMPTY_CATALOGUE, useFace, useShell } from '../../../paf/plugins/settings/app/context';
import { usePointerDrag } from '../../../paf/plugins/settings/app/drag/pointer';
import type { PointerDrag } from '../../../paf/plugins/settings/app/drag/pointer';
import type { PluginPageAction } from '../../../paf/plugins/settings/app/plugins/page-state';
import type { PickAt } from '../face';
import type { PluginWarning } from '../../../paf/ts/clay/builder/ts/shared/plugin-warnings';
import type { LcarsChange, LcarsFace } from '../model/doc';
import type { Shape } from '../model/geometry';
import type { Look } from '../model/look';
import { drawsMirrored } from '../model/look';
import { readoutOf } from './catalogue';
import { cellAt, cellBoxes, screenOf } from './cells';
import type { Box, Screen } from './cells';
import { applyChange } from '../model/apply';
import { dropChange, heldAt, heldPlace, landingAt, openLook, tapCell, tapTile, visitAt, visitKey } from './drop';
import type { Armed, DragSource, Held, Landing, Visit } from './drop';
import { reasonFor } from './palette';
import type { Tab } from './palette';
import { buildWarnings } from './warnings';

/** What a drop the model would not take says. */
export const NO_ROOM_HERE = 'That panel has no room there.';

/** What Swap on a panel's sheet says while it waits for the second panel. */
export const SWAP_NEXT = 'Tap another panel to swap with it, or an open slot to move it there.';

/** What a tapped tile says while it waits for a cell. */
export const PICK_A_SPOT = 'Now tap where it goes on the watch.';

/** Everything the Build page's parts share. */
export interface Build {
  face: LcarsFace;
  open: number;
  /** The open setup's look, or null for an empty setup. */
  look: Look | null;
  platform: string;
  screen: Screen;
  /** Each cell's box on the watch, for the open setup's layout. */
  boxes: Box[];
  drag: PointerDrag<DragSource, Landing | null> | null;
  armed: Armed;
  /** The cell whose panel's sheet is open, or -1. */
  sheet: number;
  /** The palette's tab, a size or Presets. */
  size: Tab;
  /** The chip picked at each shape. */
  chips: Partial<Record<Shape, string>>;
  warnings: PluginWarning[];
  /** The watch's screen on the page, which the drag measures. */
  watch: RefObject<HTMLDivElement>;
  /** Makes a change on the open setup, or says why the model refused it. */
  change(change: LcarsChange): void;
  toast(text: string): void;
  start(source: DragSource, event: PointerEvent): void;
  activate(source: DragSource, event?: MouseEvent): void;
  pickSize(size: Tab): void;
  pickChip(shape: Shape, chip: string): void;
  closeSheet(): void;
  /** Waits for a second panel to swap the one whose sheet is open with. */
  swapFrom(cell: number): void;
}

const BuildContext = createContext<Build | null>(null);

/**
 * The Build page's shared state, from anywhere under BuildProvider.
 *
 * @return The state.
 */
export function useBuild(): Build {
  const build = useContext(BuildContext);

  if (!build) {
    throw new Error('useBuild outside BuildProvider');
  }

  return build;
}

interface Props {
  /** The setup open in the builder, which the Setups page state holds. */
  open: number;
  children: ComponentChildren;
}

/**
 * Holds the Build page's shared state for the parts under it.
 *
 * @param props The open setup, and the parts.
 * @return The provider.
 */
export function BuildProvider({ open, children }: Props) {
  const shell = useShell<LcarsFace, LcarsChange, unknown, PluginPageAction<number, PickAt>>();
  const { face, change } = useFace<LcarsFace, LcarsChange>();
  const platform = shell.platform;
  const look = openLook(face, open);
  const screen = screenOf(platform);
  const layout = look ? look.layout : -1;
  const mirrored = look ? drawsMirrored(look) : false;
  const boxes = useMemo(() => (layout >= 0 ? cellBoxes(layout, mirrored, platform) : []), [layout, mirrored, platform]);
  // a waiting tile or swap and an open panel sheet belong to the stay on the setup and layout they were made
  // on, so opening another setup or moving this one to another layout lets go of them, and coming back does
  // not bring them back
  const visit = useRef<Visit>({ place: heldPlace(open, look), count: 0 });

  visit.current = visitAt(visit.current, heldPlace(open, look));

  const at = visitKey(visit.current);
  const [heldArmed, holdArmed] = useState<Held<Armed>>({ at, value: null });
  const [heldSheet, holdSheet] = useState<Held<number>>({ at, value: -1 });
  const armed = heldAt(heldArmed, at, null);
  const sheet = heldAt(heldSheet, at, -1);
  const setArmed = (value: Armed) => holdArmed({ at, value });
  const setSheet = (value: number) => holdSheet({ at, value });
  const [size, setSize] = useState<Tab>('single');
  const [chips, setChips] = useState<Partial<Record<Shape, string>>>({});
  const watch = useRef<HTMLDivElement>(null);
  const toast = (text: string) => shell.dispatch({ type: 'toast', text });
  // a phone the page never asked for its plugins reads as having them all, so no warning shows on a guess
  const plugins = shell.catalogue === EMPTY_CATALOGUE ? null : shell.catalogue.plugins;
  const warnings = useMemo(
    () => (look ? buildWarnings(look, platform, plugins, shell.settings) : []),
    [look, platform, plugins, shell.settings]
  );

  // a change the model would refuse says why, rather than doing nothing without a word
  const make = (next: LcarsChange | null) => {
    if (!next) {
      return;
    }

    // a plugin panel can be turned away for more than room, such as a copy already on the setup, and says so
    const outcome = applyChange(face, next);

    if (outcome.face !== face) {
      change(next);
    } else {
      toast(outcome.note || NO_ROOM_HERE);
    }
  };

  const tapTileOf = (source: Extract<DragSource, { kind: 'tile' }>) => {
    const readout = source.tile ? null : readoutOf(source.id);
    const reason = readout && look ? reasonFor(look, readout) : undefined;

    if (reason) {
      toast(reason);
      return;
    }

    const next = tapTile(armed, source.id, source.tile);

    setArmed(next);

    if (next) {
      toast(PICK_A_SPOT);
    }
  };

  const pointer = usePointerDrag<DragSource, Landing | null>({
    hit: (source, x, y) => {
      const node = watch.current;

      if (!node) {
        return null;
      }

      const rect = node.getBoundingClientRect();
      const inside = x >= rect.left && x <= rect.right && y >= rect.top && y <= rect.bottom;
      const scale = rect.width / screen.width;
      const spot = { x: (x - rect.left) / scale, y: (y - rect.top) / scale };

      return {
        inside,
        target: inside ? landingAt(face, open, source, cellAt(boxes, spot.x, spot.y), spot, boxes) : null,
      };
    },
    ends: {
      tap: (source) => {
        if (source.kind === 'tile') {
          tapTileOf(source);
          return;
        }

        const tapped = tapCell(face, open, armed, source.cell, boxes);

        setArmed(tapped.armed);
        setSheet(tapped.sheet);
        make(tapped.change);

        // an open cell with nothing waiting opens the picker on it, as Gridlock's open slots do
        if (tapped.pick >= 0) {
          shell.dispatch({ type: 'pick', at: { cell: tapped.pick } });
        }
      },
      drop: (source, ended) => {
        setArmed(null);

        // a drop over the watch where the panel covers no cell says so, as a refused one does
        if (ended.inside && !ended.target) {
          toast(NO_ROOM_HERE);
          return;
        }

        make(dropChange(open, source, ended.inside, ended.target ? ended.target.cell : -1));
      },
    },
    keys: [face, open, boxes, screen],
  });

  const build: Build = {
    face,
    open,
    look,
    platform,
    screen,
    boxes,
    drag: pointer.drag,
    armed,
    sheet,
    size,
    chips,
    warnings,
    watch,
    change: make,
    toast,
    start: pointer.start,
    activate: pointer.activate,
    pickSize: setSize,
    pickChip: (shape, chip) => setChips({ ...chips, [shape]: chip }),
    closeSheet: () => setSheet(-1),
    swapFrom: (cell) => {
      setSheet(-1);
      setArmed({ kind: 'swap', cell });
      toast(SWAP_NEXT);
    },
  };

  return <BuildContext.Provider value={build}>{children}</BuildContext.Provider>;
}
