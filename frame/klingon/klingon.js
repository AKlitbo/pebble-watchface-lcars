/**
 * Draws a Klingon layout's frame: the chamfered border, the crown at the top, the hexagon over its
 * mesh, the notched triangles, and the strip along the foot.
 *
 * Each frame/klingon/<layout>/<theme>~emery.html page loads this with the layout in data-layout, and
 * links the theme's stylesheet for the colours. A theme sheet sets them as --klingon-* custom
 * properties, from the Pebble's own colours, so a frame bakes in colours the watch can show. The
 * shapes live here once rather than in every page.
 *
 * The layouts are transporter, with the clock in a wide hexagon, engineering, with a tall hexagon down
 * the middle left, stardate, with the date over the clock in a wider hexagon and edges after Chang's
 * targeting display, and engineering-mirrored and stardate-mirrored, each flipped across the face. Every place
 * here matches the KLINGON_ and CULTURE_ defines in src/c/layout_klingon.h and src/c/layout_culture.h,
 * where the watch draws over the frame.
 */
(function () {
  const layout = document.currentScript.dataset.layout;
  const css = getComputedStyle(document.documentElement);
  const colour = (name) => css.getPropertyValue('--klingon-' + name).trim();

  const border = colour('border');
  const hexagon = colour('hexagon');
  const mesh = colour('mesh');
  const triangles = [1, 2, 3, 4].map((n) => colour('triangle-' + n));

  /** A list of points as an SVG points attribute, to a tenth of a pixel. */
  function pts(points) {
    return points.map(([x, y]) => x.toFixed(1) + ',' + y.toFixed(1)).join(' ');
  }

  /** A box with its four corners cut off c deep. */
  function chamfer(x, y, w, h, c) {
    return [[x + c, y], [x + w - c, y], [x + w, y + c], [x + w, y + h - c], [x + w - c, y + h], [x + c, y + h],
      [x, y + h - c], [x, y + c]];
  }

  /** A polygon, filled or outlined. */
  function poly(points, fill, stroke, width) {
    const line = stroke ? ` stroke="${stroke}" stroke-width="${width}" stroke-linejoin="miter"` : '';

    return `<polygon points="${pts(points)}" fill="${fill || 'none'}"${line}/>`;
  }

  /** An open run of lines, one pixel wide. */
  function line(points, stroke) {
    return `<polyline points="${pts(points)}" fill="none" stroke="${stroke}" stroke-width="1"/>`;
  }

  /**
   * A triangle with a notch cut into the middle of each side, the Klingon mark. Each side's middle is
   * pulled a quarter of the way in toward the centre, between two points a little either side of it.
   */
  function notched(corners, fill) {
    const cx = (corners[0][0] + corners[1][0] + corners[2][0]) / 3;
    const cy = (corners[0][1] + corners[1][1] + corners[2][1]) / 3;
    const out = [];

    for (let n = 0; n < 3; n++) {
      const [px, py] = corners[n];
      const [qx, qy] = corners[(n + 1) % 3];
      const mx = (px + qx) / 2;
      const my = (py + qy) / 2;
      const ex = qx - px;
      const ey = qy - py;

      out.push([px, py], [mx - ex * 0.09, my - ey * 0.09], [mx + (cx - mx) * 0.24, my + (cy - my) * 0.24],
        [mx + ex * 0.09, my + ey * 0.09]);
    }

    return `<polygon points="${pts(out)}" fill="${fill}"/>`;
  }

  /** A notched triangle s across, pointing up or down, from its box's top left. */
  function tri(x, y, s, up, fill) {
    const h = s * 0.87;
    const corners = up ? [[x, y + h], [x + s / 2, y], [x + s, y + h]] : [[x, y], [x + s, y], [x + s / 2, y + h]];

    return notched(corners, fill);
  }

  /** A row of n triangles pointing up and down in turn, each a little over half a triangle along. */
  function strip(x, y, s, n, colours) {
    let out = '';

    for (let i = 0; i < n; i++) {
      out += tri(x + i * (s / 2 + 0.8), y, s, i % 2 === 0, colours[i % colours.length]);
    }

    return out;
  }

  /** Moves every edge of a convex polygon d inward and joins them back up. */
  function inset(points, d) {
    const n = points.length;
    const cx = points.reduce((sum, p) => sum + p[0], 0) / n;
    const cy = points.reduce((sum, p) => sum + p[1], 0) / n;
    const lines = points.map(([ax, ay], i) => {
      const [bx, by] = points[(i + 1) % n];
      const ex = bx - ax;
      const ey = by - ay;
      const length = Math.sqrt(ex * ex + ey * ey);
      let nx = -ey / length;
      let ny = ex / length;

      if ((cx - ax) * nx + (cy - ay) * ny < 0) {
        nx = -nx;
        ny = -ny;
      }

      return [[ax + nx * d, ay + ny * d], [ex, ey]];
    });

    return lines.map((line, i) => {
      const [p1, d1] = lines[(i + n - 1) % n];
      const [p2, d2] = line;
      const den = d1[0] * d2[1] - d1[1] * d2[0];
      const t = ((p2[0] - p1[0]) * d2[1] - (p2[1] - p1[1]) * d2[0]) / den;

      return [p1[0] + d1[0] * t, p1[1] + d1[1] * t];
    });
  }

  /** Points flipped across the face. */
  function mirror(points) {
    return points.map(([x, y]) => [200 - x, y]);
  }

  /** The hexagon's mesh, a grid of triangles clipped to the inside of its inner line. */
  function meshIn(inner, x, y, w, h) {
    return `<defs><clipPath id="scr"><polygon points="${pts(inner)}"/></clipPath>` +
      '<pattern id="mesh" width="10" height="17.32" patternUnits="userSpaceOnUse">' +
      `<path d="M0 0L10 0M0 8.66L10 8.66M0 0L10 17.32M10 0L0 17.32" stroke="${mesh}" stroke-width="1" fill="none"/>` +
      `</pattern></defs><rect x="${x}" y="${y}" width="${w}" height="${h}" fill="url(#mesh)" clip-path="url(#scr)"/>`;
  }

  // the border and its cut corners, and the crown, which runs rows 0 to 16 with its triangles on rows 3
  // to 13, so two clear rows sit inside each edge. the border's line sits on half pixels, so it bakes as
  // one whole pixel at row and column 1 rather than two dim ones
  const frame = poly(chamfer(1.5, 1.5, 197, 225, 12), null, border, 1);
  const crown = [[100, 0], [160, 0], [154, 16], [106, 16]];
  const crownColours = [triangles[0], triangles[1], triangles[2], triangles[1], triangles[0]];
  const footColours = [triangles[2], triangles[1], triangles[0], triangles[2], triangles[3], triangles[1], triangles[0]];

  /**
   * The border and the crown with its triangles. A mirrored frame has its crown flipped across the face,
   * and its five triangles, which run 110 to 149.2, start at 50.8.
   */
  function top(mirrored) {
    return [
      frame,
      poly(mirrored ? mirror(crown) : crown, '#000', border, 1),
      strip(mirrored ? 50.8 : 110, 3, 12, 5, crownColours),
    ];
  }

  /** A hexagon over its mesh: the mesh inside its inner line, then its thick outer line and its thin inner one. */
  function meshed(outer, inner, x, y, w, h) {
    return [meshIn(inner, x, y, w, h), poly(outer, null, hexagon, 3), poly(inner, null, border, 1)];
  }

  /** The strip of triangles along the foot, from row y. */
  function foot(y) {
    return strip(50, y, 14, 12, footColours);
  }

  // Klingon Transporter's wide hexagon, with the clock across it
  const wide = [[42, 20], [158, 20], [174, 58], [158, 96], [42, 96], [26, 58]];
  const wideIn = [[45, 24], [155, 24], [169, 58], [155, 92], [45, 92], [31, 58]];

  // Klingon Engineering's tall hexagon, with its points shallow so the stacked digits keep most of the width
  const tall = [[41, 20], [109, 20], [122, 110], [109, 200], [41, 200], [28, 110]];
  const tallIn = inset(tall, 4);

  // Klingon Stardate's hexagon, wider and a little shorter than Klingon Transporter's, with its points
  // at x=14 and x=186. it sits under the date, 2 clear rows below the arm under it so the AM/PM's tab fits
  const broad = [[30, 51], [170, 51], [186, 87], [170, 123], [30, 123], [14, 87]];
  const broadIn = [[33, 55], [167, 55], [183, 87], [167, 119], [33, 119], [17, 87]];

  // the hexagon's slant, 16 pixels across for every 36 down, which the strut and the bands beside the
  // hexagon follow so the face reads as one frame
  const slant = 16 / 36;

  /**
   * Klingon Stardate's frame pieces above the panels, drawn after the left edge of Chang's targeting
   * display in Star Trek VI, solid in the hexagon's colour.
   *
   * The upper elbow sits 2 pixels inside the border so the border's thin line shows around it. Its top
   * arm deepens on a slant toward the crown, with sawtooth notches cut into the deep part, and ends on
   * the crown's slant. A steep cut takes it down the rail, and it turns along under the date to a spike
   * on the right. A strut rises on the hexagon's slant from that arm to the top arm, so the corner by
   * the date is a loop of the frame, with a few blips in it. The watch draws the battery ladder against
   * the strut's far side.
   *
   * Two bands follow the hexagon's lower left and upper right slants outside it. The first has a flag at
   * its top and a step partway down, and turns left into a bar at its foot. The second turns right into
   * a foot that ends in a triangle.
   */
  function stardateTop(at) {
    const strutTop = 16 + slant * (41.5 - 8.5);
    const lowerOut = (y) => 10.3 + slant * (y - 92.2);
    const upperOut = (y) => 175.9 + slant * (y - 50.8);
    const out = [
      poly(at([[100.5, 4.5], [24, 4.5], [4.5, 22], [4.5, 39], [11, 45.5], [186, 45.5], [192, 43.5], [186, 41.5],
        [12, 41.5], [8.5, 38], [8.5, 23.5], [25.5, 8.5], [56, 8.5], [60, 10.5], [102.2, 10.5]]), hexagon, hexagon, 1),
      poly(at([[strutTop, 8.5], [strutTop + 4.5, 8.5], [20.5, 41.5], [16, 41.5]]), hexagon, hexagon, 1),
      poly(at([[12.1, 91.4], [27.7, 126.4], [9, 126.4], [9, 124.4], [lowerOut(124.4), 124.4], [10.3, 92.2]]), hexagon),
      poly(at([[10.3, 92.2], [lowerOut(98), 98], [8, 98]]), hexagon),
      poly(at([[lowerOut(108), 108], [14, 108], [14, 110], [lowerOut(110), 110]]), hexagon),
      poly(at([[174.1, 51.6], [174.1 + slant * 33, 84.6], [193, 84.6], [193, 82.6], [upperOut(82.6), 82.6],
        [175.9, 50.8]]), hexagon),
      poly(at([[193, 84.6], [197, 84.6], [193, 80.6]]), hexagon),
    ];

    for (let n = 0; n < 6; n++) {
      out.push(poly(at([[64 + n * 6, 10.6], [68 + n * 6, 10.6], [68 + n * 6, 7]]), '#000'));
    }

    for (const [x, y, w, h] of [[21, 15, 2, 2], [14, 24, 2, 2], [12, 35, 1, 1]]) {
      out.push(poly(at([[x, y], [x + w, y], [x + w, y + h], [x, y + h]]), triangles[1]));
    }

    return out;
  }

  /**
   * Klingon Stardate's ops elbow, over the top of the panels and down both sides, open at the bottom
   * with its rail ends cut to points. Its arm bends down into a V between the panel columns, after the
   * bar along the foot of Chang's display, and slits cut it into short segments toward each end. A thin
   * line runs inside the rail on the elbow side.
   */
  function stardateOps(at) {
    const out = [
      poly([[4.5, 203], [4.5, 138], [13, 129.5], [93.5, 129.5], [99.5, 135], [105.5, 129.5], [184, 129.5],
        [195.5, 138], [195.5, 203], [191.5, 197], [191.5, 140], [182, 133.5], [105.5, 133.5], [99.5, 139],
        [93.5, 133.5], [15, 133.5], [8.5, 140], [8.5, 197]], hexagon, hexagon, 1),
      line(at([[11.5, 142], [11.5, 195]]), border),
    ];

    for (const [x, w] of [[22, 1], [26, 1], [30, 1], [34, 1], [38, 3], [165, 1], [169, 1], [173, 1], [177, 1], [159, 3]]) {
      out.push(poly([[x, 129], [x + w, 129], [x + w, 134], [x, 134]], '#000'));
    }

    return out;
  }

  /**
   * Klingon Stardate's frame. Mirrored, the crown, the upper elbow, the strut, and the bands beside the
   * hexagon flip across the face. The hexagon, the date's triangles, and the ops elbow are the same both
   * ways round, and the foot stays put as on Klingon Engineering.
   */
  function stardate(mirrored) {
    const at = mirrored ? mirror : (points) => points;

    return [
      ...top(mirrored),
      ...meshed(broad, broadIn, 14, 51, 172, 72),
      tri(42, 21, 14, false, triangles[0]),
      tri(144, 21, 14, false, triangles[0]),
      ...stardateTop(at),
      ...stardateOps(at),
      foot(206),
    ];
  }

  const shapes = {
    transporter: [
      ...top(false),
      ...meshed(wide, wideIn, 26, 20, 148, 76),
      tri(17, 17, 14, false, triangles[0]),
      tri(169, 17, 14, false, triangles[0]),
      foot(205),
    ],
    // the hexagon reaches row 201, so the foot sits 2 rows lower than Klingon Transporter's, evenly
    // between it and the border
    engineering: [
      ...top(false),
      ...meshed(tall, tallIn, 28, 20, 94, 180),
      tri(25, 20, 12, false, triangles[0]),
      tri(113, 20, 12, false, triangles[0]),
      foot(207),
    ],
    // everything above the foot flips across the face, so the panels run down the left. the foot is
    // the same both ways round, and stays put so the LINK and QUIET slants still match the triangles
    // beside them
    'engineering-mirrored': [
      ...top(true),
      ...meshed(mirror(tall), mirror(tallIn), 78, 20, 94, 180),
      tri(163, 20, 12, false, triangles[0]),
      tri(75, 20, 12, false, triangles[0]),
      foot(207),
    ],
    stardate: stardate(false),
    'stardate-mirrored': stardate(true),
  };

  // the edges stay crisp, since the bake keeps a pixel's colour whole rather than blending it with black
  document.querySelector('.viewport').innerHTML =
    '<svg width="200" height="228" viewBox="0 0 200 228" xmlns="http://www.w3.org/2000/svg" ' +
    'style="display: block" shape-rendering="crispEdges">' +
    shapes[layout].join('') + '</svg>';
})();
