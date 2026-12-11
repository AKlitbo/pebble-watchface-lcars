/**
 * What the framework's palette and plugin warnings are told about this face's readouts: the size
 * tabs, the group tabs, and the name a warning calls a panel by.
 *
 * Which group a readout sits in and which plugin it reads ride on its row in module-meta, beside its
 * icon and tint, so each readout is described in one place.
 */

import { SHAPE_FULL, SHAPE_SINGLE, SHAPE_TALL, SHAPE_WIDE, spanOf } from './geometry';
import type { Shape } from './geometry';
import type { PaletteGroup } from '../../../../../../paf/ts/clay/builder/ts/shared/palette';

// the size tabs' order, smallest first, with the wide panel ahead of the tall block
const SIZE_ORDER: Shape[] = [SHAPE_SINGLE, SHAPE_WIDE, SHAPE_TALL, SHAPE_FULL];

/**
 * The palette's size tabs, in tab order, each named width by height, so a panel filling a row is 2x1
 * and the tall block filling two cells of a column is 1x2. A size two columns wide spans the grid, so
 * the palette gives its tiles twice the room.
 */
export const PALETTE_SIZES: Array<{ shape: Shape; key: string; wide: boolean }> = SIZE_ORDER.map(function (shape) {
  const span = spanOf(shape);

  return { shape: shape, key: span.cols + 'x' + span.rows, wide: span.cols === 2 };
});

/**
 * The palette's group tabs, in tab order. A readout's group is the name here that its module-meta row
 * carries, and one with a name not listed shows under the palette's own Other.
 *
 * Each tab draws its LCARS icon in the group's colour, with the emoji as the palette's fallback. The
 * Health pulse is cut out of the heart in the tab's own fill.
 */
export const PALETTE_GROUPS: PaletteGroup[] = [
  {
    name: 'Health',
    icon: '❤️',
    iconColor: '#ff7766',
    iconSvg: '<path fill="currentColor" d="M12 21.2s-7.6-4.7-9.7-9.5C.8 8.3 2.9 4.3 6.7 4.3c2.2 0 3.7 1.2 4.6 2.6.9-1.4 2.4-2.6 4.6-2.6 3.8 0 5.9 4 4.4 7.4-2.1 4.8-8.3 9.5-8.3 9.5z"/><path fill="none" stroke="var(--pf-icon-cut)" stroke-width="1.9" stroke-linecap="round" stroke-linejoin="round" d="M2.6 12.2h4.3l1.6-3.2 2.6 6.2 2-4.1h8.3"/>',
  },
  {
    name: 'Weather',
    icon: '🌤',
    iconColor: '#99ccff',
    iconSvg: '<circle fill="currentColor" cx="16.4" cy="7.4" r="3.6" opacity=".55"/><path fill="currentColor" d="M6.2 20.2a4.2 4.2 0 0 1-.6-8.4 5.6 5.6 0 0 1 10.6-1.6 4.9 4.9 0 0 1 2.2 9.9l-.4.1z"/>',
  },
  {
    name: 'Sky',
    icon: '🌗',
    iconColor: '#ffcc66',
    iconSvg: '<path fill="currentColor" d="M5 15.4a7 7 0 0 1 14 0z"/><rect fill="currentColor" x="2" y="17.2" width="20" height="3.2" rx="1.6"/><g stroke="currentColor" stroke-width="2.2" stroke-linecap="round"><path d="M12 3.2v3"/><path d="M5.2 6.2l2 2"/><path d="M18.8 6.2l-2 2"/><path d="M2.4 12.2h2.2"/><path d="M19.4 12.2h2.2"/></g>',
  },
  {
    name: 'Clock',
    icon: '⏰',
    iconColor: '#cc99cc',
    iconSvg: '<circle cx="12" cy="12" r="8.6" fill="none" stroke="currentColor" stroke-width="3"/><path d="M12 12V6.8M12 12l3.6 2.4" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round"/>',
  },
  {
    name: 'Date',
    icon: '📅',
    iconColor: '#ff9900',
    iconSvg: '<rect fill="currentColor" x="2" y="5" width="4" height="6" rx="2" ry="2"/><rect fill="currentColor" x="7.4" y="5" width="3.4" height="6" rx="1"/><rect fill="currentColor" x="12.2" y="5" width="3.4" height="6" rx="1"/><rect fill="currentColor" x="17" y="5" width="5" height="6" rx="1" opacity=".35"/><rect fill="currentColor" x="2" y="13" width="4" height="6" rx="2" ry="2"/><rect fill="currentColor" x="7.4" y="13" width="3.4" height="6" rx="1"/><rect fill="currentColor" x="12.2" y="13" width="3.4" height="6" rx="1" opacity=".35"/><rect fill="currentColor" x="17" y="13" width="5" height="6" rx="1" opacity=".35"/>',
  },
  {
    name: 'Calendar',
    icon: '🗓',
    iconColor: '#ffcc99',
    iconSvg: '<rect x="3" y="5.2" width="18" height="15.8" rx="3" fill="none" stroke="currentColor" stroke-width="2.2"/><path fill="currentColor" d="M3 8.2a3 3 0 0 1 3-3h12a3 3 0 0 1 3 3v2.2H3z"/><rect fill="currentColor" x="6.6" y="2.6" width="2.6" height="5" rx="1.3"/><rect fill="currentColor" x="14.8" y="2.6" width="2.6" height="5" rx="1.3"/><rect fill="currentColor" x="6.4" y="13" width="3.2" height="3" rx=".8" opacity=".45"/><rect fill="currentColor" x="10.4" y="13" width="3.2" height="3" rx=".8"/><rect fill="currentColor" x="14.4" y="13" width="3.2" height="3" rx=".8" opacity=".45"/>',
  },
  {
    name: 'Finance',
    icon: '📈',
    iconColor: '#99dd66',
    iconSvg: '<path fill="currentColor" d="M4.4 3.6 8.2 10H.6z"/><rect fill="currentColor" x="2.2" y="12.4" width="4.4" height="8.6" rx="1.4"/><rect fill="currentColor" x="9.8" y="8.6" width="4.4" height="12.4" rx="1.4"/><rect fill="currentColor" x="17.4" y="4.2" width="4.4" height="16.8" rx="1.4"/>',
  },
  {
    name: 'Music',
    icon: '🎵',
    iconColor: '#cc6699',
    iconSvg: '<rect fill="currentColor" x="7.8" y="5.6" width="2.4" height="11" rx="1.2"/><rect fill="currentColor" x="16.6" y="3.8" width="2.4" height="11" rx="1.2"/><path fill="currentColor" d="M7.8 5.6 19 3.8v3.4L7.8 9z"/><ellipse fill="currentColor" cx="6.4" cy="17" rx="3.4" ry="2.7"/><ellipse fill="currentColor" cx="15.2" cy="15.2" rx="3.4" ry="2.7"/>',
  },
  {
    name: 'Status',
    icon: '🔋',
    iconColor: '#66ccaa',
    iconSvg: '<rect x="2" y="7" width="17.4" height="10" rx="3" fill="none" stroke="currentColor" stroke-width="2.2"/><rect fill="currentColor" x="20.2" y="9.8" width="2.2" height="4.4" rx="1.1"/><rect fill="currentColor" x="4.6" y="9.6" width="3.2" height="4.8" rx="1"/><rect fill="currentColor" x="8.6" y="9.6" width="3.2" height="4.8" rx="1"/><rect fill="currentColor" x="12.6" y="9.6" width="3.2" height="4.8" rx="1" opacity=".35"/>',
  },
];

/**
 * The palette size key a shape is filed under.
 *
 * @param shape The shape.
 * @return Its key, such as "2x1" for a wide panel.
 */
export function sizeKeyOf(shape: Shape): string {
  for (let index = 0; index < PALETTE_SIZES.length; index++) {
    if (PALETTE_SIZES[index].shape === shape) {
      return PALETTE_SIZES[index].key;
    }
  }

  return PALETTE_SIZES[0].key;
}

/**
 * The name a plugin warning calls a readout by: its label without the LCARS word in brackets, so
 * the warning reads "Now Playing needs a music plugin" rather than naming the bar's label too.
 *
 * @param label The readout's label.
 * @return The label up to its bracketed word.
 */
export function warningName(label: string): string {
  return label.replace(/\s*\([^)]*\)\s*$/, '');
}
