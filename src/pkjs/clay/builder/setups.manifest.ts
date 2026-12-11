/**
 * Build manifest for the setupLibrary component. The clay builder generator reads this to stitch the
 * pieces below into the self contained setup-component.g.js Clay ships into its config webview.
 *
 * The pieces under ts/setups are face-local, and they read the panel builder's own pieces under
 * ts/slots for the panel stores and the layouts. The font and the page's LCARS dressing come with the
 * panel builder, which is on the same page, so this only brings its own few rules.
 */

import type { Manifest } from '../../../../paf/tools/clay-components/generate-components.ts';

export default {
  name: 'setupLibrary',
  hookPrefix: '_su',
  template: 'html/setups.html',
  styles: ['css/setups.css'],
  pieces: [
    'ts/setups/codec',
    'ts/setups/library',
    'ts/setups/current',
    'ts/setups/init',
  ],
  output: 'src/pkjs/clay/setup-component.g.js',
  doc: [
    'Clay custom component for the saved setups.',
    '',
    'Five rows, each a whole look saved from the settings page: the layout and',
    'its mirror, the theme, Bar Labels, the gauges and core, and the panels. Save',
    'Current keeps the look in a row and Load puts it back. One row can be the',
    'Night setup and one the Quiet Time setup.',
    '',
    'The value it round trips is the library as JSON, this component\'s own',
    'message key. The watch never reads it. The Night and Quiet Time setups go',
    'to the watch on two hidden stores of their own.',
    '',
    'IMPORTANT: initialize and the manipulator run inside the Clay config webview,',
    'a separate JS context. They must be self contained, which is why the generator',
    'inlines every piece below into one initialize. The page itself reaches it',
    'through the _suPage hook, which the face\'s customClay calls once it is built.',
  ],
} satisfies Manifest;
