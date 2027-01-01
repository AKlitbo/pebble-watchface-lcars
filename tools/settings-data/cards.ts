/**
 * Cuts the Layout and Frame Style card pictures from the theme previews, each at the preview's full size.
 *
 * A card shows smaller than its picture on every width, four across on a phone and about 160 pixels wide on
 * a wide screen, so the browser shrinks it from the full picture and every line of the frame keeps its
 * edge. A card cut any smaller has to grow back on a wide screen, which smears its pixels into a blur.
 */
import sharp from 'sharp';
import { packPng } from '../../paf/plugins/thumbnails/pack-thumbnails.ts';

/** RGBA pixels, four bytes each, row by row. */
export interface Pixels {
  data: Buffer;
  width: number;
  height: number;
}

/**
 * Reads a PNG's pixels as RGBA, every see-through pixel read as see-through black, so two encodings of the
 * same picture compare equal.
 *
 * @param bytes The PNG.
 * @return Its pixels.
 */
export async function pixelsOf(bytes: Buffer): Promise<Pixels> {
  const { data, info } = await sharp(bytes).ensureAlpha().raw().toBuffer({ resolveWithObject: true });

  for (let offset = 0; offset < data.length; offset += 4) {
    if (data[offset + 3] === 0) {
      data.fill(0, offset, offset + 3);
    }
  }

  return { data, width: info.width, height: info.height };
}

/**
 * A card picture cut from a theme preview, as a PNG.
 *
 * It is packed as a palette PNG when that keeps every pixel, and kept in full colour when it does not, so
 * the card always holds exactly the preview's pixels.
 *
 * @param preview The theme preview's PNG.
 * @return The card's PNG.
 */
export async function cutCard(preview: Buffer): Promise<Buffer> {
  const card = await pixelsOf(preview);
  const png = await sharp(card.data, { raw: { width: card.width, height: card.height, channels: 4 } })
    .png({ compressionLevel: 9 })
    .toBuffer();

  return packPng(png);
}
