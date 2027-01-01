/**
 * The Build page's shared state for the setup open in the builder: the drag, the panel a tapped tile just put
 * down, the open panel sheet, and the palette's picks.
 *
 * BuildProvider holds it for the watch, the Layout section on Look, Add Panels, the panel sheet, and the
 * ghost, so the app's frame can place each where it wants: the watch where it docks or rides, the sections on
 * their pages, and the ghost over everything. Every edit is one of the model's changes on the open setup, so
 * Undo steps back through each.
 */

import { createContext } from 'preact';
import type { ComponentChildren, RefObject } from 'preact';
import { useContext, useEffect, useMemo, useRef, useState } from 'preact/hooks';
import { EMPTY_CATALOGUE, useFace, useShell } from '../../../paf/plugins/settings/app/context';
import { usePointerDrag } from '../../../paf/plugins/settings/app/drag/pointer';
import type { PointerDrag } from '../../../paf/plugins/settings/app/drag/pointer';
import type { PluginPageAction } from '../../../paf/plugins/settings/app/plugins/page-state';
import type { LcarsState, PickAt } from '../face';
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
import type { DragSource, Held, Landing, Visit } from './drop';
import { reasonFor } from './palette';
import type { Tab } from './palette';
import { buildWarnings } from './warnings';

/** What a drop the model would not take says, in Gridlock's words. */
export const NO_ROOM_HERE = 'No room here. Drag the panel there off the watch first.';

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
  /** The cell a tapped tile just put its panel in, which rings once where it landed, or -1. */
  landed: number;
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
  /** Opens the picker in the place of the panel whose sheet is open, to swap it for another. */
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
  const shell = useShell<LcarsFace, LcarsChange, LcarsState, PluginPageAction<number, PickAt>>();
  const { face, change } = useFace<LcarsFace, LcarsChange>();
  const platform = shell.platform;
  const look = openLook(face, open);
  const screen = screenOf(platform);
  const layout = look ? look.layout : -1;
  const mirrored = look ? drawsMirrored(look) : false;
  const boxes = useMemo(() => (layout >= 0 ? cellBoxes(layout, mirrored, platform) : []), [layout, mirrored, platform]);
  // a ring and an open panel sheet belong to the stay on the setup and layout they were made on, so opening
  // another setup or moving this one to another layout lets go of them, and coming back does not bring them back
  const visit = useRef<Visit>({ place: heldPlace(open, look), count: 0 });

  visit.current = visitAt(visit.current, heldPlace(open, look));

  const at = visitKey(visit.current);
  const [heldSheet, holdSheet] = useState<Held<number>>({ at, value: -1 });
  const [heldLanded, holdLanded] = useState<Held<number>>({ at, value: -1 });
  const sheet = heldAt(heldSheet, at, -1);
  const landed = heldAt(heldLanded, at, -1);
  const setSheet = (value: number) => holdSheet({ at, value });
  const setLanded = (value: number) => holdLanded({ at, value });
  const [size, setSize] = useState<Tab>('single');
  const [chips, setChips] = useState<Partial<Record<Shape, string>>>({});
  const watch = useRef<HTMLDivElement>(null);
  const swapBack = shell.state.swapBack;

  // backing out of a Swap Panel picker hands back the panel it was swapping, whose sheet opens again
  useEffect(() => {
    if (swapBack) {
      setSheet(swapBack.cell);
    }
  }, [swapBack]);
  const toast = (text: string) => shell.dispatch({ type: 'toast', text });
  // a phone the page never asked for its plugins reads as having them all, so no warning shows on a guess
  const plugins = shell.catalogue === EMPTY_CATALOGUE ? null : shell.catalogue.plugins;
  const warnings = useMemo(
    () => (look ? buildWarnings(look, platform, plugins, shell.settings) : []),
    [look, platform, plugins, shell.settings]
  );

  // a change the model would refuse says why, rather than doing nothing without a word. every change lets
  // the last ring go, so a panel never rings again when it is drawn anew
  const make = (next: LcarsChange | null): boolean => {
    setLanded(-1);

    if (!next) {
      return false;
    }

    // a plugin panel can be turned away for more than room, such as a copy already on the setup, and says so
    const outcome = applyChange(face, next);

    if (outcome.face !== face) {
      change(next);
      return true;
    }

    toast(outcome.note || NO_ROOM_HERE);
    return false;
  };

  const tapTileOf = (source: Extract<DragSource, { kind: 'tile' }>) => {
    const readout = source.tile ? null : readoutOf(source.id);
    const reason = readout && look ? reasonFor(look, readout) : undefined;

    if (reason) {
      toast(reason);
      return;
    }

    // a tap puts the panel in the first open slot it fits, as Gridlock's does, and the panel rings once there
    const placed = tapTile(face, open, source);

    if (placed.note) {
      setLanded(-1);
      toast(placed.note);
    } else if (make(placed.change)) {
      setLanded(placed.cell);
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

        const tapped = tapCell(face, open, source.cell);

        setLanded(-1);
        setSheet(tapped.sheet);

        // an open cell with nothing waiting opens the picker on it, as Gridlock's open slots do
        if (tapped.pick >= 0) {
          shell.dispatch({ type: 'pick', at: { cell: tapped.pick } });
        }
      },
      drop: (source, ended) => {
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
    landed,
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
    // the picker opens over the sheet, so the sheet closes under it, and backing out of the picker opens it again
    swapFrom: (cell) => {
      setSheet(-1);
      shell.dispatch({ type: 'pick', at: { cell, swap: true } });
    },
  };

  return <BuildContext.Provider value={build}>{children}</BuildContext.Provider>;
}
