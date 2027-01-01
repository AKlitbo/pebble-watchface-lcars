/**
 * Where a Plugin panel's words and bars go, laid out from the same measures panel_plugin.c and panel_parts.h use,
 * so the page's picture of a panel shows what the watch draws: the same sizes, the same cut, and the same places.
 * Places are in the watch's pixels from the panel's top left corner, its label bar's top, with the body starting
 * where PANEL_BAR_GAP puts it. The page has no icon to draw, but a panel whose first field comes with one keeps the
 * icon's room, so its value fits in what the watch leaves it.
 */

import type { PanelView } from '../../../paf/plugins/settings/app/plugins/plugin-view';
import type { Shape } from '../model/geometry';
import { BIG_SIZES, LABEL_SIZE, LINE_SIZES, fitRow, fitSize, fitSmall, fitValue, textWidth } from './panel-text';
import type { FittedValue } from './panel-text';

// the measures panel_plugin.c lays a panel out by, from panel_parts.h and panels.c
const BODY_TOP = 12;
const TEXT_LIFT = 1;
const WIDE_RIGHT = 2;
const ROW_GAP = 4;
const ROW_BAR_MIN = 20;
const NOTE_SPAN = 60;
const PROGRESS_BAR_H = 9;
const TALL_PAD = 3;
const TALL_BIG_FOOT = 21;
const TALL_SUB_FOOT = 33;
const TALL_SEGMENTS = 10;
const STATS_ROW_H = 12;
const FULL_ROW_H = 15;
const TALL_ROW_H = 13;
const GLYPH_W = 3;
const GLYPH = 14;
const ICON_GAP = 3;
const CELL_W = 69;
// how far a single's reading runs on Tactical's first column, where a panel on its own is drawn
const TILE_REACH = 71;
const PANEL_W = 142;

/** The measures that differ on a round watch, where a full panel keeps further in so its last line clears the ring. */
function measures(round: boolean) {
  return round ? { chartLeft: 7, valueRight: 5, statsX: 80, tallBarY: 35 } : { chartLeft: 4, valueRight: 3, statsX: 78, tallBarY: 38 };
}

/** Where the foot of a size's capitals sits below the top of its box, cap_foot in panels.c. */
export function capFoot(size: number): number {
  return ({ 20: 19, 16: 15, 14: 13, 12: 11 } as Record<number, number>)[size] ?? 9;
}

/** One run of words the panel draws. */
export interface PanelWords {
  text: string;
  size: number;
  /** The left edge of the words. */
  x: number;
  /** The foot of their capitals. */
  foot: number;
  /** How wide the watch draws them. */
  width: number;
  /** What they are, which decides their colour: a value, a unit, a caption, or a row's name. */
  kind: 'value' | 'unit' | 'small' | 'label';
}

/** One bar the panel draws for a reading with a range. */
export interface PanelBar {
  x: number;
  y: number;
  span: number;
  /** How far along, 0 to 1. */
  full: number;
}

/** The panel's words and bars, and where its icon goes when it has one. */
export interface PanelLayout {
  words: PanelWords[];
  bars: PanelBar[];
  /** The icon's top left corner, or null for none. Its box is the 14 px a panel glyph takes. */
  icon: { x: number; y: number } | null;
}

/** A field's value without the unit the view keeps on its end. */
function numberOf(value: string, unit: string | undefined): string {
  return unit && value.endsWith(' ' + unit) ? value.slice(0, value.length - unit.length - 1) : value;
}

/** A fitted value's words, its unit after it, starting at a room's left edge. */
function valueWords(fitted: FittedValue, left: number, foot: number): PanelWords[] {
  const x = left + fitted.x;
  const words: PanelWords[] = [{ text: fitted.value, size: fitted.size, x, foot, width: fitted.valueWidth, kind: 'value' }];

  if (fitted.unit) {
    words.push({ text: fitted.unit, size: fitted.unitSize, x: x + fitted.valueWidth + 2, foot, width: fitted.width - fitted.valueWidth - 2, kind: 'unit' });
  }

  return words;
}

/** A small line's words in a room. */
function smallWords(text: string, left: number, room: number, foot: number, align: 'left' | 'centre' | 'right'): PanelWords {
  const fitted = fitSmall(text, room);
  const width = textWidth(fitted.text, fitted.size);
  const x = align === 'centre' ? left + Math.trunc((room - width) / 2) : align === 'right' ? left + room - width : left;

  return { text: fitted.text, size: fitted.size, x, foot, width, kind: 'small' };
}

/** One row's words and its bar, as draw_row lays it out. */
function rowParts(field: PanelView['fields'][number], left: number, room: number, foot: number, bar: boolean, layout: PanelLayout): void {
  const row = fitRow(field.label, numberOf(field.value, field.unit), field.unit || '', room);

  layout.words.push(...valueWords(row.value, left, foot));

  if (!row.label) {
    return;
  }

  const labelWidth = textWidth(row.label, LABEL_SIZE);

  layout.words.push({ text: row.label, size: LABEL_SIZE, x: left, foot, width: labelWidth, kind: 'label' });

  const barX = left + labelWidth + ROW_GAP;
  const barSpan = left + room - row.value.width - ROW_GAP - barX;

  if (bar && field.bar !== null && barSpan >= ROW_BAR_MIN) {
    layout.bars.push({ x: barX, y: foot - PROGRESS_BAR_H, span: barSpan, full: field.bar });
  }
}

/**
 * The small lines a panel says under or beside its value, in the order they give way: a goal's note, then the
 * other fields, as caption_lines gives them.
 */
function captionLines(fields: PanelView['fields'], max: number): string[] {
  const first = fields[0];
  const lines = first && first.note.length > 0 ? [first.note.join(' ')] : [];

  fields.slice(1).forEach((field) => lines.push(field.value));
  return lines.slice(0, max);
}

/**
 * Lays a panel out the way panel_plugin.c draws it.
 *
 * @param view What the panel shows.
 * @param shape The shape it is placed at.
 * @param rows Whether it is in the Rows style.
 * @param room The most fields the shape shows.
 * @param round Whether the watch is round, where a full panel keeps further in.
 * @param icon Whether the first field comes with an icon, which the watch draws beside its value.
 * @param reach How far a single's reading may run from the cell's left edge, the grid's col_right for its column.
 * @return Its words and bars.
 */
export function panelLayout(view: PanelView, shape: Shape, rows: boolean, room: number, round: boolean, icon = false, reach = TILE_REACH): PanelLayout {
  const fields = view.fields.slice(0, room);
  const first = fields[0];
  const layout: PanelLayout = { words: [], bars: [], icon: null };
  const iconRoom = GLYPH + ICON_GAP;
  const measure = measures(round);

  if (!first) {
    return layout;
  }

  const unit = first.unit || '';
  const number = numberOf(first.value, first.unit);

  if (shape === 'single') {
    // the value box runs from past the glyph to the column's right edge, on the single readouts' line
    const left = icon ? GLYPH_W + iconRoom : GLYPH_W;
    const foot = 11 + capFoot(16);

    layout.icon = icon ? { x: GLYPH_W, y: 13 } : null;

    layout.words.push(...valueWords(fitValue(number, unit, LINE_SIZES, reach - left, 'left'), left, foot));
    return layout;
  }

  if (shape === 'wide') {
    const left = icon ? 3 + iconRoom : 3;
    const right = PANEL_W - WIDE_RIGHT;
    const foot = BODY_TOP - TEXT_LIFT + capFoot(16);

    layout.icon = icon ? { x: 3, y: BODY_TOP + 1 } : null;

    if (rows && fields.length > 1) {
      const middle = PANEL_W / 2;

      layout.words.push(...valueWords(fitValue(number, unit, LINE_SIZES, middle - ROW_GAP - left, 'left'), left, foot));

      const second = fields[1];

      layout.words.push(...valueWords(fitValue(numberOf(second.value, second.unit), second.unit || '', LINE_SIZES, right - middle - ROW_GAP, 'left'), middle + ROW_GAP, foot));
      return layout;
    }

    let end = right;

    if (first.bar !== null) {
      const barX = right - (NOTE_SPAN - 1);

      layout.bars.push({ x: barX, y: BODY_TOP + 4, span: NOTE_SPAN, full: first.bar });
      end = barX - 4;
    }

    const value = fitValue(number, unit, LINE_SIZES, end - left, 'left');
    const from = left + value.width + ROW_GAP;
    const caption = captionLines(fields, 1)[0];

    layout.words.push(...valueWords(value, left, foot));

    // the caption follows the value beside a bar, and stands against the right end without one
    if (caption && end - from > ROW_BAR_MIN) {
      layout.words.push(smallWords(caption, from, end - from, foot, first.bar !== null ? 'left' : 'right'));
    }

    return layout;
  }

  if (shape === 'tall') {
    const left = TALL_PAD;
    const span = CELL_W - TALL_PAD * 2;

    if (rows && fields.length > 1) {
      fields.forEach((field, index) => rowParts(field, left, span, BODY_TOP + capFoot(12) + index * TALL_ROW_H, false, layout));
      return layout;
    }

    const lines = captionLines(fields, 3);
    const foot = BODY_TOP + TALL_BIG_FOOT;

    if (icon) {
      // the icon and the value are centred together, and the value sits after the icon at the left of what is left
      // the watch measures the value at the size it fits, uncut, so one too long for any size starts at the left
      const measured = number.slice(0, 23);
      const valueWidth = textWidth(measured, fitSize(measured, span - iconRoom, BIG_SIZES));
      const start = Math.max(left, left + Math.trunc((span - iconRoom - valueWidth) / 2));

      layout.icon = { x: start, y: foot - 8 - GLYPH / 2 };
      layout.words.push(...valueWords(fitValue(number, unit, BIG_SIZES, left + span - start - iconRoom, 'left'), start + iconRoom, foot));
    } else {
      layout.words.push(...valueWords(fitValue(number, unit, BIG_SIZES, span, 'centre'), left, foot));
    }

    if (lines[0]) {
      layout.words.push(smallWords(lines[0], left, span, BODY_TOP + TALL_SUB_FOOT, 'centre'));
    }

    if (first.bar !== null) {
      // every segment takes the same whole number of pixels, and the bar is centred in what is left
      const barRoom = span + 1;
      const bar = Math.trunc(barRoom / TALL_SEGMENTS) * TALL_SEGMENTS;

      layout.bars.push({ x: left + Math.trunc((barRoom - bar) / 2), y: BODY_TOP + measure.tallBarY, span: bar, full: first.bar });
    } else if (lines[1]) {
      layout.words.push(smallWords(lines[1], left, span, BODY_TOP + measure.tallBarY + PROGRESS_BAR_H, 'centre'));
    }

    return layout;
  }

  const left = measure.chartLeft;
  const right = PANEL_W - measure.valueRight;

  if (rows && fields.length > 1) {
    fields.forEach((field, index) => rowParts(field, left, right - left, BODY_TOP + capFoot(12) + index * FULL_ROW_H, true, layout));
    return layout;
  }

  // the other fields take the right hand column, so the first keeps to the left of it
  const statsX = measure.statsX;
  const bigRight = fields.length > 1 ? statsX - ROW_GAP : right;

  const valueX = icon ? left + iconRoom : left;

  layout.icon = icon ? { x: left, y: BODY_TOP + TALL_BIG_FOOT - 8 - GLYPH / 2 } : null;
  layout.words.push(...valueWords(fitValue(number, unit, BIG_SIZES, bigRight - valueX, 'left'), valueX, BODY_TOP + TALL_BIG_FOOT));

  if (first.note.length > 0) {
    layout.words.push(smallWords(first.note.join(' '), left, bigRight - left, BODY_TOP + TALL_SUB_FOOT, 'left'));
  }

  fields.slice(1).forEach((field, index) => rowParts(field, statsX, right - statsX, BODY_TOP - TEXT_LIFT + index * STATS_ROW_H * 2 + capFoot(12) + 1, false, layout));

  if (first.bar !== null) {
    layout.bars.push({ x: left, y: BODY_TOP + measure.tallBarY, span: right - left, full: first.bar });
  }

  return layout;
}
