/**
 * @file transporter.c
 * @brief The round Klingon Transporter frame as shapes.
 *
 * The clock in a wide hexagon whose top bar holds the coordinates, between two gauges with a block at each end of each.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames-round.g.bin,
 * and a round watch reads one look at a time from there.
 */
#include "round_klingon.h"

// every polygon's points, in the order the shapes below use them
static const FramePoint s_transporter_points[] = {
    PT(255.16, 154.899), PT(236.109, 200.9), PT(200.9, 236.109), PT(154.899, 255.16), PT(105.101, 255.16), PT(59.1, 236.109),
    PT(23.891, 200.9), PT(4.84, 154.899), PT(4.84, 105.101), PT(23.891, 59.1), PT(59.1, 23.891), PT(105.101, 4.84),
    PT(154.899, 4.84), PT(200.9, 23.891), PT(236.109, 59.1), PT(255.16, 105.101), PT(255.16, 154.899), PT(253.96, 154.661),
    PT(235.091, 200.22), PT(200.22, 235.091), PT(154.661, 253.96), PT(105.339, 253.96), PT(59.78, 235.091), PT(24.909, 200.22),
    PT(6.04, 154.661), PT(6.04, 105.339), PT(24.909, 59.78), PT(59.78, 24.909), PT(105.339, 6.04), PT(154.661, 6.04),
    PT(200.22, 24.909), PT(235.091, 59.78), PT(253.96, 105.339), PT(253.96, 154.661), PT(104, 6), PT(156, 6),
    PT(182, 24), PT(78, 24), PT(104.08, 6.315), PT(80.63, 23), PT(179.37, 23), PT(155.92, 6.315),
    PT(157.08, 4.685), PT(185.63, 25), PT(74.37, 25), PT(102.92, 4.685), PT(25.469, 62), PT(51, 62),
    PT(51, 78), PT(18.84, 78), PT(20.497, 186), PT(53.5, 186), PT(53.5, 202), PT(28.62, 202),
    PT(26.07, 199.45), PT(234.531, 62), PT(209, 62), PT(209, 78), PT(241.16, 78), PT(239.503, 186),
    PT(206.5, 186), PT(206.5, 202), PT(231.38, 202), PT(233.93, 199.45), PT(74, 28), PT(186, 28),
    PT(206, 68.5), PT(186, 109), PT(74, 109), PT(54, 68.5), PT(74.274, 28), PT(185.726, 28),
    PT(206.028, 68.5), PT(185.726, 109), PT(74.274, 109), PT(53.972, 68.5), PT(74.274, 28), PT(76.126, 31),
    PT(183.874, 31), PT(202.672, 68.5), PT(183.874, 106), PT(76.126, 106), PT(57.328, 68.5), PT(76.126, 31),
    PT(77.296, 32), PT(182.704, 32), PT(201.613, 68.5), PT(182.704, 105), PT(77.296, 105), PT(58.387, 68.5),
    PT(77.296, 32), PT(77.904, 33), PT(182.096, 33), PT(200.487, 68.5), PT(182.096, 104), PT(77.904, 104),
    PT(59.513, 68.5), PT(77.904, 33), PT(75, 28), PT(185, 28), PT(191, 40.5), PT(69, 40.5),
    PT(106, 212), PT(113, 225), PT(106, 223.5), PT(99, 225), PT(107, 212), PT(114, 213.5),
    PT(121, 212), PT(114, 225), PT(122, 212), PT(129, 225), PT(122, 223.5), PT(115, 225),
    PT(123, 212), PT(130, 213.5), PT(137, 212), PT(130, 225), PT(138, 212), PT(145, 225),
    PT(138, 223.5), PT(131, 225), PT(139, 212), PT(146, 213.5), PT(153, 212), PT(146, 225),
    PT(154, 212), PT(161, 225), PT(154, 223.5), PT(147, 225), PT(57.62, 231), PT(122, 231),
    PT(130, 236), PT(138, 231), PT(202.38, 231), PT(199.45, 233.93), PT(196.385, 235.2), PT(139.5, 235.2),
    PT(130, 241), PT(120.5, 235.2), PT(63.615, 235.2), PT(60.55, 233.93), PT(80, 235.7), PT(84, 235.7),
    PT(84, 232.4), PT(87, 235.7), PT(91, 235.7), PT(91, 232.4), PT(94, 235.7), PT(98, 235.7),
    PT(98, 232.4), PT(101, 235.7), PT(105, 235.7), PT(105, 232.4), PT(108, 235.7), PT(112, 235.7),
    PT(112, 232.4),
};

static const FrameShape s_transporter_shapes[] = {
    POLY(0, 34, 4.77, 4.77, 255.23, 255.23, 1), // border
    POLY(34, 4, 77.93, 5.93, 182.07, 24.07, 0), // date plate
    POLY(38, 8, 74.3, 4.615, 185.7, 25.07, 6), // date plate
    POLY(46, 4, 18.77, 61.93, 51.07, 78.07, 9), // gauge's word and reading blocks
    POLY(50, 5, 20.427, 185.93, 53.57, 202.07, 9), // gauge's word and reading blocks
    POLY(55, 4, 208.93, 61.93, 241.23, 78.07, 9), // gauge's word and reading blocks
    POLY(59, 5, 206.43, 185.93, 239.573, 202.07, 9), // gauge's word and reading blocks
    MESH(64, 6, 53.93, 27.93, 206.07, 109.07, 10, 1, 5), // hexagon and its mesh
    POLY(70, 14, 53.902, 27.93, 206.098, 109.07, 6), // hexagon and its mesh
    POLY(84, 14, 58.317, 31.93, 201.683, 105.07, 1), // hexagon and its mesh
    POLY(98, 4, 68.93, 27.93, 191.07, 40.57, 9), // arms and struts
    POLY(102, 4, 98.93, 211.93, 113.07, 225.07, 2), // foot's triangles
    POLY(106, 4, 106.93, 211.93, 121.07, 225.07, 3), // foot's triangles
    POLY(110, 4, 114.93, 211.93, 129.07, 225.07, 4), // foot's triangles
    POLY(114, 4, 122.93, 211.93, 137.07, 225.07, 1), // foot's triangles
    POLY(118, 4, 130.93, 211.93, 145.07, 225.07, 4), // foot's triangles
    POLY(122, 4, 138.93, 211.93, 153.07, 225.07, 3), // foot's triangles
    POLY(126, 4, 146.93, 211.93, 161.07, 225.07, 2), // foot's triangles
    POLY(130, 12, 57.55, 230.93, 202.45, 241.07, 6), // notched bar under the foot
    POLY(142, 3, 79.93, 232.33, 84.07, 235.77, 0), // notched bar under the foot
    POLY(145, 3, 86.93, 232.33, 91.07, 235.77, 0), // notched bar under the foot
    POLY(148, 3, 93.93, 232.33, 98.07, 235.77, 0), // notched bar under the foot
    POLY(151, 3, 100.93, 232.33, 105.07, 235.77, 0), // notched bar under the foot
    POLY(154, 3, 107.93, 232.33, 112.07, 235.77, 0), // notched bar under the foot
};

static const FrameArt s_transporter = {s_transporter_shapes, s_transporter_points, ARRAY_LENGTH(s_transporter_shapes)};

const FrameLook frame_klingon_transporter_looks[FRAME_THEMES] = ROUND_KLINGON_LOOKS(s_transporter);
