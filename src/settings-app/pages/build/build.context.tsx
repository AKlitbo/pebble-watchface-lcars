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
import { useContext, useEffect, useLayoutEffect, useMemo, useRef, useState } from 'preact/hooks';
import { useFace, useShell } from '../../../../paf/plugins/settings/app/context';
import { usePointerDrag } from '../../../../paf/plugins/settings/app/drag/pointer';
import type { PointerDrag } from '../../../../paf/plugins/settings/app/drag/pointer';
import type { PluginPageAction } from '../../../../paf/plugins/settings/app/plugins/page-state';
import type { LcarsState, PickAt } from '../../face';
import type { PluginWarning } from '../../../../paf/ts/plugin-sources/warnings';
import type { LcarsChange, LcarsFace } from '../../models/doc';
import type { Shape } from '../../models/geometry';
import type { Look } from '../../services/setup-look';
import { drawsMirrored } from '../../services/setup-look';
import { hasHeartSensor } from '../../models/watch';
import { readoutOf } from '../../models/catalogue';
import { cellAt, cellBoxes, screenOf } from './cells';
import type { Box, Screen } from './cells';
import { applyChange } from '../../services/apply';
import { lookAt } from '../plugins/spots';
import { dropChange, landingAt, tapCell, tapTile } from './drop';
import type { DragSource, Landing } from './drop';
import { reasonFor } from './palette';
import type { Tab } from './palette';
import { edgeReach } from './targets';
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
  const look = lookAt(face, open);
  const screen = screenOf(platform);
  const layout = look ? look.layout : -1;
  const mirrored = look ? drawsMirrored(look) : false;
  const boxes = useMemo(() => (layout >= 0 ? cellBoxes(layout, mirrored, platform) : []), [layout, mirrored, platform]);
  const [sheet, setSheet] = useState(-1);
  const [landed, setLanded] = useState(-1);
  const [size, setSize] = useState<Tab>('single');
  const [chips, setChips] = useState<Partial<Record<Shape, string>>>({});
  const watch = useRef<HTMLDivElement>(null);
  const swapBack = shell.state.swapBack;

  // a ring and an open panel sheet name a cell of the setup and layout they were made on, and the same cell
  // elsewhere is another panel or none, so opening another setup or moving this one to another layout lets go
  // of them. it runs before the paint, so the sheet never shows over the wrong panel for a frame
  useLayoutEffect(() => {
    setSheet(-1);
    setLanded(-1);
  }, [open, layout]);

  // backing out of a Swap Panel picker hands back the panel it was swapping, whose sheet opens again
  useEffect(() => {
    if (swapBack) {
      setSheet(swapBack.cell);
    }
  }, [swapBack]);
  const toast = (text: string) => shell.dispatch({ type: 'toast', text });
  const plugins = shell.catalogue.plugins;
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

    // a heart rate cell on a watch with no sensor shows its stand-in, so the toast names the stand-in
    const named = next.type === 'clear' && !hasHeartSensor(platform) ? { ...next, noHeartSensor: true } : next;
    // a plugin panel can be turned away for more than room, such as a copy already on the setup, and says so
    const outcome = applyChange(face, named);

    if (outcome.face !== face) {
      change(named);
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
      // a slot's button runs past a square screen's edge, so a point there is still over the watch, at the
      // nearest spot on the screen. counted off the watch, a press there that moved a little would remove it
      const reach = edgeReach(screen.width, screen.height);
      const inside = x >= rect.left - reach && x <= rect.right + reach && y >= rect.top - reach && y <= rect.bottom + reach;
      const scale = rect.width / screen.width;
      const spot = {
        x: Math.min(Math.max((x - rect.left) / scale, 0), screen.width),
        y: Math.min(Math.max((y - rect.top) / scale, 0), screen.height),
      };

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
