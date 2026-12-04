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
#define SERVED_FRAME_COUNT 180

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
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_BORG_REPLICA 75 ///< starfleet/engineering-mirrored/borg-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_CARDASSIAN_REPLICA 76 ///< starfleet/engineering-mirrored/cardassian-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_CLASSIC 77 ///< starfleet/engineering-mirrored/classic
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_DEEP_SPACE_NINE 78 ///< starfleet/engineering-mirrored/deep-space-nine
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_DEFIANT 79 ///< starfleet/engineering-mirrored/defiant
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_KLINGON_REPLICA 80 ///< starfleet/engineering-mirrored/klingon-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_LOWER_DECKS 81 ///< starfleet/engineering-mirrored/lower-decks
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_LOWER_DECKS_MONO 82 ///< starfleet/engineering-mirrored/lower-decks-mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_LOWER_DECKS_PADD 83 ///< starfleet/engineering-mirrored/lower-decks-padd
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_LOWER_DECKS_PADD_MONO 84 ///< starfleet/engineering-mirrored/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_MONO 85 ///< starfleet/engineering-mirrored/mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_NEMESIS_BLUE 86 ///< starfleet/engineering-mirrored/nemesis-blue
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_ROMULAN_REPLICA 87 ///< starfleet/engineering-mirrored/romulan-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_VOYAGER 88 ///< starfleet/engineering-mirrored/voyager
#define SERVED_FRAME_STARFLEET_ENGINEERING_MIRRORED_VOYAGER_MONO 89 ///< starfleet/engineering-mirrored/voyager-mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_BORG_REPLICA 90 ///< starfleet/engineering/borg-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_CARDASSIAN_REPLICA 91 ///< starfleet/engineering/cardassian-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_CLASSIC 92 ///< starfleet/engineering/classic
#define SERVED_FRAME_STARFLEET_ENGINEERING_DEEP_SPACE_NINE 93 ///< starfleet/engineering/deep-space-nine
#define SERVED_FRAME_STARFLEET_ENGINEERING_DEFIANT 94 ///< starfleet/engineering/defiant
#define SERVED_FRAME_STARFLEET_ENGINEERING_KLINGON_REPLICA 95 ///< starfleet/engineering/klingon-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_LOWER_DECKS 96 ///< starfleet/engineering/lower-decks
#define SERVED_FRAME_STARFLEET_ENGINEERING_LOWER_DECKS_MONO 97 ///< starfleet/engineering/lower-decks-mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_LOWER_DECKS_PADD 98 ///< starfleet/engineering/lower-decks-padd
#define SERVED_FRAME_STARFLEET_ENGINEERING_LOWER_DECKS_PADD_MONO 99 ///< starfleet/engineering/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_MONO 100 ///< starfleet/engineering/mono
#define SERVED_FRAME_STARFLEET_ENGINEERING_NEMESIS_BLUE 101 ///< starfleet/engineering/nemesis-blue
#define SERVED_FRAME_STARFLEET_ENGINEERING_ROMULAN_REPLICA 102 ///< starfleet/engineering/romulan-replica
#define SERVED_FRAME_STARFLEET_ENGINEERING_VOYAGER 103 ///< starfleet/engineering/voyager
#define SERVED_FRAME_STARFLEET_ENGINEERING_VOYAGER_MONO 104 ///< starfleet/engineering/voyager-mono
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_BORG_REPLICA 105 ///< starfleet/stardate-mirrored/borg-replica
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_CARDASSIAN_REPLICA 106 ///< starfleet/stardate-mirrored/cardassian-replica
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_CLASSIC 107 ///< starfleet/stardate-mirrored/classic
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_DEEP_SPACE_NINE 108 ///< starfleet/stardate-mirrored/deep-space-nine
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_DEFIANT 109 ///< starfleet/stardate-mirrored/defiant
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_KLINGON_REPLICA 110 ///< starfleet/stardate-mirrored/klingon-replica
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_LOWER_DECKS 111 ///< starfleet/stardate-mirrored/lower-decks
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_LOWER_DECKS_MONO 112 ///< starfleet/stardate-mirrored/lower-decks-mono
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_LOWER_DECKS_PADD 113 ///< starfleet/stardate-mirrored/lower-decks-padd
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_LOWER_DECKS_PADD_MONO 114 ///< starfleet/stardate-mirrored/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_MONO 115 ///< starfleet/stardate-mirrored/mono
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_NEMESIS_BLUE 116 ///< starfleet/stardate-mirrored/nemesis-blue
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_ROMULAN_REPLICA 117 ///< starfleet/stardate-mirrored/romulan-replica
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_VOYAGER 118 ///< starfleet/stardate-mirrored/voyager
#define SERVED_FRAME_STARFLEET_STARDATE_MIRRORED_VOYAGER_MONO 119 ///< starfleet/stardate-mirrored/voyager-mono
#define SERVED_FRAME_STARFLEET_STARDATE_BORG_REPLICA 120 ///< starfleet/stardate/borg-replica
#define SERVED_FRAME_STARFLEET_STARDATE_CARDASSIAN_REPLICA 121 ///< starfleet/stardate/cardassian-replica
#define SERVED_FRAME_STARFLEET_STARDATE_CLASSIC 122 ///< starfleet/stardate/classic, bundled
#define SERVED_FRAME_STARFLEET_STARDATE_DEEP_SPACE_NINE 123 ///< starfleet/stardate/deep-space-nine
#define SERVED_FRAME_STARFLEET_STARDATE_DEFIANT 124 ///< starfleet/stardate/defiant
#define SERVED_FRAME_STARFLEET_STARDATE_KLINGON_REPLICA 125 ///< starfleet/stardate/klingon-replica
#define SERVED_FRAME_STARFLEET_STARDATE_LOWER_DECKS 126 ///< starfleet/stardate/lower-decks
#define SERVED_FRAME_STARFLEET_STARDATE_LOWER_DECKS_MONO 127 ///< starfleet/stardate/lower-decks-mono
#define SERVED_FRAME_STARFLEET_STARDATE_LOWER_DECKS_PADD 128 ///< starfleet/stardate/lower-decks-padd
#define SERVED_FRAME_STARFLEET_STARDATE_LOWER_DECKS_PADD_MONO 129 ///< starfleet/stardate/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_STARDATE_MONO 130 ///< starfleet/stardate/mono
#define SERVED_FRAME_STARFLEET_STARDATE_NEMESIS_BLUE 131 ///< starfleet/stardate/nemesis-blue
#define SERVED_FRAME_STARFLEET_STARDATE_ROMULAN_REPLICA 132 ///< starfleet/stardate/romulan-replica
#define SERVED_FRAME_STARFLEET_STARDATE_VOYAGER 133 ///< starfleet/stardate/voyager
#define SERVED_FRAME_STARFLEET_STARDATE_VOYAGER_MONO 134 ///< starfleet/stardate/voyager-mono
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_BORG_REPLICA 135 ///< starfleet/tactical-mirrored/borg-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_CARDASSIAN_REPLICA 136 ///< starfleet/tactical-mirrored/cardassian-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_CLASSIC 137 ///< starfleet/tactical-mirrored/classic
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_DEEP_SPACE_NINE 138 ///< starfleet/tactical-mirrored/deep-space-nine
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_DEFIANT 139 ///< starfleet/tactical-mirrored/defiant
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_KLINGON_REPLICA 140 ///< starfleet/tactical-mirrored/klingon-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_LOWER_DECKS 141 ///< starfleet/tactical-mirrored/lower-decks
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_LOWER_DECKS_MONO 142 ///< starfleet/tactical-mirrored/lower-decks-mono
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_LOWER_DECKS_PADD 143 ///< starfleet/tactical-mirrored/lower-decks-padd
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_LOWER_DECKS_PADD_MONO 144 ///< starfleet/tactical-mirrored/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_MONO 145 ///< starfleet/tactical-mirrored/mono
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_NEMESIS_BLUE 146 ///< starfleet/tactical-mirrored/nemesis-blue
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_ROMULAN_REPLICA 147 ///< starfleet/tactical-mirrored/romulan-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_VOYAGER 148 ///< starfleet/tactical-mirrored/voyager
#define SERVED_FRAME_STARFLEET_TACTICAL_MIRRORED_VOYAGER_MONO 149 ///< starfleet/tactical-mirrored/voyager-mono
#define SERVED_FRAME_STARFLEET_TACTICAL_BORG_REPLICA 150 ///< starfleet/tactical/borg-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_CARDASSIAN_REPLICA 151 ///< starfleet/tactical/cardassian-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_CLASSIC 152 ///< starfleet/tactical/classic
#define SERVED_FRAME_STARFLEET_TACTICAL_DEEP_SPACE_NINE 153 ///< starfleet/tactical/deep-space-nine
#define SERVED_FRAME_STARFLEET_TACTICAL_DEFIANT 154 ///< starfleet/tactical/defiant
#define SERVED_FRAME_STARFLEET_TACTICAL_KLINGON_REPLICA 155 ///< starfleet/tactical/klingon-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_LOWER_DECKS 156 ///< starfleet/tactical/lower-decks
#define SERVED_FRAME_STARFLEET_TACTICAL_LOWER_DECKS_MONO 157 ///< starfleet/tactical/lower-decks-mono
#define SERVED_FRAME_STARFLEET_TACTICAL_LOWER_DECKS_PADD 158 ///< starfleet/tactical/lower-decks-padd
#define SERVED_FRAME_STARFLEET_TACTICAL_LOWER_DECKS_PADD_MONO 159 ///< starfleet/tactical/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_TACTICAL_MONO 160 ///< starfleet/tactical/mono
#define SERVED_FRAME_STARFLEET_TACTICAL_NEMESIS_BLUE 161 ///< starfleet/tactical/nemesis-blue
#define SERVED_FRAME_STARFLEET_TACTICAL_ROMULAN_REPLICA 162 ///< starfleet/tactical/romulan-replica
#define SERVED_FRAME_STARFLEET_TACTICAL_VOYAGER 163 ///< starfleet/tactical/voyager
#define SERVED_FRAME_STARFLEET_TACTICAL_VOYAGER_MONO 164 ///< starfleet/tactical/voyager-mono
#define SERVED_FRAME_STARFLEET_TRANSPORTER_BORG_REPLICA 165 ///< starfleet/transporter/borg-replica
#define SERVED_FRAME_STARFLEET_TRANSPORTER_CARDASSIAN_REPLICA 166 ///< starfleet/transporter/cardassian-replica
#define SERVED_FRAME_STARFLEET_TRANSPORTER_CLASSIC 167 ///< starfleet/transporter/classic
#define SERVED_FRAME_STARFLEET_TRANSPORTER_DEEP_SPACE_NINE 168 ///< starfleet/transporter/deep-space-nine
#define SERVED_FRAME_STARFLEET_TRANSPORTER_DEFIANT 169 ///< starfleet/transporter/defiant
#define SERVED_FRAME_STARFLEET_TRANSPORTER_KLINGON_REPLICA 170 ///< starfleet/transporter/klingon-replica
#define SERVED_FRAME_STARFLEET_TRANSPORTER_LOWER_DECKS 171 ///< starfleet/transporter/lower-decks
#define SERVED_FRAME_STARFLEET_TRANSPORTER_LOWER_DECKS_MONO 172 ///< starfleet/transporter/lower-decks-mono
#define SERVED_FRAME_STARFLEET_TRANSPORTER_LOWER_DECKS_PADD 173 ///< starfleet/transporter/lower-decks-padd
#define SERVED_FRAME_STARFLEET_TRANSPORTER_LOWER_DECKS_PADD_MONO 174 ///< starfleet/transporter/lower-decks-padd-mono
#define SERVED_FRAME_STARFLEET_TRANSPORTER_MONO 175 ///< starfleet/transporter/mono
#define SERVED_FRAME_STARFLEET_TRANSPORTER_NEMESIS_BLUE 176 ///< starfleet/transporter/nemesis-blue
#define SERVED_FRAME_STARFLEET_TRANSPORTER_ROMULAN_REPLICA 177 ///< starfleet/transporter/romulan-replica
#define SERVED_FRAME_STARFLEET_TRANSPORTER_VOYAGER 178 ///< starfleet/transporter/voyager
#define SERVED_FRAME_STARFLEET_TRANSPORTER_VOYAGER_MONO 179 ///< starfleet/transporter/voyager-mono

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
    0x4ceb8962, ///< 30
    0x15326be1, ///< 31
    0x17872b2a, ///< 32
    0x39110472, ///< 33
    0xa1f3ab7a, ///< 34
    0xf37c83f6, ///< 35
    0xae6cf361, ///< 36
    0xda5bbeb0, ///< 37
    0x356502ba, ///< 38
    0x59143151, ///< 39
    0x5527752e, ///< 40
    0xd48c4dd9, ///< 41
    0x9a0e27d2, ///< 42
    0x8da7fe38, ///< 43
    0xe7608712, ///< 44
    0x5abda67f, ///< 45
    0xa798305c, ///< 46
    0x850452fd, ///< 47
    0x0a5bb4dc, ///< 48
    0x56f78162, ///< 49
    0xfd6477a4, ///< 50
    0x2cf6aac6, ///< 51
    0xfc1064f4, ///< 52
    0x7b07f2e0, ///< 53
    0x2d25aa46, ///< 54
    0xc08b2aba, ///< 55
    0xc5e74074, ///< 56
    0x981f493c, ///< 57
    0x38936d1c, ///< 58
    0xdc76a44a, ///< 59
    0x63c4c83f, ///< 60
    0x72bc4627, ///< 61
    0x6659bad7, ///< 62
    0x832cd6bf, ///< 63
    0x40e106ee, ///< 64
    0x2bee5ba0, ///< 65
    0xb961c9de, ///< 66
    0xfb49c665, ///< 67
    0x0ae8c2a6, ///< 68
    0x2e8799a5, ///< 69
    0x434ff6eb, ///< 70
    0x5e2ad617, ///< 71
    0x6c657f67, ///< 72
    0x9fc6018d, ///< 73
    0x32dff1d8, ///< 74
    0x3746606f, ///< 75
    0xfacb3880, ///< 76
    0xb459e7e2, ///< 77
    0x8196b9c4, ///< 78
    0x0b0efbb0, ///< 79
    0x89a42efe, ///< 80
    0xcf020d67, ///< 81
    0x71c669a0, ///< 82
    0x6424d0ae, ///< 83
    0xfc9883da, ///< 84
    0xe148a4d1, ///< 85
    0x71c0a420, ///< 86
    0xa85c5278, ///< 87
    0x278c71da, ///< 88
    0x15242cc4, ///< 89
    0xc322a082, ///< 90
    0x9904070e, ///< 91
    0x50dbd644, ///< 92
    0x639a8f90, ///< 93
    0xcb59ca7e, ///< 94
    0xc2cf380a, ///< 95
    0x2bc0d367, ///< 96
    0xec36a177, ///< 97
    0x12d8526c, ///< 98
    0xd7864758, ///< 99
    0x83e72677, ///< 100
    0x4bfa0bf8, ///< 101
    0x90a513b5, ///< 102
    0xcf9e54a9, ///< 103
    0x852fe321, ///< 104
    0x0394022d, ///< 105
    0x38bbe783, ///< 106
    0x4ddc892f, ///< 107
    0x38a111b2, ///< 108
    0xec44bf7f, ///< 109
    0x87ce4087, ///< 110
    0x3e9ae23b, ///< 111
    0xbb76ffbf, ///< 112
    0x6c8a7a5e, ///< 113
    0x137929e4, ///< 114
    0x1fc53db7, ///< 115
    0xf85161ed, ///< 116
    0x3b30e91d, ///< 117
    0x5a72b252, ///< 118
    0x7c102c58, ///< 119
    0x5124f98e, ///< 120
    0x9abcb40c, ///< 121
    0x00000000, ///< 122
    0xce9dd493, ///< 123
    0xf7103ff5, ///< 124
    0x70dfd5b6, ///< 125
    0x10e50846, ///< 126
    0x1513a3e8, ///< 127
    0x3f724704, ///< 128
    0xd67dbe56, ///< 129
    0x6423886d, ///< 130
    0x6e2e9943, ///< 131
    0x4891007b, ///< 132
    0x17b2a401, ///< 133
    0xec4b8427, ///< 134
    0xf8c59d32, ///< 135
    0xf211efa4, ///< 136
    0x44b995a8, ///< 137
    0x8f31621c, ///< 138
    0xe119b661, ///< 139
    0x25fd0523, ///< 140
    0x66bc0657, ///< 141
    0x08a3b1ae, ///< 142
    0x1ab55556, ///< 143
    0x114c1c9a, ///< 144
    0x3c7a53f0, ///< 145
    0x8a6baa58, ///< 146
    0x2c3d52fd, ///< 147
    0x892064d6, ///< 148
    0xca27ad38, ///< 149
    0x105f6b41, ///< 150
    0xe67259cd, ///< 151
    0xc7c77fac, ///< 152
    0x5d850ad7, ///< 153
    0x5d0f56dd, ///< 154
    0x88dd3b57, ///< 155
    0x6611916c, ///< 156
    0x780a2c02, ///< 157
    0x48680371, ///< 158
    0x41e5ad0b, ///< 159
    0xbaac9709, ///< 160
    0xaceefb22, ///< 161
    0x62c7f11f, ///< 162
    0xd92d254e, ///< 163
    0xcec4797d, ///< 164
    0x54137119, ///< 165
    0xa07b5d71, ///< 166
    0x97ff611c, ///< 167
    0xee62eca4, ///< 168
    0xdf66fe50, ///< 169
    0x67867143, ///< 170
    0x05473e51, ///< 171
    0xd420d6f6, ///< 172
    0xbe1d91ae, ///< 173
    0x1a3ecab8, ///< 174
    0x1e0d42b3, ///< 175
    0x63d5e137, ///< 176
    0xaa404a30, ///< 177
    0x98724aea, ///< 178
    0x9c5f10f9, ///< 179
#endif
};

/** The frames the watch keeps, with their resources. */
static const BundledFrame s_bundled_frames[SERVED_FRAME_BUNDLED_COUNT] = {
    {122, RESOURCE_ID_IMAGE_BG_CLASSIC}, ///< starfleet/stardate/classic
};
