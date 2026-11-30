/**
 * Draws a Klingon layout's frame: the chamfered border, the crown at the top, the hexagon over its
 * mesh, the notched triangles, and the strip along the foot.
 *
 * Each frame/klingon-<layout>[-<theme>]~emery.html page loads this with the layout in data-layout, and
 * links the theme's stylesheet for the colours. A theme sheet sets them as --klingon-* custom
 * properties, from the Pebble's own colours, so a frame bakes in colours the watch can show. The
 * shapes live here once rather than in every page.
 *
 * The layouts are transporter, with the clock in a wide hexagon, engineering, with a tall hexagon down
 * the middle left, and engineering-mirrored, the same flipped across the face. Every place here matches
 * the KLINGON_ defines in src/c/layout.h, where the watch draws over the frame.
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
  // to 13, so two clear rows sit inside each edge
  const frame = poly(chamfer(1, 1, 198, 226, 12), null, border, 1);
  const crown = [[100, 0], [160, 0], [154, 16], [106, 16]];
  const crownColours = [triangles[0], triangles[1], triangles[2], triangles[1], triangles[0]];
  const footColours = [triangles[2], triangles[1], triangles[0], triangles[2], triangles[3], triangles[1], triangles[0]];

  // Klingon Transporter's wide hexagon, with the clock across it
  const wide = [[42, 20], [158, 20], [174, 58], [158, 96], [42, 96], [26, 58]];
  const wideIn = [[45, 24], [155, 24], [169, 58], [155, 92], [45, 92], [31, 58]];

  // Klingon Engineering's tall hexagon, with its points shallow so the stacked digits keep most of the width
  const tall = [[41, 20], [109, 20], [122, 110], [109, 200], [41, 200], [28, 110]];
  const tallIn = inset(tall, 4);

  const shapes = {
    transporter: [
      frame,
      poly(crown, '#000', border, 1),
      meshIn(wideIn, 26, 20, 148, 76),
      poly(wide, null, hexagon, 3),
      poly(wideIn, null, border, 1),
      strip(110, 3, 12, 5, crownColours),
      tri(17, 17, 14, false, triangles[0]),
      tri(169, 17, 14, false, triangles[0]),
      strip(50, 205, 14, 12, footColours),
    ],
    // the hexagon reaches row 201, so the foot sits 2 rows lower than Klingon Transporter's, evenly
    // between it and the border
    engineering: [
      frame,
      poly(crown, '#000', border, 1),
      meshIn(tallIn, 28, 20, 94, 180),
      poly(tall, null, hexagon, 3),
      poly(tallIn, null, border, 1),
      strip(110, 3, 12, 5, crownColours),
      tri(25, 20, 12, false, triangles[0]),
      tri(113, 20, 12, false, triangles[0]),
      strip(50, 207, 14, 12, footColours),
    ],
    // everything above the foot flips across the face, so the panels run down the left. the foot is
    // the same both ways round, and stays put so the LINK and QUIET slants still match the triangles
    // beside them. the crown's five triangles run 110 to 149.2, so flipped they start at 50.8
    'engineering-mirrored': [
      frame,
      poly(mirror(crown), '#000', border, 1),
      meshIn(mirror(tallIn), 78, 20, 94, 180),
      poly(mirror(tall), null, hexagon, 3),
      poly(mirror(tallIn), null, border, 1),
      strip(50.8, 3, 12, 5, crownColours),
      tri(163, 20, 12, false, triangles[0]),
      tri(75, 20, 12, false, triangles[0]),
      strip(50, 207, 14, 12, footColours),
    ],
  };

  // the edges stay crisp, since the bake keeps a pixel's colour whole rather than blending it with black
  document.querySelector('.viewport').innerHTML =
    '<svg width="200" height="228" viewBox="0 0 200 228" xmlns="http://www.w3.org/2000/svg" ' +
    'style="display: block" shape-rendering="crispEdges">' +
    shapes[layout].join('') + '</svg>';
})();
