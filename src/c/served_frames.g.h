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
#define SERVED_FRAME_COUNT 255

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
#define SERVED_FRAME_KLINGON_STARDATE_MIRRORED_BORG_REPLICA 30 ///< klingon/stardate-mirrored/borg-replica
#define SERVED_FRAME_KLINGON_STARDATE_MIRRORED_CARDASSIAN_REPLICA 31 ///< klingon/stardate-mirrored/cardassian-replica
#define SERVED_FRAME_KLINGON_STARDATE_MIRRORED_CLASSIC 32 ///< klingon/stardate-mirrored/classic
#define SERVED_FRAME_KLINGON_STARDATE_MIRRORED_DEEP_SPACE_NINE 33 ///< klingon/stardate-mirrored/deep-space-nine
#define SERVED_FRAME_KLINGON_STARDATE_MIRRORED_DEFIANT 34 ///< klingon/stardate-mirrored/defiant
#define SERVED_FRAME_KLINGON_STARDATE_MIRRORED_KLINGON 35 ///< klingon/stardate-mirrored/klingon
#define SERVED_FRAME_KLINGON_STARDATE_MIRRORED_LOWER_DECKS 36 ///< klingon/stardate-mirrored/lower-decks
#define SERVED_FRAME_KLINGON_STARDATE_MIRRORED_LOWER_DECKS_MONO 37 ///< klingon/stardate-mirrored/lower-decks-mono
#define SERVED_FRAME_KLINGON_STARDATE_MIRRORED_LOWER_DECKS_PADD 38 ///< klingon/stardate-mirrored/lower-decks-padd
#define SERVED_FRAME_KLINGON_STARDATE_MIRRORED_LOWER_DECKS_PADD_MONO 39 ///< klingon/stardate-mirrored/lower-decks-padd-mono
#define SERVED_FRAME_KLINGON_STARDATE_MIRRORED_MONO 40 ///< klingon/stardate-mirrored/mono
#define SERVED_FRAME_KLINGON_STARDATE_MIRRORED_NEMESIS_BLUE 41 ///< klingon/stardate-mirrored/nemesis-blue
#define SERVED_FRAME_KLINGON_STARDATE_MIRRORED_ROMULAN_REPLICA 42 ///< klingon/stardate-mirrored/romulan-replica
#define SERVED_FRAME_KLINGON_STARDATE_MIRRORED_VOYAGER 43 ///< klingon/stardate-mirrored/voyager
#define SERVED_FRAME_KLINGON_STARDATE_MIRRORED_VOYAGER_MONO 44 ///< klingon/stardate-mirrored/voyager-mono
#define SERVED_FRAME_KLINGON_STARDATE_BORG_REPLICA 45 ///< klingon/stardate/borg-replica
#define SERVED_FRAME_KLINGON_STARDATE_CARDASSIAN_REPLICA 46 ///< klingon/stardate/cardassian-replica
#define SERVED_FRAME_KLINGON_STARDATE_CLASSIC 47 ///< klingon/stardate/classic
#define SERVED_FRAME_KLINGON_STARDATE_DEEP_SPACE_NINE 48 ///< klingon/stardate/deep-space-nine
#define SERVED_FRAME_KLINGON_STARDATE_DEFIANT 49 ///< klingon/stardate/defiant
#define SERVED_FRAME_KLINGON_STARDATE_KLINGON 50 ///< klingon/stardate/klingon
#define SERVED_FRAME_KLINGON_STARDATE_LOWER_DECKS 51 ///< klingon/stardate/lower-decks
#define SERVED_FRAME_KLINGON_STARDATE_LOWER_DECKS_MONO 52 ///< klingon/stardate/lower-decks-mono
#define SERVED_FRAME_KLINGON_STARDATE_LOWER_DECKS_PADD 53 ///< klingon/stardate/lower-decks-padd
#define SERVED_FRAME_KLINGON_STARDATE_LOWER_DECKS_PADD_MONO 54 ///< klingon/stardate/lower-decks-padd-mono
#define SERVED_FRAME_KLINGON_STARDATE_MONO 55 ///< klingon/stardate/mono
#define SERVED_FRAME_KLINGON_STARDATE_NEMESIS_BLUE 56 ///< klingon/stardate/nemesis-blue
#define SERVED_FRAME_KLINGON_STARDATE_ROMULAN_REPLICA 57 ///< klingon/stardate/romulan-replica
#define SERVED_FRAME_KLINGON_STARDATE_VOYAGER 58 ///< klingon/stardate/voyager
#define SERVED_FRAME_KLINGON_STARDATE_VOYAGER_MONO 59 ///< klingon/stardate/voyager-mono
#define SERVED_FRAME_KLINGON_TRANSPORTER_BORG_REPLICA 60 ///< klingon/transporter/borg-replica
#define SERVED_FRAME_KLINGON_TRANSPORTER_CARDASSIAN_REPLICA 61 ///< klingon/transporter/cardassian-replica
#define SERVED_FRAME_KLINGON_TRANSPORTER_CLASSIC 62 ///< klingon/transporter/classic
#define SERVED_FRAME_KLINGON_TRANSPORTER_DEEP_SPACE_NINE 63 ///< klingon/transporter/deep-space-nine
#define SERVED_FRAME_KLINGON_TRANSPORTER_DEFIANT 64 ///< klingon/transporter/defiant
#define SERVED_FRAME_KLINGON_TRANSPORTER_KLINGON 65 ///< klingon/transporter/klingon
#define SERVED_FRAME_KLINGON_TRANSPORTER_LOWER_DECKS 66 ///< klingon/transporter/lower-decks
#define SERVED_FRAME_KLINGON_TRANSPORTER_LOWER_DECKS_MONO 67 ///< klingon/transporter/lower-decks-mono
#define SERVED_FRAME_KLINGON_TRANSPORTER_LOWER_DECKS_PADD 68 ///< klingon/transporter/lower-decks-padd
#define SERVED_FRAME_KLINGON_TRANSPORTER_LOWER_DECKS_PADD_MONO 69 ///< klingon/transporter/lower-decks-padd-mono
#define SERVED_FRAME_KLINGON_TRANSPORTER_MONO 70 ///< klingon/transporter/mono
#define SERVED_FRAME_KLINGON_TRANSPORTER_NEMESIS_BLUE 71 ///< klingon/transporter/nemesis-blue
#define SERVED_FRAME_KLINGON_TRANSPORTER_ROMULAN_REPLICA 72 ///< klingon/transporter/romulan-replica
#define SERVED_FRAME_KLINGON_TRANSPORTER_VOYAGER 73 ///< klingon/transporter/voyager
#define SERVED_FRAME_KLINGON_TRANSPORTER_VOYAGER_MONO 74 ///< klingon/transporter/voyager-mono
#define SERVED_FRAME_ROMULAN_ENGINEERING_MIRRORED_BORG_REPLICA 75 ///< romulan/engineering-mirrored/borg-replica
#define SERVED_FRAME_ROMULAN_ENGINEERING_MIRRORED_CARDASSIAN_REPLICA 76 ///< romulan/engineering-mirrored/cardassian-replica
#define SERVED_FRAME_ROMULAN_ENGINEERING_MIRRORED_CLASSIC 77 ///< romulan/engineering-mirrored/classic
#define SERVED_FRAME_ROMULAN_ENGINEERING_MIRRORED_DEEP_SPACE_NINE 78 ///< romulan/engineering-mirrored/deep-space-nine
#define SERVED_FRAME_ROMULAN_ENGINEERING_MIRRORED_DEFIANT 79 ///< romulan/engineering-mirrored/defiant
#define SERVED_FRAME_ROMULAN_ENGINEERING_MIRRORED_KLINGON_REPLICA 80 ///< romulan/engineering-mirrored/klingon-replica
#define SERVED_FRAME_ROMULAN_ENGINEERING_MIRRORED_LOWER_DECKS 81 ///< romulan/engineering-mirrored/lower-decks
#define SERVED_FRAME_ROMULAN_ENGINEERING_MIRRORED_LOWER_DECKS_MONO 82 ///< romulan/engineering-mirrored/lower-decks-mono
#define SERVED_FRAME_ROMULAN_ENGINEERING_MIRRORED_LOWER_DECKS_PADD 83 ///< romulan/engineering-mirrored/lower-decks-padd
#define SERVED_FRAME_ROMULAN_ENGINEERING_MIRRORED_LOWER_DECKS_PADD_MONO 84 ///< romulan/engineering-mirrored/lower-decks-padd-mono
#define SERVED_FRAME_ROMULAN_ENGINEERING_MIRRORED_MONO 85 ///< romulan/engineering-mirrored/mono
#define SERVED_FRAME_ROMULAN_ENGINEERING_MIRRORED_NEMESIS_BLUE 86 ///< romulan/engineering-mirrored/nemesis-blue
#define SERVED_FRAME_ROMULAN_ENGINEERING_MIRRORED_ROMULAN 87 ///< romulan/engineering-mirrored/romulan
#define SERVED_FRAME_ROMULAN_ENGINEERING_MIRRORED_VOYAGER 88 ///< romulan/engineering-mirrored/voyager
#define SERVED_FRAME_ROMULAN_ENGINEERING_MIRRORED_VOYAGER_MONO 89 ///< romulan/engineering-mirrored/voyager-mono
#define SERVED_FRAME_ROMULAN_ENGINEERING_BORG_REPLICA 90 ///< romulan/engineering/borg-replica
#define SERVED_FRAME_ROMULAN_ENGINEERING_CARDASSIAN_REPLICA 91 ///< romulan/engineering/cardassian-replica
#define SERVED_FRAME_ROMULAN_ENGINEERING_CLASSIC 92 ///< romulan/engineering/classic
#define SERVED_FRAME_ROMULAN_ENGINEERING_DEEP_SPACE_NINE 93 ///< romulan/engineering/deep-space-nine
#define SERVED_FRAME_ROMULAN_ENGINEERING_DEFIANT 94 ///< romulan/engineering/defiant
#define SERVED_FRAME_ROMULAN_ENGINEERING_KLINGON_REPLICA 95 ///< romulan/engineering/klingon-replica
#define SERVED_FRAME_ROMULAN_ENGINEERING_LOWER_DECKS 96 ///< romulan/engineering/lower-decks
#define SERVED_FRAME_ROMULAN_ENGINEERING_LOWER_DECKS_MONO 97 ///< romulan/engineering/lower-decks-mono
#define SERVED_FRAME_ROMULAN_ENGINEERING_LOWER_DECKS_PADD 98 ///< romulan/engineering/lower-decks-padd
#define SERVED_FRAME_ROMULAN_ENGINEERING_LOWER_DECKS_PADD_MONO 99 ///< romulan/engineering/lower-decks-padd-mono
#define SERVED_FRAME_ROMULAN_ENGINEERING_MONO 100 ///< romulan/engineering/mono
#define SERVED_FRAME_ROMULAN_ENGINEERING_NEMESIS_BLUE 101 ///< romulan/engineering/nemesis-blue
#define SERVED_FRAME_ROMULAN_ENGINEERING_ROMULAN 102 ///< romulan/engineering/romulan
#define SERVED_FRAME_ROMULAN_ENGINEERING_VOYAGER 103 ///< romulan/engineering/voyager
#define SERVED_FRAME_ROMULAN_ENGINEERING_VOYAGER_MONO 104 ///< romulan/engineering/voyager-mono
#define SERVED_FRAME_ROMULAN_STARDATE_MIRRORED_BORG_REPLICA 105 ///< romulan/stardate-mirrored/borg-replica
#define SERVED_FRAME_ROMULAN_STARDATE_MIRRORED_CARDASSIAN_REPLICA 106 ///< romulan/stardate-mirrored/cardassian-replica
#define SERVED_FRAME_ROMULAN_STARDATE_MIRRORED_CLASSIC 107 ///< romulan/stardate-mirrored/classic
#define SERVED_FRAME_ROMULAN_STARDATE_MIRRORED_DEEP_SPACE_NINE 108 ///< romulan/stardate-mirrored/deep-space-nine
#define SERVED_FRAME_ROMULAN_STARDATE_MIRRORED_DEFIANT 109 ///< romulan/stardate-mirrored/defiant
#define SERVED_FRAME_ROMULAN_STARDATE_MIRRORED_KLINGON_REPLICA 110 ///< romulan/stardate-mirrored/klingon-replica
#define SERVED_FRAME_ROMULAN_STARDATE_MIRRORED_LOWER_DECKS 111 ///< romulan/stardate-mirrored/lower-decks
#define SERVED_FRAME_ROMULAN_STARDATE_MIRRORED_LOWER_DECKS_MONO 112 ///< romulan/stardate-mirrored/lower-decks-mono
#define SERVED_FRAME_ROMULAN_STARDATE_MIRRORED_LOWER_DECKS_PADD 113 ///< romulan/stardate-mirrored/lower-decks-padd
#define SERVED_FRAME_ROMULAN_STARDATE_MIRRORED_LOWER_DECKS_PADD_MONO 114 ///< romulan/stardate-mirrored/lower-decks-padd-mono
#define SERVED_FRAME_ROMULAN_STARDATE_MIRRORED_MONO 115 ///< romulan/stardate-mirrored/mono
#define SERVED_FRAME_ROMULAN_STARDATE_MIRRORED_NEMESIS_BLUE 116 ///< romulan/stardate-mirrored/nemesis-blue
#define SERVED_FRAME_ROMULAN_STARDATE_MIRRORED_ROMULAN 117 ///< romulan/stardate-mirrored/romulan
#define SERVED_FRAME_ROMULAN_STARDATE_MIRRORED_VOYAGER 118 ///< romulan/stardate-mirrored/voyager
#define SERVED_FRAME_ROMULAN_STARDATE_MIRRORED_VOYAGER_MONO 119 ///< romulan/stardate-mirrored/voyager-mono
#define SERVED_FRAME_ROMULAN_STARDATE_BORG_REPLICA 120 ///< romulan/stardate/borg-replica
#define SERVED_FRAME_ROMULAN_STARDATE_CARDASSIAN_REPLICA 121 ///< romulan/stardate/cardassian-replica
#define SERVED_FRAME_ROMULAN_STARDATE_CLASSIC 122 ///< romulan/stardate/classic
#define SERVED_FRAME_ROMULAN_STARDATE_DEEP_SPACE_NINE 123 ///< romulan/stardate/deep-space-nine
#define SERVED_FRAME_ROMULAN_STARDATE_DEFIANT 124 ///< romulan/stardate/defiant
#define SERVED_FRAME_ROMULAN_STARDATE_KLINGON_REPLICA 125 ///< romulan/stardate/klingon-replica
#define SERVED_FRAME_ROMULAN_STARDATE_LOWER_DECKS 126 ///< romulan/stardate/lower-decks
#define SERVED_FRAME_ROMULAN_STARDATE_LOWER_DECKS_MONO 127 ///< romulan/stardate/lower-decks-mono
#define SERVED_FRAME_ROMULAN_STARDATE_LOWER_DECKS_PADD 128 ///< romulan/stardate/lower-decks-padd
#define SERVED_FRAME_ROMULAN_STARDATE_LOWER_DECKS_PADD_MONO 129 ///< romulan/stardate/lower-decks-padd-mono
#define SERVED_FRAME_ROMULAN_STARDATE_MONO 130 ///< romulan/stardate/mono
#define SERVED_FRAME_ROMULAN_STARDATE_NEMESIS_BLUE 131 ///< romulan/stardate/nemesis-blue
#define SERVED_FRAME_ROMULAN_STARDATE_ROMULAN 132 ///< romulan/stardate/romulan
#define SERVED_FRAME_ROMULAN_STARDATE_VOYAGER 133 ///< romulan/stardate/voyager
#define SERVED_FRAME_ROMULAN_STARDATE_VOYAGER_MONO 134 ///< romulan/stardate/voyager-mono
#define SERVED_FRAME_ROMULAN_TRANSPORTER_BORG_REPLICA 135 ///< romulan/transporter/borg-replica
#define SERVED_FRAME_ROMULAN_TRANSPORTER_CARDASSIAN_REPLICA 136 ///< romulan/transporter/cardassian-replica
#define SERVED_FRAME_ROMULAN_TRANSPORTER_CLASSIC 137 ///< romulan/transporter/classic
#define SERVED_FRAME_ROMULAN_TRANSPORTER_DEEP_SPACE_NINE 138 ///< romulan/transporter/deep-space-nine
#define SERVED_FRAME_ROMULAN_TRANSPORTER_DEFIANT 139 ///< romulan/transporter/defiant
#define SERVED_FRAME_ROMULAN_TRANSPORTER_KLINGON_REPLICA 140 ///< romulan/transporter/klingon-replica
#define SERVED_FRAME_ROMULAN_TRANSPORTER_LOWER_DECKS 141 ///< romulan/transporter/lower-decks
#define SERVED_FRAME_ROMULAN_TRANSPORTER_LOWER_DECKS_MONO 142 ///< romulan/transporter/lower-decks-mono
#define SERVED_FRAME_ROMULAN_TRANSPORTER_LOWER_DECKS_PADD 143 ///< romulan/transporter/lower-decks-padd
#define SERVED_FRAME_ROMULAN_TRANSPORTER_LOWER_DECKS_PADD_MONO 144 ///< romulan/transporter/lower-decks-padd-mono
#define SERVED_FRAME_ROMULAN_TRANSPORTER_MONO 145 ///< romulan/transporter/mono
#define SERVED_FRAME_ROMULAN_TRANSPORTER_NEMESIS_BLUE 146 ///< romulan/transporter/nemesis-blue
#define SERVED_FRAME_ROMULAN_TRANSPORTER_ROMULAN 147 ///< romulan/transporter/romulan
#define SERVED_FRAME_ROMULAN_TRANSPORTER_VOYAGER 148 ///< romulan/transporter/voyager
#define SERVED_FRAME_ROMULAN_TRANSPORTER_VOYAGER_MONO 149 ///< romulan/transporter/voyager-mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_BORG_REPLICA 150 ///< starfleet/engineering-mirrored/borg-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_CARDASSIAN_REPLICA 151 ///< starfleet/engineering-mirrored/cardassian-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_CLASSIC 152 ///< starfleet/engineering-mirrored/classic
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_DEEP_SPACE_NINE 153 ///< starfleet/engineering-mirrored/deep-space-nine
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_DEFIANT 154 ///< starfleet/engineering-mirrored/defiant
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_KLINGON_REPLICA 155 ///< starfleet/engineering-mirrored/klingon-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_LOWER_DECKS 156 ///< starfleet/engineering-mirrored/lower-decks
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_LOWER_DECKS_MONO 157 ///< starfleet/engineering-mirrored/lower-decks-mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_LOWER_DECKS_PADD 158 ///< starfleet/engineering-mirrored/lower-decks-padd
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_LOWER_DECKS_PADD_MONO 159 ///< starfleet/engineering-mirrored/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_MONO 160 ///< starfleet/engineering-mirrored/mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_NEMESIS_BLUE 161 ///< starfleet/engineering-mirrored/nemesis-blue
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_ROMULAN_REPLICA 162 ///< starfleet/engineering-mirrored/romulan-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_VOYAGER 163 ///< starfleet/engineering-mirrored/voyager
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_VOYAGER_MONO 164 ///< starfleet/engineering-mirrored/voyager-mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_BORG_REPLICA 165 ///< starfleet/engineering/borg-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_CARDASSIAN_REPLICA 166 ///< starfleet/engineering/cardassian-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_CLASSIC 167 ///< starfleet/engineering/classic
#define SERVED_FRAME_STARFLEET_ENGINEERING_DEEP_SPACE_NINE 168 ///< starfleet/engineering/deep-space-nine
#define SERVED_FRAME_STARFLEET_ENGINEERING_DEFIANT 169 ///< starfleet/engineering/defiant
#define SERVED_FRAME_STARFLEET_ENGINEERING_KLINGON_REPLICA 170 ///< starfleet/engineering/klingon-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_LOWER_DECKS 171 ///< starfleet/engineering/lower-decks
#define SERVED_FRAME_STARFLEET_ENGINEERING_LOWER_DECKS_MONO 172 ///< starfleet/engineering/lower-decks-mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_LOWER_DECKS_PADD 173 ///< starfleet/engineering/lower-decks-padd
#define SERVED_FRAME_STARFLEET_ENGINEERING_LOWER_DECKS_PADD_MONO 174 ///< starfleet/engineering/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_MONO 175 ///< starfleet/engineering/mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_NEMESIS_BLUE 176 ///< starfleet/engineering/nemesis-blue
#define SERVED_FRAME_STARFLEET_ENGINEERING_ROMULAN_REPLICA 177 ///< starfleet/engineering/romulan-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_VOYAGER 178 ///< starfleet/engineering/voyager
#define SERVED_FRAME_STARFLEET_ENGINEERING_VOYAGER_MONO 179 ///< starfleet/engineering/voyager-mono
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_BORG_REPLICA 180 ///< starfleet/stardate-mirrored/borg-replica
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_CARDASSIAN_REPLICA 181 ///< starfleet/stardate-mirrored/cardassian-replica
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_CLASSIC 182 ///< starfleet/stardate-mirrored/classic
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_DEEP_SPACE_NINE 183 ///< starfleet/stardate-mirrored/deep-space-nine
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_DEFIANT 184 ///< starfleet/stardate-mirrored/defiant
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_KLINGON_REPLICA 185 ///< starfleet/stardate-mirrored/klingon-replica
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_LOWER_DECKS 186 ///< starfleet/stardate-mirrored/lower-decks
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_LOWER_DECKS_MONO 187 ///< starfleet/stardate-mirrored/lower-decks-mono
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_LOWER_DECKS_PADD 188 ///< starfleet/stardate-mirrored/lower-decks-padd
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_LOWER_DECKS_PADD_MONO 189 ///< starfleet/stardate-mirrored/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_MONO 190 ///< starfleet/stardate-mirrored/mono
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_NEMESIS_BLUE 191 ///< starfleet/stardate-mirrored/nemesis-blue
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_ROMULAN_REPLICA 192 ///< starfleet/stardate-mirrored/romulan-replica
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_VOYAGER 193 ///< starfleet/stardate-mirrored/voyager
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_VOYAGER_MONO 194 ///< starfleet/stardate-mirrored/voyager-mono
#define SERVED_FRAME_STARFLEET_STARDATE_BORG_REPLICA 195 ///< starfleet/stardate/borg-replica
#define SERVED_FRAME_STARFLEET_STARDATE_CARDASSIAN_REPLICA 196 ///< starfleet/stardate/cardassian-replica
#define SERVED_FRAME_STARFLEET_STARDATE_CLASSIC 197 ///< starfleet/stardate/classic, bundled
#define SERVED_FRAME_STARFLEET_STARDATE_DEEP_SPACE_NINE 198 ///< starfleet/stardate/deep-space-nine
#define SERVED_FRAME_STARFLEET_STARDATE_DEFIANT 199 ///< starfleet/stardate/defiant
#define SERVED_FRAME_STARFLEET_STARDATE_KLINGON_REPLICA 200 ///< starfleet/stardate/klingon-replica
#define SERVED_FRAME_STARFLEET_STARDATE_LOWER_DECKS 201 ///< starfleet/stardate/lower-decks
#define SERVED_FRAME_STARFLEET_STARDATE_LOWER_DECKS_MONO 202 ///< starfleet/stardate/lower-decks-mono
#define SERVED_FRAME_STARFLEET_STARDATE_LOWER_DECKS_PADD 203 ///< starfleet/stardate/lower-decks-padd
#define SERVED_FRAME_STARFLEET_STARDATE_LOWER_DECKS_PADD_MONO 204 ///< starfleet/stardate/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_STARDATE_MONO 205 ///< starfleet/stardate/mono
#define SERVED_FRAME_STARFLEET_STARDATE_NEMESIS_BLUE 206 ///< starfleet/stardate/nemesis-blue
#define SERVED_FRAME_STARFLEET_STARDATE_ROMULAN_REPLICA 207 ///< starfleet/stardate/romulan-replica
#define SERVED_FRAME_STARFLEET_STARDATE_VOYAGER 208 ///< starfleet/stardate/voyager
#define SERVED_FRAME_STARFLEET_STARDATE_VOYAGER_MONO 209 ///< starfleet/stardate/voyager-mono
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_BORG_REPLICA 210 ///< starfleet/tactical-mirrored/borg-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_CARDASSIAN_REPLICA 211 ///< starfleet/tactical-mirrored/cardassian-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_CLASSIC 212 ///< starfleet/tactical-mirrored/classic
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_DEEP_SPACE_NINE 213 ///< starfleet/tactical-mirrored/deep-space-nine
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_DEFIANT 214 ///< starfleet/tactical-mirrored/defiant
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_KLINGON_REPLICA 215 ///< starfleet/tactical-mirrored/klingon-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_LOWER_DECKS 216 ///< starfleet/tactical-mirrored/lower-decks
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_LOWER_DECKS_MONO 217 ///< starfleet/tactical-mirrored/lower-decks-mono
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_LOWER_DECKS_PADD 218 ///< starfleet/tactical-mirrored/lower-decks-padd
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_LOWER_DECKS_PADD_MONO 219 ///< starfleet/tactical-mirrored/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_MONO 220 ///< starfleet/tactical-mirrored/mono
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_NEMESIS_BLUE 221 ///< starfleet/tactical-mirrored/nemesis-blue
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_ROMULAN_REPLICA 222 ///< starfleet/tactical-mirrored/romulan-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_VOYAGER 223 ///< starfleet/tactical-mirrored/voyager
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_VOYAGER_MONO 224 ///< starfleet/tactical-mirrored/voyager-mono
#define SERVED_FRAME_STARFLEET_TACTICAL_BORG_REPLICA 225 ///< starfleet/tactical/borg-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_CARDASSIAN_REPLICA 226 ///< starfleet/tactical/cardassian-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_CLASSIC 227 ///< starfleet/tactical/classic
#define SERVED_FRAME_STARFLEET_TACTICAL_DEEP_SPACE_NINE 228 ///< starfleet/tactical/deep-space-nine
#define SERVED_FRAME_STARFLEET_TACTICAL_DEFIANT 229 ///< starfleet/tactical/defiant
#define SERVED_FRAME_STARFLEET_TACTICAL_KLINGON_REPLICA 230 ///< starfleet/tactical/klingon-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_LOWER_DECKS 231 ///< starfleet/tactical/lower-decks
#define SERVED_FRAME_STARFLEET_TACTICAL_LOWER_DECKS_MONO 232 ///< starfleet/tactical/lower-decks-mono
#define SERVED_FRAME_STARFLEET_TACTICAL_LOWER_DECKS_PADD 233 ///< starfleet/tactical/lower-decks-padd
#define SERVED_FRAME_STARFLEET_TACTICAL_LOWER_DECKS_PADD_MONO 234 ///< starfleet/tactical/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_TACTICAL_MONO 235 ///< starfleet/tactical/mono
#define SERVED_FRAME_STARFLEET_TACTICAL_NEMESIS_BLUE 236 ///< starfleet/tactical/nemesis-blue
#define SERVED_FRAME_STARFLEET_TACTICAL_ROMULAN_REPLICA 237 ///< starfleet/tactical/romulan-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_VOYAGER 238 ///< starfleet/tactical/voyager
#define SERVED_FRAME_STARFLEET_TACTICAL_VOYAGER_MONO 239 ///< starfleet/tactical/voyager-mono
#define SERVED_FRAME_STARFLEET_TRANSPORTER_BORG_REPLICA 240 ///< starfleet/transporter/borg-replica
#define SERVED_FRAME_STARFLEET_TRANSPORTER_CARDASSIAN_REPLICA 241 ///< starfleet/transporter/cardassian-replica
#define SERVED_FRAME_STARFLEET_TRANSPORTER_CLASSIC 242 ///< starfleet/transporter/classic
#define SERVED_FRAME_STARFLEET_TRANSPORTER_DEEP_SPACE_NINE 243 ///< starfleet/transporter/deep-space-nine
#define SERVED_FRAME_STARFLEET_TRANSPORTER_DEFIANT 244 ///< starfleet/transporter/defiant
#define SERVED_FRAME_STARFLEET_TRANSPORTER_KLINGON_REPLICA 245 ///< starfleet/transporter/klingon-replica
#define SERVED_FRAME_STARFLEET_TRANSPORTER_LOWER_DECKS 246 ///< starfleet/transporter/lower-decks
#define SERVED_FRAME_STARFLEET_TRANSPORTER_LOWER_DECKS_MONO 247 ///< starfleet/transporter/lower-decks-mono
#define SERVED_FRAME_STARFLEET_TRANSPORTER_LOWER_DECKS_PADD 248 ///< starfleet/transporter/lower-decks-padd
#define SERVED_FRAME_STARFLEET_TRANSPORTER_LOWER_DECKS_PADD_MONO 249 ///< starfleet/transporter/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_TRANSPORTER_MONO 250 ///< starfleet/transporter/mono
#define SERVED_FRAME_STARFLEET_TRANSPORTER_NEMESIS_BLUE 251 ///< starfleet/transporter/nemesis-blue
#define SERVED_FRAME_STARFLEET_TRANSPORTER_ROMULAN_REPLICA 252 ///< starfleet/transporter/romulan-replica
#define SERVED_FRAME_STARFLEET_TRANSPORTER_VOYAGER 253 ///< starfleet/transporter/voyager
#define SERVED_FRAME_STARFLEET_TRANSPORTER_VOYAGER_MONO 254 ///< starfleet/transporter/voyager-mono

/// how many frames the watch keeps
#define SERVED_FRAME_BUNDLED_COUNT 1

/** Each served frame's hash by id. */
static const uint32_t s_served_frame_hashes[SERVED_FRAME_COUNT] = {
#if defined(PBL_PLATFORM_EMERY)
    0xfd6f0013, ///< 0
    0x76286042, ///< 1
    0x10109db7, ///< 2
    0x16f57081, ///< 3
    0x384210e3, ///< 4
    0x96b25fec, ///< 5
    0xfc366db5, ///< 6
    0x765b40fe, ///< 7
    0xd51ec2e5, ///< 8
    0x27519f6a, ///< 9
    0xa71a1a4d, ///< 10
    0x0220df31, ///< 11
    0x6cb07084, ///< 12
    0x89cad89d, ///< 13
    0xada45767, ///< 14
    0x053701a1, ///< 15
    0x858af9ee, ///< 16
    0x18f6ebb7, ///< 17
    0x3613ed32, ///< 18
    0x07ee381b, ///< 19
    0xb690ffa0, ///< 20
    0xcf54e3b4, ///< 21
    0xc833f134, ///< 22
    0x6ee5937c, ///< 23
    0x013e1474, ///< 24
    0xe219168f, ///< 25
    0x134caa71, ///< 26
    0x58ce3efd, ///< 27
    0xe097b590, ///< 28
    0xc5b53823, ///< 29
    0x77e19e60, ///< 30
    0xf20b6d29, ///< 31
    0x43a8ae82, ///< 32
    0x2fcbdcfe, ///< 33
    0x091cd855, ///< 34
    0xe656230e, ///< 35
    0x111a0f5c, ///< 36
    0xc098f1b4, ///< 37
    0xedf4f673, ///< 38
    0x686e1d9e, ///< 39
    0x1308dfed, ///< 40
    0x68a2cf58, ///< 41
    0x433ae858, ///< 42
    0x4800a380, ///< 43
    0x0f92659d, ///< 44
    0xbb7c22d4, ///< 45
    0x39f12268, ///< 46
    0xdf42e8fc, ///< 47
    0x9bb49a4b, ///< 48
    0x51967e20, ///< 49
    0x1824642a, ///< 50
    0x4ae14fc9, ///< 51
    0x6a3123a0, ///< 52
    0x442ae513, ///< 53
    0x1156f5e7, ///< 54
    0x2d31feb5, ///< 55
    0xc8552ee9, ///< 56
    0xd0160fe4, ///< 57
    0x01c32ae3, ///< 58
    0x461295b8, ///< 59
    0x9cf4ba44, ///< 60
    0xa296207e, ///< 61
    0x1dddd904, ///< 62
    0x860013e4, ///< 63
    0x497ab10c, ///< 64
    0xc33921b0, ///< 65
    0x83b763b9, ///< 66
    0x3c5d5405, ///< 67
    0xf5cc0972, ///< 68
    0xbeaa2171, ///< 69
    0x9fd67ef0, ///< 70
    0x2f9cbcb7, ///< 71
    0xe724a3eb, ///< 72
    0x1a7269e5, ///< 73
    0x1cc39786, ///< 74
    0xc5da85f4, ///< 75
    0x25af0cb6, ///< 76
    0x622e3ea8, ///< 77
    0xcd54e940, ///< 78
    0x895e2378, ///< 79
    0xb5d8c5c6, ///< 80
    0x0de365e0, ///< 81
    0xa4df1ea7, ///< 82
    0x75833929, ///< 83
    0x7a8e86f5, ///< 84
    0x915949c6, ///< 85
    0x3c15cf5f, ///< 86
    0xa692b9e0, ///< 87
    0xb004ef87, ///< 88
    0xfe02ecd6, ///< 89
    0xe98fbfdc, ///< 90
    0x7027eeac, ///< 91
    0xb07df7b7, ///< 92
    0xe1438448, ///< 93
    0x1d2e334f, ///< 94
    0xcc8d13d0, ///< 95
    0x51f8e80b, ///< 96
    0x58cf4f58, ///< 97
    0xc6466d8f, ///< 98
    0x361d45ab, ///< 99
    0x711f6ada, ///< 100
    0xc1d45f8c, ///< 101
    0xcbc123dc, ///< 102
    0xbc6739b5, ///< 103
    0xadec38cc, ///< 104
    0x049d6444, ///< 105
    0x51ad829f, ///< 106
    0xb54e001f, ///< 107
    0x3ac7b724, ///< 108
    0x976fea9b, ///< 109
    0x3b272094, ///< 110
    0x63e584c3, ///< 111
    0xae7c61ae, ///< 112
    0x588b1029, ///< 113
    0xfa1d9e72, ///< 114
    0x7347699c, ///< 115
    0xdd6c811c, ///< 116
    0xec6fa328, ///< 117
    0x1209085d, ///< 118
    0xbd1afe22, ///< 119
    0xae05b90c, ///< 120
    0x679693d8, ///< 121
    0x80cda6df, ///< 122
    0x8e9c9ce1, ///< 123
    0x83c49ea9, ///< 124
    0xa70a0aea, ///< 125
    0x12e4126f, ///< 126
    0x29acafb7, ///< 127
    0xd12d347b, ///< 128
    0xaa9888dd, ///< 129
    0xda9dfc8f, ///< 130
    0xf033d76b, ///< 131
    0x67fb3393, ///< 132
    0x11a628a3, ///< 133
    0x21f62e32, ///< 134
    0xe1795a90, ///< 135
    0xbfb6fdef, ///< 136
    0x48a745a6, ///< 137
    0xc3520ea2, ///< 138
    0xf3535134, ///< 139
    0x0d4d4caa, ///< 140
    0xa0858451, ///< 141
    0xf62ec238, ///< 142
    0xbebda7b5, ///< 143
    0x24c8155a, ///< 144
    0xb1d77da8, ///< 145
    0x9be8d22f, ///< 146
    0x43dce39c, ///< 147
    0x5deee6d8, ///< 148
    0xaafe925d, ///< 149
    0x3746606f, ///< 150
    0xfacb3880, ///< 151
    0xb459e7e2, ///< 152
    0x8196b9c4, ///< 153
    0x0b0efbb0, ///< 154
    0x89a42efe, ///< 155
    0xcf020d67, ///< 156
    0x71c669a0, ///< 157
    0x6424d0ae, ///< 158
    0xfc9883da, ///< 159
    0xe148a4d1, ///< 160
    0x71c0a420, ///< 161
    0xa85c5278, ///< 162
    0x278c71da, ///< 163
    0x15242cc4, ///< 164
    0xc322a082, ///< 165
    0x9904070e, ///< 166
    0x50dbd644, ///< 167
    0x639a8f90, ///< 168
    0xcb59ca7e, ///< 169
    0xc2cf380a, ///< 170
    0x2bc0d367, ///< 171
    0xec36a177, ///< 172
    0x12d8526c, ///< 173
    0xd7864758, ///< 174
    0x83e72677, ///< 175
    0x4bfa0bf8, ///< 176
    0x90a513b5, ///< 177
    0xcf9e54a9, ///< 178
    0x852fe321, ///< 179
    0x0394022d, ///< 180
    0x38bbe783, ///< 181
    0x4ddc892f, ///< 182
    0x38a111b2, ///< 183
    0xec44bf7f, ///< 184
    0x87ce4087, ///< 185
    0x3e9ae23b, ///< 186
    0xbb76ffbf, ///< 187
    0x6c8a7a5e, ///< 188
    0x137929e4, ///< 189
    0x1fc53db7, ///< 190
    0xf85161ed, ///< 191
    0x3b30e91d, ///< 192
    0x5a72b252, ///< 193
    0x7c102c58, ///< 194
    0x5124f98e, ///< 195
    0x9abcb40c, ///< 196
    0x00000000, ///< 197
    0xce9dd493, ///< 198
    0xf7103ff5, ///< 199
    0x70dfd5b6, ///< 200
    0x10e50846, ///< 201
    0x1513a3e8, ///< 202
    0x3f724704, ///< 203
    0xd67dbe56, ///< 204
    0x6423886d, ///< 205
    0x6e2e9943, ///< 206
    0x4891007b, ///< 207
    0x17b2a401, ///< 208
    0xec4b8427, ///< 209
    0xf8c59d32, ///< 210
    0xf211efa4, ///< 211
    0x44b995a8, ///< 212
    0x8f31621c, ///< 213
    0xe119b661, ///< 214
    0x25fd0523, ///< 215
    0x66bc0657, ///< 216
    0x08a3b1ae, ///< 217
    0x1ab55556, ///< 218
    0x114c1c9a, ///< 219
    0x3c7a53f0, ///< 220
    0x8a6baa58, ///< 221
    0x2c3d52fd, ///< 222
    0x892064d6, ///< 223
    0xca27ad38, ///< 224
    0x105f6b41, ///< 225
    0xe67259cd, ///< 226
    0xc7c77fac, ///< 227
    0x5d850ad7, ///< 228
    0x5d0f56dd, ///< 229
    0x88dd3b57, ///< 230
    0x6611916c, ///< 231
    0x780a2c02, ///< 232
    0x48680371, ///< 233
    0x41e5ad0b, ///< 234
    0xbaac9709, ///< 235
    0xaceefb22, ///< 236
    0x62c7f11f, ///< 237
    0xd92d254e, ///< 238
    0xcec4797d, ///< 239
    0x54137119, ///< 240
    0xa07b5d71, ///< 241
    0x97ff611c, ///< 242
    0xee62eca4, ///< 243
    0xdf66fe50, ///< 244
    0x67867143, ///< 245
    0x05473e51, ///< 246
    0xd420d6f6, ///< 247
    0xbe1d91ae, ///< 248
    0x1a3ecab8, ///< 249
    0x1e0d42b3, ///< 250
    0x63d5e137, ///< 251
    0xaa404a30, ///< 252
    0x98724aea, ///< 253
    0x9c5f10f9, ///< 254
#endif
};

/** The frames the watch keeps, with their resources. */
static const BundledFrame s_bundled_frames[SERVED_FRAME_BUNDLED_COUNT] = {
    {197, RESOURCE_ID_IMAGE_BG_CLASSIC}, ///< starfleet/stardate/classic
};
