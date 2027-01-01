/**
 * Every layout's name as the frame layers and the watch masks name it. The mask shoot names its pictures from
 * this, and the settings page finds a look's frame layer and watch mask by it. Nothing here touches node, so
 * a settings page can use it.
 */

/**
 * What a picture's name ends in when it is shot with Bar Labels set to Right, such as
 * `starfleet-stardate-labels-right`. Only Starfleet moves its bar words, so only Starfleet pictures have one.
 */
export const LABELS_RIGHT = '-labels-right';

/** A frame style, the culture a layout is drawn in. */
export type Style = 'starfleet' | 'klingon' | 'romulan';

/** One layout's frame style, its name, whether it has a mirrored frame, and whether only the round watch shows it. */
export type MaskLayout = { style: Style; name: string; mirrors: boolean; round: boolean };

/** Every layout, in the order of LcarsLayout. */
export const MASK_LAYOUTS: MaskLayout[] = [
  { style: 'starfleet', name: 'stardate', mirrors: true, round: false },
  { style: 'starfleet', name: 'tactical', mirrors: true, round: false },
  { style: 'starfleet', name: 'engineering', mirrors: true, round: false },
  { style: 'starfleet', name: 'transporter', mirrors: false, round: false },
  { style: 'klingon', name: 'transporter', mirrors: false, round: false },
  { style: 'klingon', name: 'engineering', mirrors: true, round: false },
  { style: 'klingon', name: 'stardate', mirrors: true, round: false },
  { style: 'romulan', name: 'transporter', mirrors: false, round: false },
  { style: 'romulan', name: 'engineering', mirrors: true, round: false },
  { style: 'romulan', name: 'stardate', mirrors: true, round: false },
  { style: 'klingon', name: 'tactical', mirrors: true, round: false },
  { style: 'romulan', name: 'tactical', mirrors: true, round: false },
  { style: 'starfleet', name: 'orbit', mirrors: false, round: true },
  { style: 'klingon', name: 'orbit', mirrors: false, round: true },
  { style: 'romulan', name: 'orbit', mirrors: false, round: true },
];

/**
 * A layout's frame and watch picture name.
 *
 * @param layout The layout, 0 to 14, without its mirror.
 * @param mirrored Whether its frame is the mirrored one.
 * @return The name, such as `klingon-stardate-mirrored`.
 */
export function layoutName(layout: number, mirrored: boolean): string {
  const { style, name } = MASK_LAYOUTS[layout];

  return `${style}-${name}${mirrored ? '-mirrored' : ''}`;
}
