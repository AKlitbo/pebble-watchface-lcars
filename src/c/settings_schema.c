/**
 * @file settings_schema.c
 * @brief The face's settings schema, the struct its settings are saved in and read back from.
 *
 * Key 5 and the 21-byte v1 size never change, since changing either makes every watch
 * already running the face lose its settings. The daily goals sit in a second struct on key 6,
 * chained on after it, and the Night and Quiet Time setups in a third on key 8, chained after that.
 *
 * @ingroup watchface-lcars
 */
#include "settings_schema.h"
#include "ops/ops.h"
#include "system/settings/settings_catalog.h"
#include "system/settings/setting_values.h"
#include "clock/nightsched.h"
#include "clock/zone_setting.h"
#include "health/goals.h"
#include "health/hrv_log.h"
#include "layout/layout_string.h"
#include "motion/raise_look.h"
#include "units/wind.h"
#include "persist_keys.h"

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#define LCARS_SETTINGS_VERSION 13
// smallest versioned blob accepted. fields are append-only so this never changes
#define LCARS_SETTINGS_V1_SIZE 21

/**
 * @addtogroup watchface-lcars
 * @{
 */

/**
 * @brief lcars's persisted settings.
 *
 * The byte layout is frozen: it shipped as a flat blob (version byte, then
 * each field in this order), so members may be renamed but never reordered,
 * retyped, or inserted. Only appended. The static asserts below guard it.
 */
typedef struct LcarsSettings
{
    uint8_t version;
    uint8_t temperature_unit;
    char    date_format[16];
    uint8_t theme;
    uint8_t steps_mode;
    uint8_t time_format;
    bool    bluetooth_icon;
    uint8_t vibe_connect;
    uint8_t vibe_disconnect;          // nothing reads this. the layout only ever appends, so it keeps its byte
    bool    quiet_time_icon;
    uint8_t hourly_vibe;              // nothing reads this either
    uint8_t slot_lt;
    uint8_t slot_lb;
    uint8_t slot_rt;
    uint8_t slot_rb;
    char    time_zone_offset_1[32]; // "offset,City, Region, CC" as Clay's location search sends it
    // --- added in v7 ---
    // nothing reads these five. the layout only ever appends, so they keep their bytes
    uint8_t theme_mode;
    bool    use_night_theme;
    uint8_t night_theme;
    bool    use_quiet_theme;
    uint8_t quiet_theme;
    // --- added in v8 ---
    uint8_t layout;              // the Layout pick: a LcarsLayout times two, plus one for its mirrored frame
    char    slots_tactical[48];  // Tactical's twelve picks as "84,20,20,20,...", in cell order
    uint8_t bar_labels;          // a LcarsSide, which end of each bar its word sits at
    char    slots_engineering[24];    // Engineering's six picks as "23,20,0,1,9,10", top to bottom
    // --- added in v9 ---
    char    slots_transporter[32];    // Transporter's eight picks as "23,20,0,1,...", in cell order
    uint8_t gauge_left;               // the OpsId Transporter's left rail gauge shows
    uint8_t gauge_right;              // the OpsId its right rail gauge shows
    uint8_t engineering_core;         // the OpsId Engineering's power core shows
    bool    mirror_stardate;          // the Stardate layout runs its rail down the right
    bool    mirror_tactical;          // Tactical does
    bool    mirror_engineering;       // Engineering does
    // --- added in v10 ---
    char    slots_klingon_transporter[24];        // Klingon Transporter's six picks as "23,20,9,0,1,10", in cell order
    uint8_t wind_unit;                // a WindUnit, which the phone sets to the plugin's own while it is the source
    // --- added in v11 ---
    bool    anim_on;                  // the Animations switch, which turns every animation off at once
    bool    anim_red_alert;           // the frame flashes red when the phone drops
    bool    anim_panel_blink;         // a panel's bar blinks when its reading changes
    uint8_t anim_trigger;             // an AnimTrigger, what plays the bars and charts
    uint8_t anim_often;               // an AnimOften, the shortest gap between two of those
    bool    anim_bars;                // the bars and gauges fill in
    bool    anim_charts;              // the hourly charts grow
    bool    anim_low_battery;         // every animation sits out at 20% or under, off the charger
    bool    anim_beam;                // the clock beams in with the bars and charts
    uint8_t anim_minute;              // an AnimMinute, what the digits that just changed do
    // --- added in v12 ---
    uint8_t anim_raise_delay;         // how long Raise to Look waits, an index into anim.c's holds
    // --- added in v13 ---
    bool    clock_mesh;               // the mesh or grid shows behind a Klingon or Romulan clock
} LcarsSettings;

_Static_assert(sizeof(LcarsSettings) == 216, "lcars blob size is frozen at 216 bytes (v13)");
_Static_assert(sizeof(((LcarsSettings *)0)->slots_klingon_transporter) >= 6 * 3 + 5 + 1,
               "slots_klingon_transporter has to hold six three-digit picks");
_Static_assert(sizeof(((LcarsSettings *)0)->slots_transporter) >= 8 * 3 + 7 + 1,
               "slots_transporter has to hold eight three-digit picks");
_Static_assert(sizeof(((LcarsSettings *)0)->slots_engineering) >= 6 * 3 + 5 + 1,
               "slots_engineering has to hold six three-digit picks");

// twelve picks of up to three digits with commas between, and the end of the string, so the list
// keeps every cell once the catalogue passes a hundred readouts
_Static_assert(OPS_COUNT <= 1000, "a Tactical pick has to fit three digits");
// the four Stardate picks, the gauges, and the core are each saved in one byte, and their choice count is
// a byte too, where 256 would read as 0 and send every saved pick back to its default
_Static_assert(OPS_COUNT <= 255, "a pick's choice count has to fit the byte it is kept in");
_Static_assert(sizeof(((LcarsSettings *)0)->slots_tactical) >= 12 * 3 + 11 + 1,
               "slots_tactical has to hold twelve three-digit picks");
_Static_assert(offsetof(LcarsSettings, bluetooth_icon) == LCARS_SETTINGS_V1_SIZE,
               "lcars v1 floor is frozen; the v2 fields must stay appended after it");

static LcarsSettings s_settings;

// this face's own settings all carry SETTING_COUNT for an id. the library defaults, cleans, and saves
// them like any other and leaves them out of its typed reads, so the accessors below reach into the
// struct for them

/**
 * @brief A choice of this face's own.
 *
 * @param key Its message key, without the MESSAGE_KEY_.
 * @param blob The struct it is saved in.
 * @param member The struct's member.
 * @param count How many values it may hold.
 * @param initial What it starts on.
 */
#define FACE_ENUM(key, blob, member, count, initial)                               \
    {.id = SETTING_COUNT, .message_key = &MESSAGE_KEY_##key, .type = SETTING_ENUM_U8, \
     .offset = offsetof(blob, member), .enum_count = (count), .default_num = (initial)}

/** @brief A switch of this face's own, the same way. */
#define FACE_BOOL(key, blob, member, initial)                                   \
    {.id = SETTING_COUNT, .message_key = &MESSAGE_KEY_##key, .type = SETTING_BOOL, \
     .offset = offsetof(blob, member), .default_num = (initial)}

/** @brief Some text of this face's own, the same way, which its member's size cuts it to. */
#define FACE_TEXT(key, blob, member, initial)                                      \
    {.id = SETTING_COUNT, .message_key = &MESSAGE_KEY_##key, .type = SETTING_CSTRING, \
     .offset = offsetof(blob, member), .size = sizeof(((blob *)0)->member), .default_str = (initial)}

// Tactical's picks on a fresh install: the clock across the top, the Sensors Block beside the heart
// rate and steps in the middle, as the Stardate layout starts, and the date across the bottom
#define TACTICAL_SLOTS_DEFAULT "84,20,20,20,23,20,0,1,85,20,20,20"

// Engineering's picks on a fresh install: the Sensors Block over two rows, then the heart rate, the steps,
// and the dawn and dusk times
#define ENGINEERING_SLOTS_DEFAULT "23,20,0,1,9,10"

// Transporter's picks on a fresh install: the Sensors Block beside the heart rate and steps, as the
// Stardate layout starts, over the hourly forecast, which needs the same weather source as the block
#define TRANSPORTER_SLOTS_DEFAULT "23,20,0,1,52,20,20,20"

// Klingon Transporter's picks on a fresh install: the Sensors Block down the left over the dawn time,
// and the heart rate, the steps, and the dusk time down the right
#define KLINGON_TRANSPORTER_SLOTS_DEFAULT "23,20,9,0,1,10"

// lcars subscribes to the known settings it keeps, in its frozen struct order. every KNOWN_ entry takes
// its default from the settings page, so the date opens on the numeric stardate-style "%Y.%m%d"
// the hourly and disconnect buzzes are left out, since the watch's own vibration settings have both
// with no entry here settings_u8 reads each as VIBE_NONE, so a value still sitting in the blob never buzzes
static const SettingField s_fields[] = {
    KNOWN_TEMPERATURE_UNIT(offsetof(LcarsSettings, temperature_unit)),
    KNOWN_DATE_FORMAT(LcarsSettings, date_format),
    KNOWN_THEME(offsetof(LcarsSettings, theme), LCARS_THEME_COUNT),
    KNOWN_STEPS_MODE(offsetof(LcarsSettings, steps_mode)),
    KNOWN_TIME_FORMAT(offsetof(LcarsSettings, time_format)),
    KNOWN_BLUETOOTH_ICON(offsetof(LcarsSettings, bluetooth_icon)),
    KNOWN_BLUETOOTH_VIBE_CONNECT(offsetof(LcarsSettings, vibe_connect)),
    KNOWN_QUIET_TIME_ICON(offsetof(LcarsSettings, quiet_time_icon)),

    // --- this face's own ---
    // an untouched face shows the weather block filling the left column with the
    // heart rate over the step count on the right. picking these defaults means
    // someone upgrading keeps the watch they are already looking at
    FACE_ENUM(APPEARANCE_SLOT_LEFT_TOP, LcarsSettings, slot_lt, OPS_COUNT, OPS_SENSORS),
    FACE_ENUM(APPEARANCE_SLOT_LEFT_BOTTOM, LcarsSettings, slot_lb, OPS_COUNT, OPS_EMPTY),
    FACE_ENUM(APPEARANCE_SLOT_RIGHT_TOP, LcarsSettings, slot_rt, OPS_COUNT, OPS_HEART),
    FACE_ENUM(APPEARANCE_SLOT_RIGHT_BOTTOM, LcarsSettings, slot_rb, OPS_COUNT, OPS_STEPS),

    // the Stardate layout keeps the four slot keys above, and Tactical keeps its twelve picks in one
    // text key, so its grids need no hidden store per cell on the settings page
    FACE_ENUM(APPEARANCE_LAYOUT, LcarsSettings, layout, LCARS_LAYOUT_PICKS, LCARS_LAYOUT_STARDATE),
    FACE_TEXT(APPEARANCE_SLOTS_TACTICAL, LcarsSettings, slots_tactical, TACTICAL_SLOTS_DEFAULT),
    // the words start on the left, which is the face as it has always been drawn
    FACE_ENUM(APPEARANCE_BAR_LABELS, LcarsSettings, bar_labels, LCARS_SIDE_COUNT, LCARS_SIDE_LEFT),
    FACE_TEXT(APPEARANCE_SLOTS_ENGINEERING, LcarsSettings, slots_engineering, ENGINEERING_SLOTS_DEFAULT),
    FACE_TEXT(APPEARANCE_SLOTS_TRANSPORTER, LcarsSettings, slots_transporter, TRANSPORTER_SLOTS_DEFAULT),
    FACE_TEXT(APPEARANCE_SLOTS_KLINGON_TRANSPORTER, LcarsSettings, slots_klingon_transporter, KLINGON_TRANSPORTER_SLOTS_DEFAULT),

    // the gauges take an OpsId of the tall panel each stands for. Transporter starts on the battery
    // and the step goal, and Engineering's core starts on the battery
    FACE_ENUM(APPEARANCE_GAUGE_LEFT, LcarsSettings, gauge_left, OPS_COUNT, OPS_TALL_BATTERY),
    FACE_ENUM(APPEARANCE_GAUGE_RIGHT, LcarsSettings, gauge_right, OPS_COUNT, OPS_TALL_STEP_GOAL),
    FACE_ENUM(APPEARANCE_ENGINEERING_CORE, LcarsSettings, engineering_core, OPS_COUNT, OPS_TALL_BATTERY),

    // each layout keeps its own Mirrored switch, off to start
    FACE_BOOL(APPEARANCE_MIRROR_STARDATE, LcarsSettings, mirror_stardate, 0),
    FACE_BOOL(APPEARANCE_MIRROR_TACTICAL, LcarsSettings, mirror_tactical, 0),
    FACE_BOOL(APPEARANCE_MIRROR_ENGINEERING, LcarsSettings, mirror_engineering, 0),

    // the wind's unit, km/h to start. while the plugin is the source the phone sends the plugin's own
    KNOWN_WIND_UNIT(offsetof(LcarsSettings, wind_unit)),

    // the Animations switchboard. everything starts on, with the bars and charts playing as the face
    // opens, which needs no accelerometer
    FACE_BOOL(ANIMATION_ON, LcarsSettings, anim_on, 1),
    FACE_BOOL(ANIMATION_RED_ALERT, LcarsSettings, anim_red_alert, 1),
    FACE_BOOL(ANIMATION_PANEL_BLINK, LcarsSettings, anim_panel_blink, 1),
    FACE_ENUM(ANIMATION_TRIGGER, LcarsSettings, anim_trigger, ANIM_TRIGGER_COUNT, ANIM_ON_OPEN),
    FACE_ENUM(ANIMATION_OFTEN, LcarsSettings, anim_often, ANIM_OFTEN_COUNT, ANIM_OFTEN_ALWAYS),
    FACE_BOOL(ANIMATION_BARS, LcarsSettings, anim_bars, 1),
    FACE_BOOL(ANIMATION_CHARTS, LcarsSettings, anim_charts, 1),
    FACE_BOOL(ANIMATION_LOW_BATTERY, LcarsSettings, anim_low_battery, 1),
    FACE_BOOL(ANIMATION_BEAM, LcarsSettings, anim_beam, 1),
    // the minute change starts off, since it plays every minute rather than when the wearer looks
    FACE_ENUM(ANIMATION_MINUTE, LcarsSettings, anim_minute, ANIM_MINUTE_COUNT, ANIM_MINUTE_OFF),
    // Medium to start, three readings in a row
    FACE_ENUM(ANIMATION_RAISE_DELAY, LcarsSettings, anim_raise_delay, RAISE_LOOK_DELAY_COUNT, RAISE_LOOK_DELAY_MEDIUM),
    FACE_BOOL(APPEARANCE_CLOCK_MESH, LcarsSettings, clock_mesh, 1),

    // the ZONE 1 readout's zone
    FACE_TEXT(CLOCK_TIMEZONE_1, LcarsSettings, time_zone_offset_1, ""),
};

/**
 * @brief The pre-versioning layout (no version field) that shipped under key 5.
 *
 * Kept only so the migration can lift an existing blob into the current struct.
 */
typedef struct ClaySettingsV0
{
    bool TemperatureUnit;
    char DateFormat[16];
    uint8_t Theme;
    uint8_t StepsMode;
    uint8_t TimeFormat;
} ClaySettingsV0;

/**
 * @brief Lift a pre-versioning blob, preserving every field.
 *
 * Recognized purely by its size, which never collides with a versioned blob.
 *
 * @param stored_size The size of the stored blob.
 * @return True if migrated, false otherwise.
 */
static bool lcars_migrate(int stored_size)
{
    if (stored_size != (int)sizeof(ClaySettingsV0))
    {
        return false;
    }

    ClaySettingsV0 legacy;
    persist_read_data(LCARS_SETTINGS_KEY, &legacy, sizeof(legacy));

    s_settings.temperature_unit = legacy.TemperatureUnit;
    memcpy(s_settings.date_format, legacy.DateFormat, sizeof(s_settings.date_format));
    s_settings.theme = legacy.Theme;
    s_settings.steps_mode = legacy.StepsMode;
    s_settings.time_format = legacy.TimeFormat;

    return true;
}

#define LCARS_ROLES_VERSION 1

/// how long a setup code can be. the longest, a Tactical with three-digit gauges and twelve three-digit
/// panels such as the Plugin panels' 108 to 171, is 67 characters
#define LCARS_SETUP_LEN 80

// the head is the pick, the theme, and the labels at two digits at most, and both gauges and the core
// at three, each with its separator, then twelve three-digit panels with commas between and the end
_Static_assert(LCARS_SETUP_LEN >= (2 + 1) * 2 + (1 + 1) + (3 + 1) * 3 + 12 * 3 + 11 + 1,
               "a setup code has to hold Tactical with every panel three digits long");

/**
 * @brief The Night and Quiet Time setups and when night comes, saved on their own key after the goals.
 *
 * The main blob has no room left for two setup codes. Like the others, members may be renamed but only
 * ever appended.
 */
typedef struct LcarsRoleSettings
{
    uint8_t version;                     ///< the roles blob's own version
    uint8_t night_mode;                  ///< a NightSchedMode, never, at sunset and sunrise, or at the set times
    uint8_t night_start;                 ///< when night starts at the set times, in half hours from midnight
    uint8_t night_end;                   ///< when it ends, in half hours from midnight
    char    night_setup[LCARS_SETUP_LEN]; ///< the Night setup's code, or "0"
    char    quiet_setup[LCARS_SETUP_LEN]; ///< the Quiet Time setup's code, or "0"
} LcarsRoleSettings;

// the roles blob's first size. fields are append-only so this never changes
#define LCARS_ROLES_V1_SIZE 164

_Static_assert(sizeof(LcarsRoleSettings) == LCARS_ROLES_V1_SIZE, "lcars roles blob size is frozen at 164 bytes (v1)");

static LcarsRoleSettings s_roles;

/// half hours in a day, the choices Night Starts and Night Ends offer
#define HALF_HOURS 48

// night never comes until the wearer says when, with nine to seven ready for when they do. a watch that
// already saved this blob keeps the mode it holds, so a Night setup that swapped at sunset still does.
// the codes start on "0" rather than empty, since the loader ignores an empty string sent for a field
// whose default is not empty
static const SettingField s_role_fields[] = {
    FACE_ENUM(APPEARANCE_NIGHT_MODE, LcarsRoleSettings, night_mode, NIGHT_SCHED_COUNT, NIGHT_SCHED_OFF),
    FACE_ENUM(APPEARANCE_NIGHT_START, LcarsRoleSettings, night_start, HALF_HOURS, 42),
    FACE_ENUM(APPEARANCE_NIGHT_END, LcarsRoleSettings, night_end, HALF_HOURS, 14),
    FACE_TEXT(APPEARANCE_NIGHT_SETUP, LcarsRoleSettings, night_setup, "0"),
    FACE_TEXT(APPEARANCE_QUIET_SETUP, LcarsRoleSettings, quiet_setup, "0"),
};

static const SettingsSchema s_roles_schema = {
    .key = LCARS_ROLES_KEY,
    .version = LCARS_ROLES_VERSION,
    SETTINGS_BLOB(s_roles, LCARS_ROLES_V1_SIZE),
    .fields = s_role_fields,
    .field_count = ARRAY_LENGTH(s_role_fields),
};

#define LCARS_GOALS_VERSION 2

/**
 * @brief The daily goals, the goal buzz, and the HRV settings, saved on their own key beside the main blob.
 *
 * Keeping them apart leaves the main blob at its frozen layout, so a saved watch reads back every
 * setting it holds. Like the main one, members may be renamed but only ever appended.
 */
typedef struct LcarsGoalSettings
{
    uint8_t version;               ///< the goals blob's own version
    uint8_t goal_steps;            ///< an index into goals_steps
    uint8_t goal_distance;         ///< an index into goals_distance_m
    uint8_t goal_calories;         ///< an index into goals_calories
    uint8_t goal_active;           ///< an index into goals_active_min
    uint8_t goal_sleep;            ///< an index into goals_sleep_min
    uint8_t distance_unit;         ///< a DistanceUnit, for the Distance Goal Bar
    char    goal_vibe[64];         ///< the Goal Met Vibration pick
    char    goal_vibe_custom[122]; ///< the Custom Vibration Pattern
    // --- added in v2 ---
    uint8_t hrv_count;             ///< which HRV bursts count, an HrvCount
    uint8_t hrv_still;             ///< an index into s_hrv_still_mg
    uint8_t hrv_walk;              ///< an index into s_hrv_walk_steps
    uint8_t hrv_settle;            ///< an index into s_hrv_settle_gaps
} LcarsGoalSettings;

// the goals blob's first size. fields are append-only so this never changes
#define LCARS_GOALS_V1_SIZE 193

_Static_assert(sizeof(LcarsGoalSettings) == 197, "lcars goals blob size is frozen at 197 bytes (v2)");
_Static_assert(offsetof(LcarsGoalSettings, hrv_count) == LCARS_GOALS_V1_SIZE,
               "lcars goals v1 floor is frozen; the v2 fields must stay appended after it");

static LcarsGoalSettings s_goals;

// the page sends each HRV pick as its place in a list, so these have to match the lists in hrv-rows.ts,
// which hrv-rows.spec.ts checks
/// the most the wrist may move for a burst to be still, in milli-g a sample
static const uint8_t s_hrv_still_mg[] = {30, 40, 50, 60, 80, 100, 150, 200};
/// the steps through a burst that make it a walk
static const uint8_t s_hrv_walk_steps[] = {5, 10, 15, 20, 30};
/// the beat gaps a burst leaves out while the sensor settles
static const uint8_t s_hrv_settle_gaps[] = {3, 5, 8, 10, 12, 15, 20};

// the heart rate limit is left out, since no panel here draws a heart rate bar against it
static const SettingField s_goal_fields[] = {
    KNOWN_GOAL_STEPS(offsetof(LcarsGoalSettings, goal_steps)),
    KNOWN_GOAL_DISTANCE(offsetof(LcarsGoalSettings, goal_distance)),
    KNOWN_GOAL_CALORIES(offsetof(LcarsGoalSettings, goal_calories)),
    KNOWN_GOAL_ACTIVE(offsetof(LcarsGoalSettings, goal_active)),
    KNOWN_GOAL_SLEEP(offsetof(LcarsGoalSettings, goal_sleep)),
    KNOWN_DISTANCE_UNIT(offsetof(LcarsGoalSettings, distance_unit)),
    KNOWN_GOAL_VIBE(LcarsGoalSettings, goal_vibe),
    KNOWN_GOAL_VIBE_CUSTOM(LcarsGoalSettings, goal_vibe_custom),
    // these start on the store's own defaults, 60 milli-g, 10 steps, and 10 gaps
    FACE_ENUM(HEALTH_HRV_COUNT, LcarsGoalSettings, hrv_count, HRV_COUNT_ANY + 1, HRV_COUNT_NOT_WALKING),
    FACE_ENUM(HEALTH_HRV_STILL, LcarsGoalSettings, hrv_still, ARRAY_LENGTH(s_hrv_still_mg), 3),
    FACE_ENUM(HEALTH_HRV_WALK, LcarsGoalSettings, hrv_walk, ARRAY_LENGTH(s_hrv_walk_steps), 1),
    FACE_ENUM(HEALTH_HRV_SETTLE, LcarsGoalSettings, hrv_settle, ARRAY_LENGTH(s_hrv_settle_gaps), 3),
};

static const SettingsSchema s_goals_schema = {
    .key = LCARS_GOALS_KEY,
    .version = LCARS_GOALS_VERSION,
    SETTINGS_BLOB(s_goals, LCARS_GOALS_V1_SIZE),
    .fields = s_goal_fields,
    .field_count = ARRAY_LENGTH(s_goal_fields),
    .companion = &s_roles_schema,
};

static const SettingsSchema s_schema = {
    .key = LCARS_SETTINGS_KEY,
    .version = LCARS_SETTINGS_VERSION,
    SETTINGS_BLOB(s_settings, LCARS_SETTINGS_V1_SIZE),
    .fields = s_fields,
    .field_count = ARRAY_LENGTH(s_fields),
    .migrate = lcars_migrate,
    .companion = &s_goals_schema,
};

const SettingsSchema *lcars_settings_schema(void)
{
    return &s_schema;
}

/// the saved setup on show, or NULL while the watch wears the day look
static const LcarsLook *s_look;

const LcarsLook *lcars_look(void)
{
    return s_look;
}

void lcars_set_look(const LcarsLook *look)
{
    s_look = look;
}

/**
 * @brief One of the setup's panels. Only the layout on show asks, and that is the setup's own, so its
 * family's panels are the ones it holds.
 *
 * @param cell The cell, from 0.
 * @return An OpsId, OPS_EMPTY past the panels the setup keeps.
 */
static uint8_t look_panel(int cell)
{
    return cell >= 0 && cell < s_look->panel_count ? s_look->panels[cell] : OPS_EMPTY;
}

uint8_t lcars_slot_stardate(int cell)
{
    const uint8_t picks[] = {s_settings.slot_lt, s_settings.slot_lb, s_settings.slot_rt, s_settings.slot_rb};

    return s_look ? look_panel(cell) : picks[cell];
}

uint8_t lcars_theme(void)
{
    return s_look ? s_look->theme : settings_u8(SETTING_THEME);
}

int lcars_night_mode(void)
{
    return s_roles.night_mode;
}

int lcars_night_start_min(void)
{
    return s_roles.night_start * 30;
}

int lcars_night_end_min(void)
{
    return s_roles.night_end * 30;
}

const char *lcars_night_setup(void)
{
    return s_roles.night_setup;
}

const char *lcars_quiet_setup(void)
{
    return s_roles.quiet_setup;
}

uint8_t lcars_layout(void)
{
    uint8_t layout = (s_look ? s_look->pick : s_settings.layout) / 2;

#ifndef PBL_ROUND
    // the phone keeps one set of settings for every watch, so a pick made for a round one can land here. Orbit
    // has Stardate's panels, so each shows as its style's Stardate
    switch (layout)
    {
        case LCARS_LAYOUT_ORBIT:
            return LCARS_LAYOUT_STARDATE;
        case LCARS_LAYOUT_KLINGON_ORBIT:
            return LCARS_LAYOUT_KLINGON_STARDATE;
        case LCARS_LAYOUT_ROMULAN_ORBIT:
            return LCARS_LAYOUT_ROMULAN_STARDATE;
        default:
            break;
    }
#endif

    return layout;
}

bool lcars_clock_mesh(void)
{
    return s_settings.clock_mesh;
}

bool lcars_rail_right(void)
{
    // an odd Layout pick reads as that layout mirrored, the same as its switch. the settings page
    // turns one into the plain layout with the switch on. a setup carries its mirror in its pick alone,
    // so the day look's switches only count for the day look
    bool odd = (s_look ? s_look->pick : s_settings.layout) % 2 == 1;
    bool day = !s_look;

    switch (lcars_layout())
    {
        case LCARS_LAYOUT_STARDATE:
        case LCARS_LAYOUT_KLINGON_STARDATE:
        case LCARS_LAYOUT_ROMULAN_STARDATE:
            // Klingon and Romulan Stardate share the Stardate layout's settings, its Mirrored switch among them
            return odd || (day && s_settings.mirror_stardate);
        case LCARS_LAYOUT_TACTICAL:
        case LCARS_LAYOUT_KLINGON_TACTICAL:
        case LCARS_LAYOUT_ROMULAN_TACTICAL:
            // Klingon and Romulan Tactical share Tactical's settings, its Mirrored switch among them
            return odd || (day && s_settings.mirror_tactical);
        case LCARS_LAYOUT_ENGINEERING:
        case LCARS_LAYOUT_KLINGON_ENGINEERING:
        case LCARS_LAYOUT_ROMULAN_ENGINEERING:
            // Klingon and Romulan Engineering share Engineering's settings, its Mirrored switch among them
            return odd || (day && s_settings.mirror_engineering);
        default:
            // the Transporters have a gauge down each side and Orbit a ring all the way round, so none has a
            // mirrored frame to turn to
            return false;
    }
}

bool lcars_labels_right(void)
{
    return (s_look ? s_look->labels : s_settings.bar_labels) == LCARS_SIDE_RIGHT;
}

/**
 * @brief One pick out of a saved list of picks with commas between, such as "23,20,0,1".
 *
 * The picks are read in order up to the one asked for. A list that runs out, or holds anything but
 * numbers and commas, leaves the rest of the cells empty rather than reading past it.
 *
 * @param list The saved list.
 * @param cell The pick to read, from 0.
 * @return An OpsId, OPS_EMPTY for a cell the list leaves out or holds no number for.
 */
static uint8_t pick_from_list(const char *list, int cell)
{
    const char *cursor = list;

    for (int index = 0; index <= cell; index++)
    {
        if (*cursor < '0' || *cursor > '9')
        {
            return OPS_EMPTY;
        }

        int value = layout_parse_int(&cursor);

        if (index == cell)
        {
            return value >= 0 && value < OPS_COUNT ? (uint8_t)value : OPS_EMPTY;
        }

        if (*cursor != ',')
        {
            return OPS_EMPTY;
        }

        cursor++;
    }

    return OPS_EMPTY;
}

uint8_t lcars_slot_tactical(int cell)
{
    return s_look ? look_panel(cell) : pick_from_list(s_settings.slots_tactical, cell);
}

uint8_t lcars_slot_engineering(int cell)
{
    return s_look ? look_panel(cell) : pick_from_list(s_settings.slots_engineering, cell);
}

uint8_t lcars_slot_transporter(int cell)
{
    return s_look ? look_panel(cell) : pick_from_list(s_settings.slots_transporter, cell);
}

uint8_t lcars_slot_klingon_transporter(int cell)
{
    return s_look ? look_panel(cell) : pick_from_list(s_settings.slots_klingon_transporter, cell);
}

int lcars_wind(int kmh)
{
    return wind_from_kmh(kmh, (WindUnit) s_settings.wind_unit);
}

uint8_t lcars_hrv_count(void)
{
    return s_goals.hrv_count;
}

int lcars_hrv_still_mg(void)
{
    return s_hrv_still_mg[s_goals.hrv_still];
}

int lcars_hrv_walk_steps(void)
{
    return s_hrv_walk_steps[s_goals.hrv_walk];
}

int lcars_hrv_settle_gaps(void)
{
    return s_hrv_settle_gaps[s_goals.hrv_settle];
}

AnimConfig lcars_anim(void)
{
    bool on = s_settings.anim_on;

    return (AnimConfig){
        .red_alert = on && s_settings.anim_red_alert,
        .panel_blink = on && s_settings.anim_panel_blink,
        .bars = on && s_settings.anim_bars,
        .charts = on && s_settings.anim_charts,
        .beam = on && s_settings.anim_beam,
        .minute = on ? (AnimMinute)s_settings.anim_minute : ANIM_MINUTE_OFF,
        .trigger = (AnimTrigger)s_settings.anim_trigger,
        .often = (AnimOften)s_settings.anim_often,
        .raise_delay = s_settings.anim_raise_delay,
        .skip_low_battery = s_settings.anim_low_battery,
    };
}

uint8_t lcars_gauge_left(void)
{
    return s_look ? s_look->gauge_left : s_settings.gauge_left;
}

uint8_t lcars_gauge_right(void)
{
    return s_look ? s_look->gauge_right : s_settings.gauge_right;
}

uint8_t lcars_engineering_core(void)
{
    return s_look ? s_look->core : s_settings.engineering_core;
}

bool lcars_zone_1_is_set(void)
{
    return zone_setting_is_set(s_settings.time_zone_offset_1);
}

int16_t lcars_zone_1_offset_minutes(void)
{
    return zone_setting_offset(s_settings.time_zone_offset_1);
}

const char *lcars_zone_1_name(void)
{
    return zone_setting_label(s_settings.time_zone_offset_1);
}

/** @} */
