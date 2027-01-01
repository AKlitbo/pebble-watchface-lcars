/**
 * A Plugin panel drawn the way LCARS draws it, as a picture in the open setup's theme: its label bar with the
 * reading's name, then the value with its unit, the other fields under or beside it, and the bar for a gauge
 * in the frame style's own shape. The words change with what the wearer picks, so no shot could hold them.
 *
 * The picture is drawn in the watch's own pixels from the top left corner of the box the panel covers, so on the
 * Build watch every pixel lands where the watch puts it. The bars, their ends, and the gauges are drawn pixel by
 * pixel from widgets.c and panels.c, the Klingon mark and the round ends with the soft edges the watch gives them.
 */

import type { ComponentChild } from 'preact';
import type { PanelView } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import type { Culture, Shape } from '../model/geometry';
import { SHAPE_ROOM } from '../model/plugins';
import type { ThemeBox } from './panel-colours';
import { panelLayout } from './panel-layout';
import { ELLIPSIS_W, LABEL_SIZE, barLine, textWidth, wrapLines } from './panel-text';
import type { PanelWords } from './panel-layout';

/** A shape's box on the watch, in its pixels, the size its pictures are cut at. */
export const SHAPE_BOX: Record<Shape, { width: number; height: number }> = {
  single: { width: 69, height: 30 },
  tall: { width: 69, height: 61 },
  wide: { width: 143, height: 30 },
  full: { width: 143, height: 61 },
};

// cap_foot counts down to the last row of a font's capitals, and an svg baseline sits under that row, so every
// foot the layout gives is drawn a row lower
const BASELINE = 1;

// the bar's height, and where a word's capitals end on it: text_put sits the word on the bar's top on a
// Starfleet frame, and graphics_draw_text a row higher on a Klingon or Romulan one
const BAR_H = 11;
const STARFLEET_WORD_FOOT = 9 + BASELINE;
const CULTURE_WORD_FOOT = 8 + BASELINE;

// widgets.c's measures: the round ends and the black notch inside them, the word's box and its padding
const CAP_W = 8;
const NOTCH = 1;
const LABEL_IN = 8;
const LABEL_PAD = 3;
const KLINGON_MARK_W = 12;
const ROMULAN_MARK_W = 8;
const ROMULAN_TURN = 4;
const ROMULAN_SHORT_MIN = 3;

// a gauge's height, and the segments a plugin's reading counts in, ten percent each
const GAUGE_H = 9;
const SEGMENTS = 10;

// Klingon's triangles and Romulan's tiles, from panels.c
const TRIANGLE_W = 10;
const TRIANGLE_STEP = 6;
const TILE_W = 5;
const TILE_PITCH = 7;
const TILE_LEAN = 2;

/**
 * Pixel pictures, read off the masks the emulator's shots decode to: `#` is the part's colour, `1` a third of it
 * over what is under, and `2` two thirds, the PebbleOS soft edge, and `.` leaves the pixel alone.
 */
export type Pixels = readonly string[];

/** A Starfleet bar's left round end. The right end is the same turned over. */
const CAP: Pixels = ['..1#####', '.2######', '1#######', '########', '########', '########', '########', '########', '1#######', '.2######', '..1#####'];

/** The Klingon mark at a bar's right end, the crown's own triangle. */
const KLINGON_MARK: Pixels = [
  '.....11.....',
  '.....#2.....',
  '....1##1....',
  '....####....',
  '...1####1...',
  '...1####1...',
  '..1######1..',
  '.1########1.',
  '.#########2.',
  '1####2#####1',
  '11111..11111',
];

/** A Klingon gauge's triangles, the one pointing up and the one pointing down, as gpath fills them. */
const TRIANGLE_UP: Pixels = ['..........', '..........', '.....#....', '....##1...', '...1###...', '...####1..', '..2#####..', '.1######1.', '.########.'];
const TRIANGLE_DOWN: Pixels = ['.########.', '.1######1.', '..2#####..', '...####1..', '...1###...', '....##1...', '.....#....', '..........', '..........'];

/** The Romulan tile ahead of a bar's word, each row's start shifted so its top leans right. */
const ROMULAN_TILE_SHIFT = [2, 2, 1, 1, 0, 0];

/** A pixel picture's outline as svg path data, one for its full pixels and one for each soft share. */
export interface PixelPaths {
  full: string;
  third: string;
  twoThirds: string;
}

/**
 * A pixel picture as path data at a spot, a run of full pixels as one box and each soft pixel on its own. Each
 * kind of pixel is one path, since rows drawn as separate rects leave a hairline of the ground between them once
 * the page scales the watch, and a cap then reads as stripes where the watch draws it solid.
 *
 * @param pixels The picture.
 * @param x Its left, in watch pixels.
 * @param y Its top.
 * @param flip Whether to turn it over left to right, for a bar's right end.
 * @return The path data for each kind of pixel.
 */
export function pixelPaths(pixels: Pixels, x: number, y: number, flip = false): PixelPaths {
  const out: PixelPaths = { full: '', third: '', twoThirds: '' };
  const box = (left: number, top: number, width: number) => `M${left} ${top}h${width}v1h${-width}z`;

  pixels.forEach((line, row) => {
    const cells = flip ? [...line].reverse() : [...line];
    let run = -1;

    cells.concat(['.']).forEach((cell, col) => {
      if (cell === '#' && run < 0) {
        run = col;
      }

      if (cell !== '#' && run >= 0) {
        out.full += box(x + run, y + row, col - run);
        run = -1;
      }

      if (cell === '1') {
        out.third += box(x + col, y + row, 1);
      }

      if (cell === '2') {
        out.twoThirds += box(x + col, y + row, 1);
      }
    });
  });

  return out;
}

/** A pixel picture at a spot in one colour, drawn pixel for pixel. */
function PixelPicture({ pixels, x, y, fill, flip = false }: { pixels: Pixels; x: number; y: number; fill: string; flip?: boolean }) {
  const paths = pixelPaths(pixels, x, y, flip);

  return (
    <g fill={fill} shape-rendering="crispEdges">
      {paths.full && <path d={paths.full} />}
      {paths.third && <path d={paths.third} fill-opacity={1 / 3} />}
      {paths.twoThirds && <path d={paths.twoThirds} fill-opacity={2 / 3} />}
    </g>
  );
}

/** The widest line a word wraps to in a width, as graphics_text_layout_get_content_size measures it. */
function contentWidth(word: string, width: number): number {
  return Math.max(0, ...wrapLines(word, LABEL_SIZE, width).map((line) => textWidth(line, LABEL_SIZE)));
}

/**
 * A bar's word in Antonio 10, drawn at the watch's width for it, one line cut to its room. A word cut short ends in
 * the watch's ellipsis, three dots a row wide and two high, which Antonio 10 sits low, under the bar.
 */
function BarWord({ word, room, x, foot, fill }: { word: string; room: number; x: number; foot: number; fill: string }) {
  const line = barLine(word, room);
  const end = x + textWidth(line.text, LABEL_SIZE);

  return (
    <g>
      {line.text && (
        <text x={x} y={foot} font-size={LABEL_SIZE} fill={fill} textLength={textWidth(line.text, LABEL_SIZE)} lengthAdjust="spacingAndGlyphs">
          {line.text}
        </text>
      )}
      {line.ellipsis && [1, 4, 7].map((dot) => <rect key={dot} x={end + dot} y={foot + 2} width={1} height={2} fill={fill} />)}
    </g>
  );
}

/**
 * A Starfleet bar as lcars_bar and lcars_label draw it: a round end each side with a black notch inside it, the
 * body between, and the word in a black holder box from just past the left end, or against the right end under
 * Bar Labels on the right. The box takes the word's widest wrapped line and the word shows its first.
 */
function StarfleetBar({ word, width, box, right }: { word: string; width: number; box: ThemeBox; right: boolean }) {
  const inset = CAP_W + NOTCH;
  const area = right ? { x: LABEL_IN, w: width - 2 * LABEL_IN } : { x: LABEL_IN, w: width - (SHAPE_BOX.single.width - 54) };
  const holder = word ? Math.min(contentWidth(word, area.w) + LABEL_PAD * 2, area.w) : 0;
  const holderX = right ? area.x + area.w - holder : area.x;

  return (
    <g>
      <PixelPicture pixels={CAP} x={0} y={0} fill={box.cap} />
      <rect x={inset} y={0} width={width - inset * 2} height={BAR_H} fill={box.bar} />
      <PixelPicture pixels={CAP} x={width - CAP_W} y={0} fill={box.cap} flip />
      {holder > 0 && <rect x={holderX} y={0} width={holder} height={BAR_H} fill="#000000" />}
      <BarWord word={word} room={holder - LABEL_PAD} x={holderX + LABEL_PAD} foot={STARFLEET_WORD_FOOT} fill={box.word} />
    </g>
  );
}

/**
 * Where a piece of a Klingon or Romulan header starts, flipped across the bar for Bar Labels on the right, as
 * mirrored_x in widgets.c flips the watch's.
 */
function mirroredX(width: number, x: number, w: number, right: boolean): number {
  return right ? width - x - w : x;
}

/**
 * Where a Klingon or Romulan word starts in its box: at the box's left, or against its right end under Bar Labels
 * on the right, as the watch right-aligns it in word_box. A word cut short counts its ellipsis.
 */
function wordX(word: string, boxX: number, room: number, right: boolean): number {
  const line = barLine(word, room);
  const drawn = textWidth(line.text, LABEL_SIZE) + (line.ellipsis ? ELLIPSIS_W : 0);

  return right ? boxX + room - drawn : boxX;
}

/**
 * A Klingon bar as draw_angular_head draws it: the word at the bar's left on the black, a thin rule from just
 * past the word, and the mark at the bar's right end. The rule starts clear of the word's widest wrapped line.
 * Under Bar Labels on the right the whole header is a mirror of that. The mark is the same both ways round in
 * shape, so it only moves.
 */
function KlingonBar({ word, width, box, right }: { word: string; width: number; box: ThemeBox; right: boolean }) {
  const ruleX = (word ? contentWidth(word, width) : 0) + 3;
  const markX = width - KLINGON_MARK_W;
  const room = width - KLINGON_MARK_W - 4;

  return (
    <g>
      {ruleX < markX - 3 && <rect x={mirroredX(width, ruleX, markX - 2 - ruleX, right)} y={4} width={markX - 2 - ruleX} height={2} fill={box.bar} />}
      <PixelPicture pixels={KLINGON_MARK} x={mirroredX(width, markX, KLINGON_MARK_W, right)} y={0} fill={box.cap} />
      <BarWord word={word} room={room} x={wordX(word, right ? KLINGON_MARK_W + 4 : 0, room, right)} foot={CULTURE_WORD_FOOT} fill={box.word} />
    </g>
  );
}

/**
 * A Romulan bar as draw_angular_head draws it: a small leaning tile, the word after it, then a rule from just past
 * the word that turns down at the bar's end, with a shorter one under its right half. Under Bar Labels on the right
 * the whole header is a mirror of that, the tile's lean too.
 */
function RomulanBar({ word, width, box, right }: { word: string; width: number; box: ThemeBox; right: boolean }) {
  const inset = ROMULAN_MARK_W + 2;
  const ruleX = inset + (word ? contentWidth(word, width) : 0) + 3;
  const half = Math.trunc((width - ruleX) / 2);
  const room = width - ROMULAN_MARK_W - 4;

  return (
    <g>
      {ruleX < width - ROMULAN_TURN && (
        <g fill={box.bar}>
          <rect x={mirroredX(width, ruleX, width - ruleX, right)} y={3} width={width - ruleX} height={1} />
          <rect x={mirroredX(width, width - 1, 1, right)} y={3} width={1} height={ROMULAN_TURN} />
          {half >= ROMULAN_SHORT_MIN && <rect x={mirroredX(width, width - 2 - half, half, right)} y={5} width={half} height={1} />}
        </g>
      )}
      <g fill={box.cap}>
        {ROMULAN_TILE_SHIFT.map((shift, row) => (
          <rect key={row} x={mirroredX(width, shift, 6, right)} y={2 + row} width={6} height={1} />
        ))}
      </g>
      <BarWord word={word} room={room} x={wordX(word, right ? 2 : inset, room, right)} foot={CULTURE_WORD_FOOT} fill={box.word} />
    </g>
  );
}

/** How many of a bar's triangles or tiles are lit, to the nearest whole one, as whole_lit counts them. */
export function wholeLit(count: number, lit: number): number {
  const total = SEGMENTS * 100;

  if (lit <= 0) {
    return 0;
  }

  if (lit >= total) {
    return count;
  }

  const nearest = Math.trunc((count * lit + total / 2) / total);

  return nearest < 1 ? 1 : nearest >= count ? count - 1 : nearest;
}

/**
 * One Starfleet segment, its ends rounded where it ends the bar. The round is three pixels on the watch, which at
 * nine rows high takes the corner pixel off and softens the one under it on the left.
 */
function segmentRects(x: number, y: number, width: number, fill: string, left: boolean, right: boolean, key: string): ComponentChild[] {
  if (width <= 0) {
    return [];
  }

  const rects: ComponentChild[] = [];

  for (let row = 0; row < GAUGE_H; row++) {
    const edge = row === 0 || row === GAUGE_H - 1;
    const soft = left && (row === 1 || row === GAUGE_H - 2);
    const from = x + (left && edge ? 1 : 0) + (soft ? 1 : 0);
    const to = x + width - (right && edge ? 1 : 0);

    if (soft) {
      rects.push(<rect key={`${key}s${row}`} x={x} y={y + row} width={1} height={1} fill={fill} fill-opacity={2 / 3} />);
    }

    if (to > from) {
      rects.push(<rect key={`${key}r${row}`} x={from} y={y + row} width={to - from} height={1} fill={fill} />);
    }
  }

  return rects;
}

/**
 * A gauge in the frame style's own shape, nine rows high, from its reading's whole percent as the watch gets it.
 * Starfleet's is ten segments spread over the span, lit part way into the last one. Klingon's is a run of
 * triangles pointing up and down in turn and Romulan's a run of leaning tiles, as many as fit, centred, and lit to
 * the nearest whole one.
 */
function Gauge({ x, y, span, full, box, culture }: { x: number; y: number; span: number; full: number; box: ThemeBox; culture: Culture }) {
  const lit = Math.round(Math.max(0, Math.min(1, full)) * 100) * SEGMENTS;
  const pieces: ComponentChild[] = [];

  if (culture === 'klingon') {
    const count = span < TRIANGLE_W ? 0 : Math.trunc((span - TRIANGLE_W) / TRIANGLE_STEP) + 1;
    const on = wholeLit(count, lit);
    const left = x + Math.trunc((span - (count - 1) * TRIANGLE_STEP - TRIANGLE_W) / 2);

    for (let index = 0; index < count; index++) {
      pieces.push(<PixelPicture key={'t' + index} pixels={index % 2 === 0 ? TRIANGLE_UP : TRIANGLE_DOWN} x={left + index * TRIANGLE_STEP} y={y} fill={index < on ? box.accent : box.unlit} />);
    }
  } else if (culture === 'romulan') {
    const wide = TILE_W + TILE_LEAN;
    const count = span < wide ? 0 : Math.trunc((span - wide) / TILE_PITCH) + 1;
    const on = wholeLit(count, lit);
    const left = x + Math.trunc((span - (count - 1) * TILE_PITCH - wide) / 2);

    for (let index = 0; index < count; index++) {
      for (let row = 0; row < GAUGE_H; row++) {
        const shift = Math.trunc(((GAUGE_H - 1 - row) * (TILE_LEAN + 1)) / GAUGE_H);

        pieces.push(<rect key={`t${index}r${row}`} x={left + index * TILE_PITCH + shift} y={y + row} width={TILE_W} height={1} fill={index < on ? box.accent : box.unlit} />);
      }
    }
  } else {
    for (let index = 0; index < SEGMENTS; index++) {
      const left = x + Math.trunc((index * span) / SEGMENTS);
      const width = x + Math.trunc(((index + 1) * span) / SEGMENTS) - 1 - left;
      const share = Math.max(0, Math.min(100, lit - index * 100));
      const litWidth = Math.trunc((width * share) / 100);
      const first = index === 0;
      const last = index === SEGMENTS - 1;

      pieces.push(...segmentRects(left, y, width, box.unlit, first, last, 'u' + index));

      // a part lit segment keeps only its left round, and only once it is wide enough to hold it
      const whole = litWidth >= width;

      pieces.push(...segmentRects(left, y, litWidth, box.accent, first && (whole || litWidth >= 6), last && whole, 'l' + index));
    }
  }

  return <g shape-rendering="crispEdges">{pieces}</g>;
}

/** One run of words, drawn at the watch's own width so a long reading stops where the watch's does. */
function Words({ words, box, missing }: { words: PanelWords; box: ThemeBox; missing: boolean }) {
  const fill = words.kind === 'value' && !missing ? box.value : box.sub;

  return words.text ? (
    <text x={words.x} y={words.foot + BASELINE} font-size={words.size} fill={fill} textLength={words.width} lengthAdjust="spacingAndGlyphs">
      {words.text}
    </text>
  ) : null;
}

/** Where the panel sits, from what the watch draws it in. */
export interface PreviewFit {
  /** The box it covers, in watch pixels, which the picture fills one to one. */
  width: number;
  height: number;
  /** The bar's width, one cell's or stretched across both columns. */
  bar: number;
  /** How far a single's reading runs from the cell's left edge. */
  reach: number;
  /** Whether the frame is drawn under it, so the picture leaves its own ground clear rather than black. */
  onFrame: boolean;
}

interface Props {
  view: PanelView;
  shape: Shape;
  /** Whether the panel is in the Rows style, which a tall or full one with more than one field draws as rows. */
  rows: boolean;
  box: ThemeBox;
  culture: Culture;
  /** The most fields it shows, the shape's room on the watch. */
  room: number;
  /** The word on the bar: why there is no reading, or the reading's name. */
  word: string;
  /** Whether the first field has no reading to show, which draws its dash in the caption colour. */
  missing: boolean;
  /** Whether the name sits at the right of the bar, under Bar Labels on the right, which flips a Klingon or Romulan header. */
  labelsRight: boolean;
  /** Whether the watch is round, where a full panel keeps further in. */
  round: boolean;
  /** Whether the first field comes with an icon, whose room the watch keeps beside the value. */
  icon: boolean;
  fit: PreviewFit;
}

/**
 * How many fields after the first a panel shows, as panel_plugin.c lays it out. A single shows only its first.
 * In Rows, a wide puts a second field beside the first, and a tall or a full gives every field a line. In Big
 * Value they go on caption lines: one on a wide unless a goal's note takes it, two on a tall but only one under
 * a bar, less one for a note, and every other field on a full, which lists them at its right.
 *
 * @param view What the panel shows.
 * @param shape The shape it is placed at.
 * @param rows Whether the panel is in the Rows style.
 * @return The fields after the first that show.
 */
export function captionRoomOf(view: PanelView, shape: Shape, rows: boolean): number {
  const first = view.fields[0];
  const others = Math.max(0, view.fields.length - 1);
  const note = first && first.note.length > 0 ? 1 : 0;
  const bar = first && first.bar !== null;

  if (shape === 'single') {
    return 0;
  }

  if (rows) {
    return Math.min(others, shape === 'wide' ? 1 : SHAPE_ROOM[shape] - 1);
  }

  if (shape === 'full') {
    return others;
  }

  const lines = shape === 'wide' ? 1 : bar ? 1 : 2;

  return Math.max(0, Math.min(others, lines - note));
}

/**
 * The panel's picture, one watch pixel to one of the box it covers, from that box's top left corner. Its words and
 * bars go where panel-layout.ts puts them, which lays a panel out the way panel_plugin.c does. A dim square holds
 * the place of the plugin's icon, which only the watch receives. On the Build watch the frame shows through
 * between them, as it does on the wrist, and on its own the panel sits on black.
 *
 * @param props What it shows, its shape, its style, its colours, its frame style, the watch, and where it sits.
 * @return The picture.
 */
export function PanelPreview({ view, shape, rows, box, culture, room, word, missing, labelsRight, round, icon, fit }: Props) {
  const { width, height } = fit;
  const layout = panelLayout(view, shape, rows, room, round, icon, fit.reach);

  return (
    <svg class="lp-preview" viewBox={`0 0 ${width} ${height}`} preserveAspectRatio={fit.onFrame ? 'xMinYMin meet' : 'xMidYMid meet'} font-family="Antonio, 'Arial Narrow', sans-serif" font-weight="700" aria-hidden="true">
      {!fit.onFrame && <rect x={0} y={0} width={width} height={height} fill="#000000" />}
      {/* the bar's pieces keep to whole pixels, as the watch's do, so the page's scaling never softens or splits them */}
      <g shape-rendering="crispEdges">
        {culture === 'klingon' ? <KlingonBar word={word} width={fit.bar} box={box} right={labelsRight} /> : culture === 'romulan' ? <RomulanBar word={word} width={fit.bar} box={box} right={labelsRight} /> : <StarfleetBar word={word} width={fit.bar} box={box} right={labelsRight} />}
      </g>
      {layout.bars.map((bar, index) => (
        <Gauge key={'g' + index} x={bar.x} y={bar.y} span={bar.span} full={bar.full} box={box} culture={culture} />
      ))}
      {/* the plugin's icon arrives on the watch alone, so its place holds a dim square of the icon's size */}
      {layout.icon && <rect x={layout.icon.x} y={layout.icon.y} width={14} height={14} rx={2} fill={box.sub} opacity={0.35} />}
      {layout.words.map((words, index) => (
        <Words key={'w' + index} words={words} box={box} missing={missing} />
      ))}
    </svg>
  );
}
