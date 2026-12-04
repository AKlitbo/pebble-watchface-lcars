/**
 * @file served_frames.g.h
 * @brief The face's frames, with the id the watch and the phone know each by, each served frame's hash
 * for each platform, and the frames the watch keeps as resources.
 *
 * Include it in the one file that hands the tables to frame_link_open. A bundled frame, or one a
 * platform has no page for, has a hash of 0 there, so the watch never asks for it.
 *
 * Written by the frame plugin. Run paf gen <face> served rather than editing it by hand.
 */
#pragma once

#include <pebble.h>

#include "io/frame_link.h"

/// how many ids the table has
#define SERVED_FRAME_COUNT 150

#define SERVED_FRAME_KLINGON_ENGINEERING_MIRRORED_BORG_REPLICA 0 ///< klingon/engineering-mirrored/borg-replica
#define SERVED_FRAME_KLINGON_ENGINEERING_MIRRORED_CARDASSIAN_REPLICA 1 ///< klingon/engineering-mirrored/cardassian-replica
#define SERVED_FRAME_KLINGON_ENGINEERING_MIRRORED_CLASSIC 2 ///< klingon/engineering-mirrored/classic
#define SERVED_FRAME_KLINGON_ENGINEERING_MIRRORED_DEEP_SPACE_NINE 3 ///< klingon/engineering-mirrored/deep-space-nine
#define SERVED_FRAME_KLINGON_ENGINEERING_MIRRORED_DEFIANT 4 ///< klingon/engineering-mirrored/defiant
#define SERVED_FRAME_KLINGON_ENGINEERING_MIRRORED_KLINGON 5 ///< klingon/engineering-mirrored/klingon
#define SERVED_FRAME_KLINGON_ENGINEERING_MIRRORED_LOWER_DECKS 6 ///< klingon/engineering-mirrored/lower-decks
#define SERVED_FRAME_KLINGON_ENGINEERING_MIRRORED_LOWER_DECKS_MONO 7 ///< klingon/engineering-mirrored/lower-decks-mono
#define SERVED_FRAME_KLINGON_ENGINEERING_MIRRORED_LOWER_DECKS_PADD 8 ///< klingon/engineering-mirrored/lower-decks-padd
#define SERVED_FRAME_KLINGON_ENGINEERING_MIRRORED_LOWER_DECKS_PADD_MONO 9 ///< klingon/engineering-mirrored/lower-decks-padd-mono
#define SERVED_FRAME_KLINGON_ENGINEERING_MIRRORED_MONO 10 ///< klingon/engineering-mirrored/mono
#define SERVED_FRAME_KLINGON_ENGINEERING_MIRRORED_NEMESIS_BLUE 11 ///< klingon/engineering-mirrored/nemesis-blue
#define SERVED_FRAME_KLINGON_ENGINEERING_MIRRORED_ROMULAN_REPLICA 12 ///< klingon/engineering-mirrored/romulan-replica
#define SERVED_FRAME_KLINGON_ENGINEERING_MIRRORED_VOYAGER 13 ///< klingon/engineering-mirrored/voyager
#define SERVED_FRAME_KLINGON_ENGINEERING_MIRRORED_VOYAGER_MONO 14 ///< klingon/engineering-mirrored/voyager-mono
#define SERVED_FRAME_KLINGON_ENGINEERING_BORG_REPLICA 15 ///< klingon/engineering/borg-replica
#define SERVED_FRAME_KLINGON_ENGINEERING_CARDASSIAN_REPLICA 16 ///< klingon/engineering/cardassian-replica
#define SERVED_FRAME_KLINGON_ENGINEERING_CLASSIC 17 ///< klingon/engineering/classic
#define SERVED_FRAME_KLINGON_ENGINEERING_DEEP_SPACE_NINE 18 ///< klingon/engineering/deep-space-nine
#define SERVED_FRAME_KLINGON_ENGINEERING_DEFIANT 19 ///< klingon/engineering/defiant
#define SERVED_FRAME_KLINGON_ENGINEERING_KLINGON 20 ///< klingon/engineering/klingon
#define SERVED_FRAME_KLINGON_ENGINEERING_LOWER_DECKS 21 ///< klingon/engineering/lower-decks
#define SERVED_FRAME_KLINGON_ENGINEERING_LOWER_DECKS_MONO 22 ///< klingon/engineering/lower-decks-mono
#define SERVED_FRAME_KLINGON_ENGINEERING_LOWER_DECKS_PADD 23 ///< klingon/engineering/lower-decks-padd
#define SERVED_FRAME_KLINGON_ENGINEERING_LOWER_DECKS_PADD_MONO 24 ///< klingon/engineering/lower-decks-padd-mono
#define SERVED_FRAME_KLINGON_ENGINEERING_MONO 25 ///< klingon/engineering/mono
#define SERVED_FRAME_KLINGON_ENGINEERING_NEMESIS_BLUE 26 ///< klingon/engineering/nemesis-blue
#define SERVED_FRAME_KLINGON_ENGINEERING_ROMULAN_REPLICA 27 ///< klingon/engineering/romulan-replica
#define SERVED_FRAME_KLINGON_ENGINEERING_VOYAGER 28 ///< klingon/engineering/voyager
#define SERVED_FRAME_KLINGON_ENGINEERING_VOYAGER_MONO 29 ///< klingon/engineering/voyager-mono
#define SERVED_FRAME_KLINGON_TRANSPORTER_BORG_REPLICA 30 ///< klingon/transporter/borg-replica
#define SERVED_FRAME_KLINGON_TRANSPORTER_CARDASSIAN_REPLICA 31 ///< klingon/transporter/cardassian-replica
#define SERVED_FRAME_KLINGON_TRANSPORTER_CLASSIC 32 ///< klingon/transporter/classic
#define SERVED_FRAME_KLINGON_TRANSPORTER_DEEP_SPACE_NINE 33 ///< klingon/transporter/deep-space-nine
#define SERVED_FRAME_KLINGON_TRANSPORTER_DEFIANT 34 ///< klingon/transporter/defiant
#define SERVED_FRAME_KLINGON_TRANSPORTER_KLINGON 35 ///< klingon/transporter/klingon
#define SERVED_FRAME_KLINGON_TRANSPORTER_LOWER_DECKS 36 ///< klingon/transporter/lower-decks
#define SERVED_FRAME_KLINGON_TRANSPORTER_LOWER_DECKS_MONO 37 ///< klingon/transporter/lower-decks-mono
#define SERVED_FRAME_KLINGON_TRANSPORTER_LOWER_DECKS_PADD 38 ///< klingon/transporter/lower-decks-padd
#define SERVED_FRAME_KLINGON_TRANSPORTER_LOWER_DECKS_PADD_MONO 39 ///< klingon/transporter/lower-decks-padd-mono
#define SERVED_FRAME_KLINGON_TRANSPORTER_MONO 40 ///< klingon/transporter/mono
#define SERVED_FRAME_KLINGON_TRANSPORTER_NEMESIS_BLUE 41 ///< klingon/transporter/nemesis-blue
#define SERVED_FRAME_KLINGON_TRANSPORTER_ROMULAN_REPLICA 42 ///< klingon/transporter/romulan-replica
#define SERVED_FRAME_KLINGON_TRANSPORTER_VOYAGER 43 ///< klingon/transporter/voyager
#define SERVED_FRAME_KLINGON_TRANSPORTER_VOYAGER_MONO 44 ///< klingon/transporter/voyager-mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_BORG_REPLICA 45 ///< starfleet/engineering-mirrored/borg-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_CARDASSIAN_REPLICA 46 ///< starfleet/engineering-mirrored/cardassian-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_CLASSIC 47 ///< starfleet/engineering-mirrored/classic
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_DEEP_SPACE_NINE 48 ///< starfleet/engineering-mirrored/deep-space-nine
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_DEFIANT 49 ///< starfleet/engineering-mirrored/defiant
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_KLINGON_REPLICA 50 ///< starfleet/engineering-mirrored/klingon-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_LOWER_DECKS 51 ///< starfleet/engineering-mirrored/lower-decks
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_LOWER_DECKS_MONO 52 ///< starfleet/engineering-mirrored/lower-decks-mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_LOWER_DECKS_PADD 53 ///< starfleet/engineering-mirrored/lower-decks-padd
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_LOWER_DECKS_PADD_MONO 54 ///< starfleet/engineering-mirrored/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_MONO 55 ///< starfleet/engineering-mirrored/mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_NEMESIS_BLUE 56 ///< starfleet/engineering-mirrored/nemesis-blue
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_ROMULAN_REPLICA 57 ///< starfleet/engineering-mirrored/romulan-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_VOYAGER 58 ///< starfleet/engineering-mirrored/voyager
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_VOYAGER_MONO 59 ///< starfleet/engineering-mirrored/voyager-mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_BORG_REPLICA 60 ///< starfleet/engineering/borg-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_CARDASSIAN_REPLICA 61 ///< starfleet/engineering/cardassian-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_CLASSIC 62 ///< starfleet/engineering/classic
#define SERVED_FRAME_STARFLEET_ENGINEERING_DEEP_SPACE_NINE 63 ///< starfleet/engineering/deep-space-nine
#define SERVED_FRAME_STARFLEET_ENGINEERING_DEFIANT 64 ///< starfleet/engineering/defiant
#define SERVED_FRAME_STARFLEET_ENGINEERING_KLINGON_REPLICA 65 ///< starfleet/engineering/klingon-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_LOWER_DECKS 66 ///< starfleet/engineering/lower-decks
#define SERVED_FRAME_STARFLEET_ENGINEERING_LOWER_DECKS_MONO 67 ///< starfleet/engineering/lower-decks-mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_LOWER_DECKS_PADD 68 ///< starfleet/engineering/lower-decks-padd
#define SERVED_FRAME_STARFLEET_ENGINEERING_LOWER_DECKS_PADD_MONO 69 ///< starfleet/engineering/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_MONO 70 ///< starfleet/engineering/mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_NEMESIS_BLUE 71 ///< starfleet/engineering/nemesis-blue
#define SERVED_FRAME_STARFLEET_ENGINEERING_ROMULAN_REPLICA 72 ///< starfleet/engineering/romulan-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_VOYAGER 73 ///< starfleet/engineering/voyager
#define SERVED_FRAME_STARFLEET_ENGINEERING_VOYAGER_MONO 74 ///< starfleet/engineering/voyager-mono
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_BORG_REPLICA 75 ///< starfleet/stardate-mirrored/borg-replica
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_CARDASSIAN_REPLICA 76 ///< starfleet/stardate-mirrored/cardassian-replica
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_CLASSIC 77 ///< starfleet/stardate-mirrored/classic
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_DEEP_SPACE_NINE 78 ///< starfleet/stardate-mirrored/deep-space-nine
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_DEFIANT 79 ///< starfleet/stardate-mirrored/defiant
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_KLINGON_REPLICA 80 ///< starfleet/stardate-mirrored/klingon-replica
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_LOWER_DECKS 81 ///< starfleet/stardate-mirrored/lower-decks
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_LOWER_DECKS_MONO 82 ///< starfleet/stardate-mirrored/lower-decks-mono
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_LOWER_DECKS_PADD 83 ///< starfleet/stardate-mirrored/lower-decks-padd
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_LOWER_DECKS_PADD_MONO 84 ///< starfleet/stardate-mirrored/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_MONO 85 ///< starfleet/stardate-mirrored/mono
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_NEMESIS_BLUE 86 ///< starfleet/stardate-mirrored/nemesis-blue
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_ROMULAN_REPLICA 87 ///< starfleet/stardate-mirrored/romulan-replica
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_VOYAGER 88 ///< starfleet/stardate-mirrored/voyager
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_VOYAGER_MONO 89 ///< starfleet/stardate-mirrored/voyager-mono
#define SERVED_FRAME_STARFLEET_STARDATE_BORG_REPLICA 90 ///< starfleet/stardate/borg-replica
#define SERVED_FRAME_STARFLEET_STARDATE_CARDASSIAN_REPLICA 91 ///< starfleet/stardate/cardassian-replica
#define SERVED_FRAME_STARFLEET_STARDATE_CLASSIC 92 ///< starfleet/stardate/classic, bundled
#define SERVED_FRAME_STARFLEET_STARDATE_DEEP_SPACE_NINE 93 ///< starfleet/stardate/deep-space-nine
#define SERVED_FRAME_STARFLEET_STARDATE_DEFIANT 94 ///< starfleet/stardate/defiant
#define SERVED_FRAME_STARFLEET_STARDATE_KLINGON_REPLICA 95 ///< starfleet/stardate/klingon-replica
#define SERVED_FRAME_STARFLEET_STARDATE_LOWER_DECKS 96 ///< starfleet/stardate/lower-decks
#define SERVED_FRAME_STARFLEET_STARDATE_LOWER_DECKS_MONO 97 ///< starfleet/stardate/lower-decks-mono
#define SERVED_FRAME_STARFLEET_STARDATE_LOWER_DECKS_PADD 98 ///< starfleet/stardate/lower-decks-padd
#define SERVED_FRAME_STARFLEET_STARDATE_LOWER_DECKS_PADD_MONO 99 ///< starfleet/stardate/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_STARDATE_MONO 100 ///< starfleet/stardate/mono
#define SERVED_FRAME_STARFLEET_STARDATE_NEMESIS_BLUE 101 ///< starfleet/stardate/nemesis-blue
#define SERVED_FRAME_STARFLEET_STARDATE_ROMULAN_REPLICA 102 ///< starfleet/stardate/romulan-replica
#define SERVED_FRAME_STARFLEET_STARDATE_VOYAGER 103 ///< starfleet/stardate/voyager
#define SERVED_FRAME_STARFLEET_STARDATE_VOYAGER_MONO 104 ///< starfleet/stardate/voyager-mono
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_BORG_REPLICA 105 ///< starfleet/tactical-mirrored/borg-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_CARDASSIAN_REPLICA 106 ///< starfleet/tactical-mirrored/cardassian-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_CLASSIC 107 ///< starfleet/tactical-mirrored/classic
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_DEEP_SPACE_NINE 108 ///< starfleet/tactical-mirrored/deep-space-nine
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_DEFIANT 109 ///< starfleet/tactical-mirrored/defiant
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_KLINGON_REPLICA 110 ///< starfleet/tactical-mirrored/klingon-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_LOWER_DECKS 111 ///< starfleet/tactical-mirrored/lower-decks
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_LOWER_DECKS_MONO 112 ///< starfleet/tactical-mirrored/lower-decks-mono
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_LOWER_DECKS_PADD 113 ///< starfleet/tactical-mirrored/lower-decks-padd
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_LOWER_DECKS_PADD_MONO 114 ///< starfleet/tactical-mirrored/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_MONO 115 ///< starfleet/tactical-mirrored/mono
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_NEMESIS_BLUE 116 ///< starfleet/tactical-mirrored/nemesis-blue
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_ROMULAN_REPLICA 117 ///< starfleet/tactical-mirrored/romulan-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_VOYAGER 118 ///< starfleet/tactical-mirrored/voyager
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_VOYAGER_MONO 119 ///< starfleet/tactical-mirrored/voyager-mono
#define SERVED_FRAME_STARFLEET_TACTICAL_BORG_REPLICA 120 ///< starfleet/tactical/borg-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_CARDASSIAN_REPLICA 121 ///< starfleet/tactical/cardassian-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_CLASSIC 122 ///< starfleet/tactical/classic
#define SERVED_FRAME_STARFLEET_TACTICAL_DEEP_SPACE_NINE 123 ///< starfleet/tactical/deep-space-nine
#define SERVED_FRAME_STARFLEET_TACTICAL_DEFIANT 124 ///< starfleet/tactical/defiant
#define SERVED_FRAME_STARFLEET_TACTICAL_KLINGON_REPLICA 125 ///< starfleet/tactical/klingon-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_LOWER_DECKS 126 ///< starfleet/tactical/lower-decks
#define SERVED_FRAME_STARFLEET_TACTICAL_LOWER_DECKS_MONO 127 ///< starfleet/tactical/lower-decks-mono
#define SERVED_FRAME_STARFLEET_TACTICAL_LOWER_DECKS_PADD 128 ///< starfleet/tactical/lower-decks-padd
#define SERVED_FRAME_STARFLEET_TACTICAL_LOWER_DECKS_PADD_MONO 129 ///< starfleet/tactical/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_TACTICAL_MONO 130 ///< starfleet/tactical/mono
#define SERVED_FRAME_STARFLEET_TACTICAL_NEMESIS_BLUE 131 ///< starfleet/tactical/nemesis-blue
#define SERVED_FRAME_STARFLEET_TACTICAL_ROMULAN_REPLICA 132 ///< starfleet/tactical/romulan-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_VOYAGER 133 ///< starfleet/tactical/voyager
#define SERVED_FRAME_STARFLEET_TACTICAL_VOYAGER_MONO 134 ///< starfleet/tactical/voyager-mono
#define SERVED_FRAME_STARFLEET_TRANSPORTER_BORG_REPLICA 135 ///< starfleet/transporter/borg-replica
#define SERVED_FRAME_STARFLEET_TRANSPORTER_CARDASSIAN_REPLICA 136 ///< starfleet/transporter/cardassian-replica
#define SERVED_FRAME_STARFLEET_TRANSPORTER_CLASSIC 137 ///< starfleet/transporter/classic
#define SERVED_FRAME_STARFLEET_TRANSPORTER_DEEP_SPACE_NINE 138 ///< starfleet/transporter/deep-space-nine
#define SERVED_FRAME_STARFLEET_TRANSPORTER_DEFIANT 139 ///< starfleet/transporter/defiant
#define SERVED_FRAME_STARFLEET_TRANSPORTER_KLINGON_REPLICA 140 ///< starfleet/transporter/klingon-replica
#define SERVED_FRAME_STARFLEET_TRANSPORTER_LOWER_DECKS 141 ///< starfleet/transporter/lower-decks
#define SERVED_FRAME_STARFLEET_TRANSPORTER_LOWER_DECKS_MONO 142 ///< starfleet/transporter/lower-decks-mono
#define SERVED_FRAME_STARFLEET_TRANSPORTER_LOWER_DECKS_PADD 143 ///< starfleet/transporter/lower-decks-padd
#define SERVED_FRAME_STARFLEET_TRANSPORTER_LOWER_DECKS_PADD_MONO 144 ///< starfleet/transporter/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_TRANSPORTER_MONO 145 ///< starfleet/transporter/mono
#define SERVED_FRAME_STARFLEET_TRANSPORTER_NEMESIS_BLUE 146 ///< starfleet/transporter/nemesis-blue
#define SERVED_FRAME_STARFLEET_TRANSPORTER_ROMULAN_REPLICA 147 ///< starfleet/transporter/romulan-replica
#define SERVED_FRAME_STARFLEET_TRANSPORTER_VOYAGER 148 ///< starfleet/transporter/voyager
#define SERVED_FRAME_STARFLEET_TRANSPORTER_VOYAGER_MONO 149 ///< starfleet/transporter/voyager-mono

/// how many frames the watch keeps
#define SERVED_FRAME_BUNDLED_COUNT 1

/** Each served frame's hash by id. */
static const uint32_t s_served_frame_hashes[SERVED_FRAME_COUNT] = {
#if defined(PBL_PLATFORM_EMERY)
    0xf0a0f2f8, ///< 0
    0x3ca9ccf2, ///< 1
    0xa931d900, ///< 2
    0xd997f0b0, ///< 3
    0x53b54447, ///< 4
    0xbd03631d, ///< 5
    0x5b6fd58d, ///< 6
    0x76a05316, ///< 7
    0x7e34d405, ///< 8
    0x61f3915e, ///< 9
    0x8094b125, ///< 10
    0xd7f433aa, ///< 11
    0x61c1371e, ///< 12
    0xa9a76d70, ///< 13
    0xd1693464, ///< 14
    0xe3592913, ///< 15
    0x9b7e161d, ///< 16
    0x7755f548, ///< 17
    0x5015445f, ///< 18
    0xed4419f1, ///< 19
    0xfde1d766, ///< 20
    0x81b50363, ///< 21
    0x4e112fa4, ///< 22
    0x0dca390d, ///< 23
    0x2d33eaf6, ///< 24
    0x108ecbd5, ///< 25
    0x54448077, ///< 26
    0xc015ff06, ///< 27
    0x3fa3f9c8, ///< 28
    0xea581502, ///< 29
    0x63c4c83f, ///< 30
    0x72bc4627, ///< 31
    0x6659bad7, ///< 32
    0x832cd6bf, ///< 33
    0x40e106ee, ///< 34
    0x2bee5ba0, ///< 35
    0xb961c9de, ///< 36
    0xfb49c665, ///< 37
    0x0ae8c2a6, ///< 38
    0x2e8799a5, ///< 39
    0x434ff6eb, ///< 40
    0x5e2ad617, ///< 41
    0x6c657f67, ///< 42
    0x9fc6018d, ///< 43
    0x32dff1d8, ///< 44
    0x3746606f, ///< 45
    0xfacb3880, ///< 46
    0xb459e7e2, ///< 47
    0x8196b9c4, ///< 48
    0x0b0efbb0, ///< 49
    0x89a42efe, ///< 50
    0xcf020d67, ///< 51
    0x71c669a0, ///< 52
    0x6424d0ae, ///< 53
    0xfc9883da, ///< 54
    0xe148a4d1, ///< 55
    0x71c0a420, ///< 56
    0xa85c5278, ///< 57
    0x278c71da, ///< 58
    0x15242cc4, ///< 59
    0xc322a082, ///< 60
    0x9904070e, ///< 61
    0x50dbd644, ///< 62
    0x639a8f90, ///< 63
    0xcb59ca7e, ///< 64
    0xc2cf380a, ///< 65
    0x2bc0d367, ///< 66
    0xec36a177, ///< 67
    0x12d8526c, ///< 68
    0xd7864758, ///< 69
    0x83e72677, ///< 70
    0x4bfa0bf8, ///< 71
    0x90a513b5, ///< 72
    0xcf9e54a9, ///< 73
    0x852fe321, ///< 74
    0x0394022d, ///< 75
    0x38bbe783, ///< 76
    0x4ddc892f, ///< 77
    0x38a111b2, ///< 78
    0xec44bf7f, ///< 79
    0x87ce4087, ///< 80
    0x3e9ae23b, ///< 81
    0xbb76ffbf, ///< 82
    0x6c8a7a5e, ///< 83
    0x137929e4, ///< 84
    0x1fc53db7, ///< 85
    0xf85161ed, ///< 86
    0x3b30e91d, ///< 87
    0x5a72b252, ///< 88
    0x7c102c58, ///< 89
    0x5124f98e, ///< 90
    0x9abcb40c, ///< 91
    0x00000000, ///< 92
    0xce9dd493, ///< 93
    0xf7103ff5, ///< 94
    0x70dfd5b6, ///< 95
    0x10e50846, ///< 96
    0x1513a3e8, ///< 97
    0x3f724704, ///< 98
    0xd67dbe56, ///< 99
    0x6423886d, ///< 100
    0x6e2e9943, ///< 101
    0x4891007b, ///< 102
    0x17b2a401, ///< 103
    0xec4b8427, ///< 104
    0xf8c59d32, ///< 105
    0xf211efa4, ///< 106
    0x44b995a8, ///< 107
    0x8f31621c, ///< 108
    0xe119b661, ///< 109
    0x25fd0523, ///< 110
    0x66bc0657, ///< 111
    0x08a3b1ae, ///< 112
    0x1ab55556, ///< 113
    0x114c1c9a, ///< 114
    0x3c7a53f0, ///< 115
    0x8a6baa58, ///< 116
    0x2c3d52fd, ///< 117
    0x892064d6, ///< 118
    0xca27ad38, ///< 119
    0x105f6b41, ///< 120
    0xe67259cd, ///< 121
    0xc7c77fac, ///< 122
    0x5d850ad7, ///< 123
    0x5d0f56dd, ///< 124
    0x88dd3b57, ///< 125
    0x6611916c, ///< 126
    0x780a2c02, ///< 127
    0x48680371, ///< 128
    0x41e5ad0b, ///< 129
    0xbaac9709, ///< 130
    0xaceefb22, ///< 131
    0x62c7f11f, ///< 132
    0xd92d254e, ///< 133
    0xcec4797d, ///< 134
    0x54137119, ///< 135
    0xa07b5d71, ///< 136
    0x97ff611c, ///< 137
    0xee62eca4, ///< 138
    0xdf66fe50, ///< 139
    0x67867143, ///< 140
    0x05473e51, ///< 141
    0xd420d6f6, ///< 142
    0xbe1d91ae, ///< 143
    0x1a3ecab8, ///< 144
    0x1e0d42b3, ///< 145
    0x63d5e137, ///< 146
    0xaa404a30, ///< 147
    0x98724aea, ///< 148
    0x9c5f10f9, ///< 149
#endif
};

/** The frames the watch keeps, with their resources. */
static const BundledFrame s_bundled_frames[SERVED_FRAME_BUNDLED_COUNT] = {
    {92, RESOURCE_ID_IMAGE_BG_CLASSIC}, ///< starfleet/stardate/classic
};
