/**
 * A Plugin panel drawn the way LCARS draws it, as a picture in the open setup's theme: its label bar with the
 * reading's name, then the value with its unit, the other fields under or beside it, and the bar for a gauge
 * in the frame style's own shape. The words change with what the wearer picks, so no shot could hold them, and
 * the picture is drawn in the watch's own pixels and scaled to fit wherever it shows.
 */

import type { PanelView } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import type { Culture, Shape } from '../model/geometry';
import type { ThemeBox } from './panel-colours';

/** A shape's box on the watch, in its pixels, the size its pictures are cut at. */
export const SHAPE_BOX: Record<Shape, { width: number; height: number }> = {
  single: { width: 69, height: 30 },
  tall: { width: 69, height: 61 },
  wide: { width: 143, height: 30 },
  full: { width: 143, height: 61 },
};

// the label bar's height and the round end each side of it on a Starfleet frame
const BAR = 9;
const CAP = 6;

// the name's size in the label bar, the watch's small label lettering
const LABEL_SIZE = 8;

// Antonio's capitals run about this wide for each pixel of height, which places the bar after the name
const CHAR_WIDTH = 0.46;

/** How wide a line of capitals runs at a size, near enough to leave the bar room after it. */
function textWidth(text: string, size: number): number {
  return text.length * size * CHAR_WIDTH;
}

/**
 * The label bar, as the frame draws it over a panel: on a Starfleet frame a bar with round ends and the name in
 * a black box over it, and on a Klingon or Romulan frame a rule with a small mark beside the name. The name sits
 * at the left, or at the right under Bar Labels on the right.
 */
function LabelBar({ name, width, box, culture, right }: { name: string; width: number; box: ThemeBox; culture: Culture; right: boolean }) {
  const half = BAR / 2;
  const words = textWidth(name, LABEL_SIZE);
  const wordX = right ? width - CAP - 2 - words : CAP + 2;
  const holder = name ? <rect x={wordX - 2} y={0} width={words + 4} height={BAR} fill="#000000" /> : null;
  // the bar's word is the theme's, whatever Sub colour the panel's own words take
  const word = name ? (
    <text x={wordX} y={BAR - 1} font-size={LABEL_SIZE} fill={box.word}>
      {name}
    </text>
  ) : null;

  // a Klingon rule ends in a triangle at its right, and a Romulan one has a small tile ahead of the word
  if (culture === 'klingon') {
    return (
      <g>
        <rect x={0} y={half - 1} width={width} height={2} fill={box.bar} />
        {holder}
        <polygon points={`${width - 7},${half} ${width - 1},1 ${width - 1},${BAR - 1}`} fill={box.cap} />
        {word}
      </g>
    );
  }

  if (culture === 'romulan') {
    return (
      <g>
        <rect x={0} y={half - 1} width={width} height={2} fill={box.bar} />
        {holder}
        <rect x={0} y={2} width={4} height={BAR - 4} fill={box.cap} />
        {word}
      </g>
    );
  }

  return (
    <g>
      <path d={`M${CAP},0 H${half} A${half},${half} 0 0 0 ${half},${BAR} H${CAP} Z`} fill={box.cap} />
      <rect x={CAP + 1} y={0} width={width - 2 * CAP - 2} height={BAR} fill={box.bar} />
      <path d={`M${width - CAP},0 H${width - half} A${half},${half} 0 0 1 ${width - half},${BAR} H${width - CAP} Z`} fill={box.cap} />
      {holder}
      {word}
    </g>
  );
}

/** A gauge's bar in the frame style's own shape: segments, triangles on Klingon, slanted tiles on Romulan. */
function Gauge({ x, y, span, full, box, culture }: { x: number; y: number; span: number; full: number; box: ThemeBox; culture: Culture }) {
  const count = 10;
  const step = span / count;
  const lit = Math.round(Math.max(0, Math.min(1, full)) * count);
  const pieces = [];

  for (let index = 0; index < count; index++) {
    const left = x + index * step;
    const fill = index < lit ? box.accent : '#555555';
    let points = `${left},${y} ${left + step - 1},${y} ${left + step - 1},${y + 5} ${left},${y + 5}`;

    if (culture === 'klingon') {
      points = `${left},${y + 5} ${left + (step - 1) / 2},${y} ${left + step - 1},${y + 5}`;
    } else if (culture === 'romulan') {
      points = `${left + 1.5},${y} ${left + step},${y} ${left + step - 2},${y + 5} ${left - 0.5},${y + 5}`;
    }

    pieces.push(<polygon key={index} points={points} fill={fill} />);
  }

  return <g>{pieces}</g>;
}

/** A value with its unit after it, small, on one line set by the foot of its capitals. */
function Value({ x, y, value, unit, size, box, anchor = 'start' }: { x: number; y: number; value: string; unit?: string; size: number; box: ThemeBox; anchor?: 'start' | 'middle' }) {
  const number = unit && value.endsWith(' ' + unit) ? value.slice(0, value.length - unit.length - 1) : value;
  const missing = number === '--';

  return (
    <text x={x} y={y} font-size={size} fill={missing ? box.sub : box.value} text-anchor={anchor}>
      {number}
      {unit && !missing && (
        <tspan font-size={Math.max(8, Math.round(size / 2))} fill={box.sub} dx={2}>
          {unit}
        </tspan>
      )}
    </text>
  );
}

/** A field's name and value as one short row, for the fields after the first. */
function Row({ x, y, right, label, value, box }: { x: number; y: number; right: number; label: string; value: string; box: ThemeBox }) {
  return (
    <g>
      <text x={x} y={y} font-size={9} fill={box.sub}>
        {label}
      </text>
      <text x={right} y={y} font-size={11} fill={box.value} text-anchor="end">
        {value}
      </text>
    </g>
  );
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
  /** Whether the frame draws its label bar, which a panel with its border off goes without. */
  bordered: boolean;
  /** Whether the name sits at the right of the bar, under Bar Labels on the right, which only a Starfleet frame follows. */
  labelsRight: boolean;
}

/** A small line of words, a caption, in the panel's Sub colour. */
function Caption({ x, y, words, box, anchor = 'start' }: { x: number; y: number; words: string; box: ThemeBox; anchor?: 'start' | 'middle' | 'end' }) {
  return (
    <text x={x} y={y} font-size={10} fill={box.sub} text-anchor={anchor}>
      {words}
    </text>
  );
}

/**
 * How many fields after the first a Big style panel shows on a caption line, as panel_plugin.c lays it out: none
 * on a single, one on a wide unless a goal's note takes it, two on a tall but only one under a bar, less one for
 * a note, and every other field on a full, which lists them at its right.
 *
 * @param view What the panel shows.
 * @param shape The shape it is placed at.
 * @return The fields after the first that show.
 */
export function captionRoomOf(view: PanelView, shape: Shape): number {
  const first = view.fields[0];
  const others = Math.max(0, view.fields.length - 1);
  const note = first && first.note.length > 0 ? 1 : 0;
  const bar = first && first.bar !== null;

  if (shape === 'single') {
    return 0;
  }

  if (shape === 'full') {
    return others;
  }

  const lines = shape === 'wide' ? 1 : bar ? 1 : 2;

  return Math.max(0, Math.min(others, lines - note));
}

/**
 * The panel's picture, filling the box it sits in with its proportions kept. It lays a panel out the way
 * panel_plugin.c does, the Big style with its caption lines and bar, or the Rows style's name and value rows on
 * a tall or full panel with more than one field. The plugin's icon is left out.
 *
 * @param props What it shows, its shape, its style, its colours, and its frame style.
 * @return The picture.
 */
export function PanelPreview({ view, shape, rows, box, culture, room, bordered, labelsRight }: Props) {
  const { width, height } = SHAPE_BOX[shape];
  const fields = view.fields.slice(0, room);
  const first = fields[0];
  const body = BAR + 2;
  const parts = [];
  const note = first && first.note.length > 0 ? [first.note.join(' ')] : [];
  // a caption line is a field's value with its unit, after the first field's note when it has one
  const captions = [...note, ...fields.slice(1, 1 + captionRoomOf(view, shape)).map((field) => field.value)];

  if (box.background !== 'transparent') {
    parts.push(<rect key="fill" x={0} y={body} width={width} height={height - body} fill={box.background} />);
  }

  if (first && rows && fields.length > 1 && (shape === 'tall' || shape === 'full')) {
    fields.forEach((field, index) => {
      const y = body + 9 + index * (shape === 'full' ? 15 : 13);

      parts.push(<Row key={'r' + index} x={3} y={y} right={width - 3} label={field.label} value={field.value} box={box} />);

      if (shape === 'full' && field.bar !== null) {
        parts.push(<Gauge key={'g' + index} x={width / 2 - 20} y={y - 6} span={40} full={field.bar} box={box} culture={culture} />);
      }
    });
  } else if (first && shape === 'single') {
    parts.push(<Value key="v" x={3} y={height - 3} value={first.value} unit={first.unit} size={17} box={box} />);
  } else if (first && shape === 'wide') {
    parts.push(<Value key="v" x={3} y={height - 3} value={first.value} unit={first.unit} size={16} box={box} />);

    if (first.bar !== null) {
      parts.push(<Gauge key="g" x={width - 62} y={body + 4} span={60} full={first.bar} box={box} culture={culture} />);
    }

    // the caption follows the value beside a bar, and stands against the right end without one. beside a bar
    // the watch leaves it off with 20 px or less between the value and the bar
    const after = 3 + textWidth(first.value, 16) + 4;
    const space = first.bar !== null ? width - 62 - 4 - after : width;

    if (captions[0] && space > 20) {
      parts.push(<Caption key="c" x={first.bar !== null ? after : width - 3} y={height - 4} words={captions[0]} box={box} anchor={first.bar !== null ? 'start' : 'end'} />);
    }
  } else if (first && shape === 'tall') {
    parts.push(<Value key="v" x={width / 2} y={body + 21} value={first.value} unit={first.unit} size={20} box={box} anchor="middle" />);

    if (captions[0]) {
      parts.push(<Caption key="c0" x={width / 2} y={body + 33} words={captions[0]} box={box} anchor="middle" />);
    }

    if (first.bar !== null) {
      parts.push(<Gauge key="g" x={3} y={body + 38} span={width - 6} full={first.bar} box={box} culture={culture} />);
    } else if (captions[1]) {
      parts.push(<Caption key="c1" x={width / 2} y={body + 47} words={captions[1]} box={box} anchor="middle" />);
    }
  } else if (first) {
    parts.push(<Value key="v" x={4} y={body + 21} value={first.value} unit={first.unit} size={22} box={box} />);

    if (note[0]) {
      parts.push(<Caption key="n" x={4} y={body + 33} words={note[0]} box={box} />);
    }

    fields.slice(1).forEach((field, index) => {
      parts.push(<Row key={'r' + index} x={78} y={body + 10 + index * 24} right={width - 3} label={field.label} value={field.value} box={box} />);
    });

    if (first.bar !== null) {
      parts.push(<Gauge key="g" x={4} y={body + 38} span={width - 8} full={first.bar} box={box} culture={culture} />);
    }
  }

  return (
    <svg class="lp-preview" viewBox={`0 0 ${width} ${height}`} preserveAspectRatio="xMidYMid meet" font-family="Antonio, 'Arial Narrow', sans-serif" font-weight="700" aria-hidden="true">
      {/* the watch's black under the whole panel, so the frame picture's own panel never shows through */}
      <rect x={0} y={0} width={width} height={height} fill="#000000" />
      {bordered && <LabelBar name={view.header || ''} width={width} box={box} culture={culture} right={labelsRight && culture === null} />}
      {parts}
    </svg>
  );
}
