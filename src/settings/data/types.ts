/**
 * The shape of the settings data tools/settings-data writes into settings-data.g.ts beside this file: where
 * the page finds the theme previews and the card pictures on each watch, and the folders the phone serves
 * them from.
 */

/** A watch the face is built for. */
export type Watch = 'emery' | 'gabbro';

/** Where one layout's pictures are on one watch. */
export interface LayoutPictures {
  /** The asset its theme previews are served under, one picture for each theme, such as `previews-emery-stardate`. */
  previews: string;
  /** Its card picture, such as `cards-emery/stardate.png`. */
  card: string;
}

/** Everything the generator writes. */
export interface SettingsData {
  /** Each theme's preview file, by theme number, such as `classic.png`. Every layout's folder holds one of each. */
  themeFiles: string[];
  /** Each watch's pictures, by layout number, or null for a layout the watch never shows, such as Orbit on emery. */
  watches: Record<Watch, (LayoutPictures | null)[]>;
  /**
   * Every folder the page asks for pictures from, by the asset name it is served under, with its path from the
   * face's root. settingsPage.assets in the appinfo serves each of these.
   */
  assets: Record<string, string>;
}
