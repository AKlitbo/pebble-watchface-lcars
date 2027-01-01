/**
 * @file persist_keys.h
 * @brief Every persist key this face uses, in one place.
 *
 * Each key is pinned to an explicit number and must never change or be reused once shipped: a
 * watch in the field holds its data under that exact number. Keeping them all here (rather than
 * scattered as literals) is what stops a new one from silently colliding with an existing one.
 *
 * The range is split by convention: settings blobs sit in a low band, store snapshots in a high
 * one, so the two groups grow toward each other with plenty of room between. The framework's stores
 * don't know their own key, the face hands it to each one through its config.
 *
 * @ingroup watchface-lcars
 */
#pragma once

// --- settings blobs (low band, owned by settings_schema.c) ---
#define LCARS_SETTINGS_KEY 5
#define LCARS_GOALS_KEY    6 // the daily goals, the goal buzz, and the HRV settings, chained on after key 5
#define LCARS_ROLES_KEY    8 // the Night and Quiet Time setups and when night comes, chained on after key 6

// --- the face's own small values ---
#define LCARS_ANIM_LAST_KEY 7 // when the last wake burst played, for How Often

// --- store snapshots (high band, handed to each store's init) ---
// 249 holds the framework's own copy of the weather source choice
#define CRYPTO_STORE_KEY   248
#define HRV_STORE_KEY      250
#define CALENDAR_STORE_KEY 251
#define HEALTH_STORE_KEY   252
#define LOCATION_STORE_KEY 253
#define STOCK_STORE_KEY    254
#define WEATHER_STORE_KEY  255

// --- the frame cache (its own band, well above both) ---
// a watch updated from 1.21.0 can still hold up to six downloaded frames here, the table of slots under
// the index key and each slot's 32 chunks of 256 bytes from the chunk base on, 1024 to 1215. launch
// deletes them, and the keys stay out of use so nothing else lands on a leftover
#define FRAME_CACHE_INDEX_KEY   1000
#define FRAME_CACHE_CHUNK_BASE  1024
#define FRAME_CACHE_SLOTS       6
#define FRAME_CACHE_SLOT_CHUNKS 32

// a stray edit that lets the two bands meet breaks the build instead of a watch in the field
_Static_assert(LCARS_SETTINGS_KEY < CRYPTO_STORE_KEY, "settings keys must stay below the store keys");
_Static_assert(LCARS_GOALS_KEY < CRYPTO_STORE_KEY, "settings keys must stay below the store keys");
_Static_assert(LCARS_ROLES_KEY < CRYPTO_STORE_KEY, "settings keys must stay below the store keys");
_Static_assert(WEATHER_STORE_KEY < FRAME_CACHE_INDEX_KEY && FRAME_CACHE_INDEX_KEY < FRAME_CACHE_CHUNK_BASE,
               "the frame cache keys must stay above the store keys and below its chunks");
