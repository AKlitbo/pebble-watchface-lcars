/**
 * How a Plugin panel's words fit, worked out the way panel_plugin.c fits them on the watch: a value steps down
 * through its sizes until it fits with its unit, then drops its unit and loses characters from its end, a small
 * line steps from Antonio 12 to 10 and is cut the same way, and a row's name gets what its value leaves. Every
 * width is the watch's own, from the fonts the build makes, so the page steps down and cuts where the watch does.
 */

import { ANTONIO_WIDTHS, WIDTHS_FIRST } from './antonio-widths.g';

/** The sizes a big value steps down through, a tall or full panel's. */
export const BIG_SIZES = [20, 16, 14, 12];

/** The sizes a line's value steps down through, a single or wide panel's. */
export const LINE_SIZES = [16, 14, 12];

/** The sizes a small line or a row's value steps through. */
export const SMALL_SIZES = [12, 10];

/** The size a row's name is set in. */
export const LABEL_SIZE = 10;

// the watch keeps a value in 24 bytes and a caption line in 32, a byte each for the end
const VALUE_MAX = 23;
const LINE_MAX = 31;

// the room between a value and its unit, and between a row's name and its value
const UNIT_GAP = 2;
const ROW_GAP = 4;

/**
 * How wide the watch draws some text at a size, each character's advance added up. A character past the table
 * takes a question mark's width, which the phone never sends, since it fits every word to these characters.
 *
 * @param text The text.
 * @param size The Antonio size.
 * @return The width in watch pixels.
 */
export function textWidth(text: string, size: number): number {
  const row = ANTONIO_WIDTHS[size];
  let width = 0;

  for (const char of text) {
    const at = char.charCodeAt(0) - WIDTHS_FIRST;

    width += row[at >= 0 && at < row.length ? at : '?'.charCodeAt(0) - WIDTHS_FIRST];
  }

  return width;
}

/** The first size the text fits at, or the last however long it runs, as fit_from does. */
export function fitSize(text: string, width: number, sizes: number[]): number {
  return sizes.find((size, index) => index < sizes.length - 1 && textWidth(text, size) <= width) ?? sizes[sizes.length - 1];
}

/** The text with characters dropped from its end until it fits, as cut_to does. */
export function cutTo(text: string, size: number, width: number): string {
  let cut = text;

  while (cut.length > 0 && textWidth(cut, size) > width) {
    cut = cut.slice(0, -1);
  }

  return cut;
}

/**
 * Text broken into lines that fit a width, as the watch wraps a word on a bar: at the spaces, with a word too long
 * for a line of its own broken where it runs out of room.
 *
 * @param text The text.
 * @param size The Antonio size.
 * @param width The room each line has.
 * @return The lines, none for empty text.
 */
export function wrapLines(text: string, size: number, width: number): string[] {
  const lines: string[] = [];
  let line = '';

  for (const word of text.split(' ').filter(Boolean)) {
    const joined = line ? line + ' ' + word : word;

    if (textWidth(joined, size) <= width) {
      line = joined;
      continue;
    }

    if (line) {
      lines.push(line);
    }

    let rest = word;

    // a word longer than a whole line goes on in pieces, each as much as fits
    while (textWidth(rest, size) > width && rest.length > 1) {
      const piece = cutTo(rest, size, width) || rest.slice(0, 1);

      lines.push(piece);
      rest = rest.slice(piece.length);
    }

    line = rest;
  }

  return line ? [...lines, line] : lines;
}

/** How far Antonio 10's ellipsis runs, which the watch makes room for at the end of a word too long for its bar. */
export const ELLIPSIS_W = 9;

/**
 * A bar's word as the watch draws it in one line: the first line it wraps to, and when more follows, that line cut
 * until an ellipsis fits after it. A line that wrapped at a space keeps the space while it is whole, so its first
 * cut takes the space and the letter before it. Matched against emery shots of long names on all three frame
 * styles.
 *
 * @param word The word.
 * @param room How wide its box is.
 * @return The text shown, and whether an ellipsis follows it.
 */
export function barLine(word: string, room: number): { text: string; ellipsis: boolean } {
  const lines = wrapLines(word, LABEL_SIZE, room);
  const first = lines[0] || '';

  if (lines.length < 2) {
    return { text: first, ellipsis: false };
  }

  const spaced = word.charAt(first.length) === ' ';
  let text = first;

  if (textWidth(text, LABEL_SIZE) + (spaced ? textWidth(' ', LABEL_SIZE) : 0) + ELLIPSIS_W > room) {
    text = text.slice(0, -1);

    while (text.length > 0 && textWidth(text, LABEL_SIZE) + ELLIPSIS_W > room) {
      text = text.slice(0, -1);
    }
  }

  return { text, ellipsis: true };
}

/** The size a unit takes beside a value: Antonio 12 beside 20 or 16, else 10. */
function unitSize(size: number): number {
  return size === 20 || size === 16 ? 12 : 10;
}

/** A value laid out to fit its room. */
export interface FittedValue {
  value: string;
  /** The unit beside it, or empty when it had to go. */
  unit: string;
  size: number;
  unitSize: number;
  /** Where the value starts, from the room's left edge. */
  x: number;
  /** How wide the value and its unit draw together. */
  width: number;
  /** How wide the value alone draws. */
  valueWidth: number;
}

/**
 * A value and its unit, the biggest of the sizes that fits, laid out as put_value does. A value too long even at
 * the smallest drops its unit, then loses characters from its end.
 *
 * @param text The value.
 * @param unit Its unit, or empty for none.
 * @param sizes The sizes it steps through, biggest first.
 * @param room How wide its room is.
 * @param align Where it sits in its room.
 * @return The value as the watch draws it.
 */
export function fitValue(text: string, unit: string, sizes: number[], room: number, align: 'left' | 'centre' | 'right'): FittedValue {
  let value = text.slice(0, VALUE_MAX);
  let kept = unit;
  let size = sizes[sizes.length - 1];
  let width = 0;
  let fits = false;

  for (let index = 0; index < sizes.length && !fits; index++) {
    const unitWidth = kept ? UNIT_GAP + textWidth(kept, unitSize(sizes[index])) : 0;

    width = textWidth(value, sizes[index]) + unitWidth;
    fits = width <= room;
    size = sizes[index];
  }

  if (!fits) {
    kept = '';
    value = cutTo(value, size, room);
    width = textWidth(value, size);
  }

  const valueWidth = kept ? width - UNIT_GAP - textWidth(kept, unitSize(size)) : width;
  // the watch halves the room left in whole pixels, so a centred value sits a pixel left when the room is odd
  const x = align === 'centre' ? Math.trunc((room - width) / 2) : align === 'right' ? room - width : 0;

  return { value, unit: kept, size, unitSize: unitSize(size), x, width, valueWidth };
}

/**
 * A small line, Antonio 12 or 10 as it fits, cut short when it still runs long, as put_small does.
 *
 * @param text The line.
 * @param room How wide its room is.
 * @return The line and its size.
 */
export function fitSmall(text: string, room: number): { text: string; size: number } {
  const line = text.slice(0, LINE_MAX);
  const size = fitSize(line, room, SMALL_SIZES);

  return { text: cutTo(line, size, room), size };
}

/** A row laid out to fit its room. */
export interface FittedRow {
  value: FittedValue;
  /** The name at the row's left, cut to what the value leaves, or empty when it leaves nothing. */
  label: string;
  /** How much room the name had, which a bar after it shares. */
  labelRoom: number;
}

/**
 * One row of a Rows style panel or of a full panel's right hand column, as draw_row lays it out: the value at the
 * right in Antonio 12 or 10, and the name at the left in what is left. A value that takes the whole row leaves no
 * name, so the two never overlap.
 *
 * @param label The field's name.
 * @param value The value.
 * @param unit Its unit, or empty.
 * @param room How wide the row is.
 * @return The row.
 */
export function fitRow(label: string, value: string, unit: string, room: number): FittedRow {
  const fitted = fitValue(value, unit, SMALL_SIZES, room, 'right');
  const labelRoom = room - fitted.width - ROW_GAP;

  return { value: fitted, label: labelRoom > 0 ? cutTo(label.slice(0, LINE_MAX), LABEL_SIZE, labelRoom) : '', labelRoom };
}
