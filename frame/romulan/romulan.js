/**
 * Draws a Romulan layout's frame, after the Nemesis Valdore panel and the warbird location console: a
 * thin border with stepped shoulders, a stepped crown holding five tabs, the clock in a doubled funnel
 * over a square grid with a few stars, and slanted tiles.
 *
 * Each frame/romulan/<layout>/<theme>~emery.html page loads this with the layout in data-layout, and
 * links the theme's stylesheet for the colours. A theme sheet sets them as --romulan-* custom
 * properties, from the Pebble's own colours, so a frame bakes in colours the watch can show. A theme
 * that sets none of them takes its Klingon colours instead, so every theme has a Romulan frame.
 *
 * The layouts are stardate, with the date over the clock and the panels in a lower console,
 * transporter, with the clock over six panels between two tile gauges, engineering, with a tall funnel
 * down the middle left, and stardate-mirrored and engineering-mirrored, each flipped across the face.
 * The watch draws the gauges, the battery tiles, the text, and the LINK and QUIET blocks over the frame.
 */
(function () {
  const layout = document.currentScript.dataset.layout;
  const css = getComputedStyle(document.documentElement);
  const read = (name) => css.getPropertyValue(name).trim();
  const colour = (name, klingon) => read('--romulan-' + name) || read('--klingon-' + klingon);

  const line = colour('line', 'hexagon');
  const bright = colour('bright', 'hexagon');
  const dim = colour('dim', 'mesh');
  const tab = colour('tab', 'triangle-2');
  const star = colour('star', 'triangle-1');
  const tiles = [1, 2, 3, 4].map((n) => colour('tile-' + n, 'triangle-' + n));
  const dark = colour('dark', 'border');

  /** A list of points as an SVG points attribute, to a tenth of a pixel. */
  function pts(points) {
    return points.map(([x, y]) => x.toFixed(1) + ',' + y.toFixed(1)).join(' ');
  }

  /** A polygon, filled or outlined. */
  function poly(points, fill, stroke, width) {
    const edge = stroke ? ` stroke="${stroke}" stroke-width="${width || 1}" stroke-linejoin="miter"` : '';

    return `<polygon points="${pts(points)}" fill="${fill || 'none'}"${edge}/>`;
  }

  /** An open run of lines. */
  function run(points, stroke) {
    return `<polyline points="${pts(points)}" fill="none" stroke="${stroke}" stroke-width="1"/>`;
  }

  /** A box, filled or outlined. */
  function box(x, y, w, h, fill, stroke) {
    return poly([[x, y], [x + w, y], [x + w, y + h], [x, y + h]], fill, stroke);
  }

  /** Points flipped across the face. */
  function mirror(points) {
    return points.map(([x, y]) => [200 - x, y]);
  }

  /** A slanted tile, its top lean pixels right of its bottom. */
  function tile(x, y, w, h, lean) {
    return [[x + lean, y], [x + w + lean, y], [x + w, y + h], [x, y + h]];
  }

  // the border, one row in from each edge, steps in twice at each corner like the warbird's shoulders.
  // the first step sits at x=12 and x=187, so the coordinates keep the top row beside the crown. every
  // 1 pixel line here sits on half pixels, so it bakes as one whole pixel rather than two dim ones
  const border = poly([[12.5, 1.5], [187.5, 1.5], [187.5, 6.5], [193.5, 6.5], [193.5, 13.5], [198.5, 13.5],
    [198.5, 214.5], [193.5, 214.5], [193.5, 221.5], [187.5, 221.5], [187.5, 226.5], [12.5, 226.5], [12.5, 221.5],
    [6.5, 221.5], [6.5, 214.5], [1.5, 214.5], [1.5, 13.5], [6.5, 13.5], [6.5, 6.5], [12.5, 6.5]], null, line);

  // the crown, a stepped tower from x=100 to x=159 holding the Valdore's five tabs
  const crown = [[100.5, 16.5], [100.5, 10.5], [104.5, 10.5], [104.5, 0.5], [155.5, 0.5], [155.5, 10.5], [159.5, 10.5],
    [159.5, 16.5]];

  /** The border and the crown with its tabs. A mirrored frame has its crown flipped across the face. */
  function top(at) {
    const out = [border, poly(at(crown), '#000', bright)];

    for (let n = 0; n < 5; n++) {
      out.push(box(at([[111 + n * 8, 3]])[0][0] - (at === mirror ? 5 : 0), 3, 5, 10, tab));
    }

    return out;
  }

  /**
   * A clock shape: the grid inside its inner line, a few stars, its thick outer line, and its thin
   * inner one, which doubles it the way the Romulan screens double their frames.
   */
  function funnel(outer, inner, stars) {
    const xs = outer.map(([x]) => x);
    const ys = outer.map(([, y]) => y);
    const x = Math.min(...xs);
    const y = Math.min(...ys);

    return [
      `<defs><clipPath id="screen"><polygon points="${pts(inner)}"/></clipPath>` +
        '<pattern id="grid" width="8" height="8" patternUnits="userSpaceOnUse">' +
        `<path d="M0 .5H8M.5 0V8" stroke="${dim}" stroke-width="1" fill="none"/></pattern></defs>`,
      `<rect x="${x}" y="${y}" width="${Math.max(...xs) - x}" height="${Math.max(...ys) - y}" fill="url(#grid)" ` +
        'clip-path="url(#screen)"/>',
      ...stars.map(([sx, sy]) => box(sx, sy, 1, 1, star)),
      poly(outer, null, line, 2),
      poly(inner, null, bright, 1),
    ];
  }

  /** The strip of slanted tiles along the foot, from row y, between the LINK and QUIET blocks. */
  function foot(y) {
    const colours = [line, tiles[1], tiles[2], dark, tiles[3], line, tiles[1]];

    return colours.map((c, n) => poly(tile(54 + n * 13, y, 10, 10, 3), c));
  }

  /** Stacked wing bars off a slant, out to edge, three rows apart. */
  function wings(rows, slant, edge, colours, at) {
    return rows.map((y, n) => poly(at([[edge, y], [slant(y), y], [slant(y + 3), y + 3], [edge, y + 3]]), colours[n]));
  }

  /** The date's slanted teal tile left of the crown, which the watch prints the date on in black. */
  function dateTile(at) {
    return poly(at([[20, 3], [98, 3], [95, 15], [17, 15]]), line);
  }

  /**
   * Romulan Stardate. The date sits under the crown between two slanted tiles leaning toward it. The
   * funnel's top line runs out to the edges and drops down the sides as brackets, rising into a stepped
   * tower at its centre where the AM/PM sits. The watch draws the battery as slanted tiles against the
   * funnel's lower-left slant, and a stack of wing bars balances them off the lower-right slant. Status
   * chips fill the corner by the crown, and the panels sit in the warbird's lower console, a double
   * outline wider at the top with a notch at its foot.
   */
  function stardate(at) {
    const inner = [[18.5, 55.5], [181.5, 55.5], [181.5, 74], [159.6, 118.5], [40.4, 118.5], [18.5, 74]];
    const outer = [[4, 61], [4, 47.5], [88, 47.5], [88, 43.5], [112, 43.5], [112, 47.5], [196, 47.5], [196, 61],
      [192, 61], [192, 51], [186, 51], [186, 75], [162, 123], [38, 123], [14, 75], [14, 51], [8, 51], [8, 61]];
    const chips = [[0, 0, 9, false], [11, 0, 6, true], [19, 0, 9, false], [4, 6, 9, true], [15, 6, 9, false]];
    const slant = (y) => 186 - (y - 75) / 2 + 3;

    return [
      ...top(at),
      ...funnel(outer, inner, [[30, 62], [171, 66], [52, 108], [148, 104], [24, 70]]),
      poly(tile(36, 22, 10, 10, 4), tiles[0]),
      poly(mirror(tile(36, 22, 10, 10, 4)), tiles[0]),
      ...chips.map(([dx, dy, w, filled]) => poly(at([[12.5 + dx, 9.5 + dy], [12.5 + dx + w, 9.5 + dy],
        [12.5 + dx + w, 13.5 + dy], [12.5 + dx, 13.5 + dy]]), filled ? tiles[0] : null, filled ? null : line)),
      ...[84, 89, 94].map((y, n) => poly(at([[slant(y), y], [196, y], [196, y + 3], [slant(y) + 1.5, y + 3]]),
        [tiles[1], line, dark][n])),
      poly([[4.5, 131.5], [195.5, 131.5], [189.5, 202.5], [105.5, 202.5], [102.5, 205.5], [97.5, 205.5], [94.5, 202.5],
        [10.5, 202.5]], null, line),
      poly([[8.5, 135.5], [191.5, 135.5], [186.5, 199.5], [13.5, 199.5]], null, dim),
      ...foot(208),
    ];
  }

  /**
   * Romulan Transporter. The date sits on its tile left of the crown, and the clock in a wide doubled
   * funnel. Its top line runs out over each gauge and drops down the gauge's inner side as a doubled
   * bracket, the line the watch's gauge tiles rest against. Wing bars come off both lower slants out to
   * the brackets, and the six panels sit in the warbird's lower console, with straight sides.
   */
  function transporter() {
    const at = (p) => p;
    const slant = (y) => 26 + (20 * (y - 50)) / 46 - 2;
    const out = [
      ...top(at),
      dateTile(at),
      ...funnel([[26, 20], [174, 20], [174, 50], [154, 96], [46, 96], [26, 50]],
        [[30.5, 24.5], [169.5, 24.5], [169.5, 49], [151.6, 91.5], [48.4, 91.5], [30.5, 49]],
        [[38, 30], [160, 34], [60, 86], [140, 84]]),
    ];

    for (const side of [at, mirror]) {
      out.push(run(side([[26, 20], [20.5, 20], [20.5, 186]]), line), run(side([[23.5, 52], [23.5, 186]]), dim));
    }

    out.push(...wings([62, 67, 72], slant, 24.5, [tiles[0], line, dark], at));
    out.push(...wings([62, 67, 72], slant, 24.5, [tiles[1], line, dark], mirror));
    // the console's sides are straight, so the panels' columns from x=28 to x=171 fit inside it with 2
    // clear pixels a side. its inner line runs along the top and the bottom only, clear of the panels
    out.push(poly([[25.5, 99.5], [174.5, 99.5], [174.5, 201.5], [25.5, 201.5]], null, line));
    out.push(run([[28.5, 102.5], [171.5, 102.5]], dim), run([[28.5, 198.5], [171.5, 198.5]], dim));

    return [...out, ...foot(206)];
  }

  /**
   * Romulan Engineering. The date sits on its tile left of the crown, and the stacked clock in a tall
   * doubled funnel. A bracket drops from under the power core's word down its inner side, with a wing off
   * the funnel's lower-left slant out to it, and a bracket runs down the left of the panel column, stepping
   * out along the top and bottom. It is a single line, so the column from x=128 has 2 clear pixels beside it.
   */
  function engineering(at) {
    const slant = (y) => 28 + (16 * (y - 160)) / 40 - 2;

    return [
      ...top(at),
      dateTile(at),
      ...funnel(at([[28, 20], [122, 20], [122, 160], [106, 200], [44, 200], [28, 160]]),
        at([[32.5, 24.5], [117.5, 24.5], [117.5, 159], [103.4, 195.5], [46.6, 195.5], [32.5, 159]]),
        at([[40, 40], [108, 60], [50, 150], [98, 180]])),
      run(at([[28, 33.5], [20.5, 33.5], [20.5, 188]]), line),
      run(at([[23.5, 37], [23.5, 188]]), dim),
      ...wings([166, 171, 176], slant, 24.5, [tiles[0], line, dark], at),
      run(at([[196, 18.5], [125.5, 18.5], [125.5, 201.5], [196, 201.5]]), line),
      ...foot(208),
    ];
  }

  const plain = (points) => points;
  const shapes = {
    stardate: () => stardate(plain),
    'stardate-mirrored': () => stardate(mirror),
    transporter: () => transporter(),
    engineering: () => engineering(plain),
    'engineering-mirrored': () => engineering(mirror),
  };

  // the edges stay crisp, since the bake keeps a pixel's colour whole rather than blending it with black
  document.querySelector('.viewport').innerHTML =
    '<svg width="200" height="228" viewBox="0 0 200 228" xmlns="http://www.w3.org/2000/svg" ' +
    'style="display: block" shape-rendering="crispEdges">' +
    shapes[layout]().join('') + '</svg>';
})();
