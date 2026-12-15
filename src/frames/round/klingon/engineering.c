/**
 * @file engineering.c
 * @brief The round Klingon Engineering frame as shapes.
 *
 * The stacked clock in a tall hexagon, with the date on a plate at the top, the coordinates at each end of it, and a block
 * at each end of the gauge.
 *
 * Only the computer compiles this. npm run gen:frames packs it into resources/data/frames-round.g.bin,
 * and a round watch reads one look at a time from there.
 */
#include "round_klingon.h"

// every polygon's points, in the order the shapes below use them
static const FramePoint s_engineering_points[] = {
    PT(255.16, 154.899), PT(236.109, 200.9), PT(200.9, 236.109), PT(154.899, 255.16), PT(105.101, 255.16), PT(59.1, 236.109),
    PT(23.891, 200.9), PT(4.84, 154.899), PT(4.84, 105.101), PT(23.891, 59.1), PT(59.1, 23.891), PT(105.101, 4.84),
    PT(154.899, 4.84), PT(200.9, 23.891), PT(236.109, 59.1), PT(255.16, 105.101), PT(255.16, 154.899), PT(253.96, 154.661),
    PT(235.091, 200.22), PT(200.22, 235.091), PT(154.661, 253.96), PT(105.339, 253.96), PT(59.78, 235.091), PT(24.909, 200.22),
    PT(6.04, 154.661), PT(6.04, 105.339), PT(24.909, 59.78), PT(59.78, 24.909), PT(105.339, 6.04), PT(154.661, 6.04),
    PT(200.22, 24.909), PT(235.091, 59.78), PT(253.96, 105.339), PT(253.96, 154.661), PT(104, 6), PT(156, 6),
    PT(182, 24), PT(78, 24), PT(104.08, 6.315), PT(80.63, 23), PT(179.37, 23), PT(155.92, 6.315),
    PT(157.08, 4.685), PT(185.63, 25), PT(74.37, 25), PT(102.92, 4.685), PT(224.65, 53.35), PT(232.69, 61.39),
    PT(251.13, 105.91), PT(251.13, 127.89), PT(248.18, 127.94), PT(248.18, 106.49), PT(230.19, 63.05), PT(222.35, 55.21),
    PT(251.13, 132.11), PT(251.13, 154.09), PT(232.69, 198.61), PT(224.65, 206.65), PT(222.35, 204.79), PT(230.19, 196.95),
    PT(248.18, 153.51), PT(248.18, 132.06), PT(63.5, 24), PT(103, 24), PT(98, 36), PT(52, 36),
    PT(196.5, 24), PT(157, 24), PT(162, 36), PT(208, 36), PT(25.469, 62), PT(48.19, 62),
    PT(46.41, 78), PT(18.84, 78), PT(17.182, 178), PT(46.3, 178), PT(48.08, 194), PT(23.812, 194),
    PT(54, 38.5), PT(128, 38.5), PT(138, 128.5), PT(128, 218.5), PT(54, 218.5), PT(44, 128.5),
    PT(53.853, 38.5), PT(128.147, 38.5), PT(137.859, 128.5), PT(128.147, 218.5), PT(53.853, 218.5), PT(44.141, 128.5),
    PT(53.853, 38.5), PT(56.547, 41.5), PT(125.453, 41.5), PT(134.841, 128.5), PT(125.453, 215.5), PT(56.547, 215.5),
    PT(47.159, 128.5), PT(56.547, 41.5), PT(57.148, 42.5), PT(124.852, 42.5), PT(133.553, 128.5), PT(124.852, 214.5),
    PT(57.148, 214.5), PT(48.447, 128.5), PT(57.148, 42.5), PT(58.052, 43.5), PT(123.948, 43.5), PT(132.547, 128.5),
    PT(123.948, 213.5), PT(58.052, 213.5), PT(49.453, 128.5), PT(58.052, 43.5), PT(114, 223), PT(121, 235),
    PT(114, 233.5), PT(107, 235), PT(115, 223), PT(122, 224.5), PT(129, 223), PT(122, 235),
    PT(130, 223), PT(137, 235), PT(130, 233.5), PT(123, 235), PT(131, 223), PT(138, 224.5),
    PT(145, 223), PT(138, 235), PT(146, 223), PT(153, 235), PT(146, 233.5), PT(139, 235),
    PT(73.993, 239.5), PT(122, 239.5), PT(130, 244.5), PT(138, 239.5), PT(186.007, 239.5), PT(175.87, 243.7),
    PT(139.5, 243.7), PT(130, 249.5), PT(120.5, 243.7), PT(84.13, 243.7), PT(92, 244.2), PT(96, 244.2),
    PT(96, 240.9), PT(99, 244.2), PT(103, 244.2), PT(103, 240.9), PT(106, 244.2), PT(110, 244.2),
    PT(110, 240.9), PT(113, 244.2), PT(117, 244.2), PT(117, 240.9), PT(120, 244.2), PT(124, 244.2),
    PT(124, 240.9),
};

static const FrameShape s_engineering_shapes[] = {
    POLY(0, 34, 4.77, 4.77, 255.23, 255.23, 1), // border
    POLY(34, 4, 77.93, 5.93, 182.07, 24.07, 0), // date plate
    POLY(38, 8, 74.3, 4.615, 185.7, 25.07, 6), // date plate
    POLY(46, 8, 222.28, 53.28, 251.2, 128.01, 6), // arms and struts
    POLY(54, 8, 222.28, 131.99, 251.2, 206.72, 3), // arms and struts
    POLY(62, 4, 51.93, 23.93, 103.07, 36.07, 9), // arms and struts
    POLY(66, 4, 156.93, 23.93, 208.07, 36.07, 9), // arms and struts
    POLY(70, 4, 18.77, 61.93, 48.26, 78.07, 9), // gauge's word and reading blocks
    POLY(74, 4, 17.112, 177.93, 48.15, 194.07, 9), // gauge's word and reading blocks
    MESH(78, 6, 43.93, 38.43, 138.07, 218.57, 10, 1, 5), // hexagon and its mesh
    POLY(84, 14, 44.071, 38.43, 137.929, 218.57, 6), // hexagon and its mesh
    POLY(98, 14, 48.377, 42.43, 133.623, 214.57, 1), // hexagon and its mesh
    POLY(112, 4, 106.93, 222.93, 121.07, 235.07, 2), // foot's triangles
    POLY(116, 4, 114.93, 222.93, 129.07, 235.07, 3), // foot's triangles
    POLY(120, 4, 122.93, 222.93, 137.07, 235.07, 4), // foot's triangles
    POLY(124, 4, 130.93, 222.93, 145.07, 235.07, 1), // foot's triangles
    POLY(128, 4, 138.93, 222.93, 153.07, 235.07, 4), // foot's triangles
    POLY(132, 10, 73.923, 239.43, 186.077, 249.57, 6), // notched bar under the foot
    POLY(142, 3, 91.93, 240.83, 96.07, 244.27, 0), // notched bar under the foot
    POLY(145, 3, 98.93, 240.83, 103.07, 244.27, 0), // notched bar under the foot
    POLY(148, 3, 105.93, 240.83, 110.07, 244.27, 0), // notched bar under the foot
    POLY(151, 3, 112.93, 240.83, 117.07, 244.27, 0), // notched bar under the foot
    POLY(154, 3, 119.93, 240.83, 124.07, 244.27, 0), // notched bar under the foot
};

static const FrameArt s_engineering = {s_engineering_shapes, s_engineering_points, ARRAY_LENGTH(s_engineering_shapes)};

const FrameLook frame_klingon_engineering_looks[FRAME_THEMES] = ROUND_KLINGON_LOOKS(s_engineering);
