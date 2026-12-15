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
#include "layout/layout_string.h"
#include "units/wind.h"
#include "persist_keys.h"

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#define LCARS_SETTINGS_VERSION 12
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
} LcarsSettings;

_Static_assert(sizeof(LcarsSettings) == 215, "lcars blob size is frozen at 215 bytes (v12)");
_Static_assert(sizeof(((LcarsSettings *)0)->slots_klingon_transporter) >= 6 * 3 + 5 + 1,
               "slots_klingon_transporter has to hold six three-digit picks");
_Static_assert(sizeof(((LcarsSettings *)0)->slots_transporter) >= 8 * 3 + 7 + 1,
               "slots_transporter has to hold eight three-digit picks");
_Static_assert(sizeof(((LcarsSettings *)0)->slots_engineering) >= 6 * 3 + 5 + 1,
               "slots_engineering has to hold six three-digit picks");

// twelve picks of up to three digits with commas between, and the end of the string, so the list
// keeps every cell once the catalogue passes a hundred readouts
_Static_assert(OPS_COUNT <= 1000, "a Tactical pick has to fit three digits");
_Static_assert(sizeof(((LcarsSettings *)0)->slots_tactical) >= 12 * 3 + 11 + 1,
               "slots_tactical has to hold twelve three-digit picks");
_Static_assert(offsetof(LcarsSettings, bluetooth_icon) == LCARS_SETTINGS_V1_SIZE,
               "lcars v1 floor is frozen; the v2 fields must stay appended after it");

static LcarsSettings s_settings;

// the four ops slots are this face's own and are numbered past the shared ones
// the library still defaults and cleans and saves them. it will not index them for
// a typed read though so the accessors below reach into the struct
// the cast is there because the field table's id is a SettingId and mixing enums
// is an error
#define SETTING_SLOT_LT ((SettingId)(SETTING_COUNT))
#define SETTING_SLOT_LB ((SettingId)(SETTING_COUNT + 1))
#define SETTING_SLOT_RT ((SettingId)(SETTING_COUNT + 2))
#define SETTING_SLOT_RB ((SettingId)(SETTING_COUNT + 3))

// which layout the face is drawn as, also this face's own
#define SETTING_LAYOUT         ((SettingId)(SETTING_COUNT + 9))

// the bar words' end, also this face's own
#define SETTING_BAR_LABELS     ((SettingId)(SETTING_COUNT + 10))

// the rail gauges, Transporter's two and Engineering's core, also this face's own
#define SETTING_GAUGE_LEFT       ((SettingId)(SETTING_COUNT + 11))
#define SETTING_GAUGE_RIGHT      ((SettingId)(SETTING_COUNT + 12))
#define SETTING_ENGINEERING_CORE ((SettingId)(SETTING_COUNT + 13))

// each layout's Mirrored switch, also this face's own
#define SETTING_MIRROR_STARDATE    ((SettingId)(SETTING_COUNT + 14))
#define SETTING_MIRROR_TACTICAL    ((SettingId)(SETTING_COUNT + 15))
#define SETTING_MIRROR_ENGINEERING ((SettingId)(SETTING_COUNT + 16))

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
    { .id = SETTING_SLOT_LT, .message_key = &MESSAGE_KEY_APPEARANCE_SLOT_LEFT_TOP,
      .type = SETTING_ENUM_U8, .offset = offsetof(LcarsSettings, slot_lt),
      .enum_count = OPS_COUNT, .default_num = OPS_SENSORS },
    { .id = SETTING_SLOT_LB, .message_key = &MESSAGE_KEY_APPEARANCE_SLOT_LEFT_BOTTOM,
      .type = SETTING_ENUM_U8, .offset = offsetof(LcarsSettings, slot_lb),
      .enum_count = OPS_COUNT, .default_num = OPS_EMPTY },
    { .id = SETTING_SLOT_RT, .message_key = &MESSAGE_KEY_APPEARANCE_SLOT_RIGHT_TOP,
      .type = SETTING_ENUM_U8, .offset = offsetof(LcarsSettings, slot_rt),
      .enum_count = OPS_COUNT, .default_num = OPS_HEART },
    { .id = SETTING_SLOT_RB, .message_key = &MESSAGE_KEY_APPEARANCE_SLOT_RIGHT_BOTTOM,
      .type = SETTING_ENUM_U8, .offset = offsetof(LcarsSettings, slot_rb),
      .enum_count = OPS_COUNT, .default_num = OPS_STEPS },

    // the Stardate layout keeps the four slot keys above, and Tactical keeps its twelve picks in one
    // text key, so its grids need no hidden store per cell on the settings page. the id is SETTING_COUNT
    // for the same reason as the zone below
    { .id = SETTING_LAYOUT, .message_key = &MESSAGE_KEY_APPEARANCE_LAYOUT,
      .type = SETTING_ENUM_U8, .offset = offsetof(LcarsSettings, layout),
      .enum_count = LCARS_LAYOUT_PICKS, .default_num = LCARS_LAYOUT_STARDATE },
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_APPEARANCE_SLOTS_TACTICAL, .type = SETTING_CSTRING,
      .offset = offsetof(LcarsSettings, slots_tactical),
      .size = sizeof(s_settings.slots_tactical),
      .default_str = TACTICAL_SLOTS_DEFAULT },
    // the words start on the left, which is the face as it has always been drawn
    { .id = SETTING_BAR_LABELS, .message_key = &MESSAGE_KEY_APPEARANCE_BAR_LABELS,
      .type = SETTING_ENUM_U8, .offset = offsetof(LcarsSettings, bar_labels),
      .enum_count = LCARS_SIDE_COUNT, .default_num = LCARS_SIDE_LEFT },
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_APPEARANCE_SLOTS_ENGINEERING, .type = SETTING_CSTRING,
      .offset = offsetof(LcarsSettings, slots_engineering),
      .size = sizeof(s_settings.slots_engineering),
      .default_str = ENGINEERING_SLOTS_DEFAULT },
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_APPEARANCE_SLOTS_TRANSPORTER, .type = SETTING_CSTRING,
      .offset = offsetof(LcarsSettings, slots_transporter),
      .size = sizeof(s_settings.slots_transporter),
      .default_str = TRANSPORTER_SLOTS_DEFAULT },
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_APPEARANCE_SLOTS_KLINGON_TRANSPORTER, .type = SETTING_CSTRING,
      .offset = offsetof(LcarsSettings, slots_klingon_transporter),
      .size = sizeof(s_settings.slots_klingon_transporter),
      .default_str = KLINGON_TRANSPORTER_SLOTS_DEFAULT },

    // the gauges take an OpsId of the tall panel each stands for. Transporter starts on the battery
    // and the step goal, and Engineering's core starts on the battery
    { .id = SETTING_GAUGE_LEFT, .message_key = &MESSAGE_KEY_APPEARANCE_GAUGE_LEFT,
      .type = SETTING_ENUM_U8, .offset = offsetof(LcarsSettings, gauge_left),
      .enum_count = OPS_COUNT, .default_num = OPS_TALL_BATTERY },
    { .id = SETTING_GAUGE_RIGHT, .message_key = &MESSAGE_KEY_APPEARANCE_GAUGE_RIGHT,
      .type = SETTING_ENUM_U8, .offset = offsetof(LcarsSettings, gauge_right),
      .enum_count = OPS_COUNT, .default_num = OPS_TALL_STEP_GOAL },
    { .id = SETTING_ENGINEERING_CORE, .message_key = &MESSAGE_KEY_APPEARANCE_ENGINEERING_CORE,
      .type = SETTING_ENUM_U8, .offset = offsetof(LcarsSettings, engineering_core),
      .enum_count = OPS_COUNT, .default_num = OPS_TALL_BATTERY },

    // each layout keeps its own Mirrored switch, off to start
    { .id = SETTING_MIRROR_STARDATE, .message_key = &MESSAGE_KEY_APPEARANCE_MIRROR_STARDATE,
      .type = SETTING_BOOL, .offset = offsetof(LcarsSettings, mirror_stardate), .default_num = 0 },
    { .id = SETTING_MIRROR_TACTICAL, .message_key = &MESSAGE_KEY_APPEARANCE_MIRROR_TACTICAL,
      .type = SETTING_BOOL, .offset = offsetof(LcarsSettings, mirror_tactical), .default_num = 0 },
    { .id = SETTING_MIRROR_ENGINEERING, .message_key = &MESSAGE_KEY_APPEARANCE_MIRROR_ENGINEERING,
      .type = SETTING_BOOL, .offset = offsetof(LcarsSettings, mirror_engineering), .default_num = 0 },

    // the wind's unit, km/h to start. while the plugin is the source the phone sends the plugin's own
    KNOWN_WIND_UNIT(offsetof(LcarsSettings, wind_unit)),

    // the Animations switchboard. everything starts on, with the bars and charts playing as the face
    // opens, which needs no accelerometer. nothing reads these through the library's typed accessors
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_ANIMATION_ON,
      .type = SETTING_BOOL, .offset = offsetof(LcarsSettings, anim_on), .default_num = 1 },
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_ANIMATION_RED_ALERT,
      .type = SETTING_BOOL, .offset = offsetof(LcarsSettings, anim_red_alert), .default_num = 1 },
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_ANIMATION_PANEL_BLINK,
      .type = SETTING_BOOL, .offset = offsetof(LcarsSettings, anim_panel_blink), .default_num = 1 },
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_ANIMATION_TRIGGER,
      .type = SETTING_ENUM_U8, .offset = offsetof(LcarsSettings, anim_trigger),
      .enum_count = ANIM_TRIGGER_COUNT, .default_num = ANIM_ON_OPEN },
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_ANIMATION_OFTEN,
      .type = SETTING_ENUM_U8, .offset = offsetof(LcarsSettings, anim_often),
      .enum_count = ANIM_OFTEN_COUNT, .default_num = ANIM_OFTEN_ALWAYS },
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_ANIMATION_BARS,
      .type = SETTING_BOOL, .offset = offsetof(LcarsSettings, anim_bars), .default_num = 1 },
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_ANIMATION_CHARTS,
      .type = SETTING_BOOL, .offset = offsetof(LcarsSettings, anim_charts), .default_num = 1 },
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_ANIMATION_LOW_BATTERY,
      .type = SETTING_BOOL, .offset = offsetof(LcarsSettings, anim_low_battery), .default_num = 1 },
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_ANIMATION_BEAM,
      .type = SETTING_BOOL, .offset = offsetof(LcarsSettings, anim_beam), .default_num = 1 },
    // the minute change starts off, since it plays every minute rather than when the wearer looks
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_ANIMATION_MINUTE,
      .type = SETTING_ENUM_U8, .offset = offsetof(LcarsSettings, anim_minute),
      .enum_count = ANIM_MINUTE_COUNT, .default_num = ANIM_MINUTE_OFF },
    // Medium to start, three readings in a row
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_ANIMATION_RAISE_DELAY,
      .type = SETTING_ENUM_U8, .offset = offsetof(LcarsSettings, anim_raise_delay),
      .enum_count = ANIM_RAISE_DELAY_COUNT, .default_num = ANIM_RAISE_DELAY_MEDIUM },

    // the ZONE 1 readout's zone. the id is SETTING_COUNT because nothing reads this through the
    // library's typed accessors, only the two helpers at the bottom of this file
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_CLOCK_TIMEZONE_1, .type = SETTING_CSTRING,
      .offset = offsetof(LcarsSettings, time_zone_offset_1),
      .size = sizeof(s_settings.time_zone_offset_1),
      .default_str = "" },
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

/// how long a setup code can be. the longest, a Tactical with twelve two-digit panels, is 52 characters,
/// which leaves room for the catalogue to pass a hundred readouts
#define LCARS_SETUP_LEN 80

/**
 * @brief The Night and Quiet Time setups and when night comes, saved on their own key after the goals.
 *
 * The main blob has no room left for two setup codes. Like the others, members may be renamed but only
 * ever appended.
 */
typedef struct LcarsRoleSettings
{
    uint8_t version;                     ///< the roles blob's own version
    uint8_t night_mode;                  ///< a NightSchedMode, at sunset and sunrise or at the set times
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

// night starts at sunset and ends at sunrise to begin with, with six to six standing in until the
// weather brings the sun's times. the codes start on "0" rather than empty, since the loader ignores an empty string sent for a
// field whose default is not empty
static const SettingField s_role_fields[] = {
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_APPEARANCE_NIGHT_MODE,
      .type = SETTING_ENUM_U8, .offset = offsetof(LcarsRoleSettings, night_mode),
      .enum_count = NIGHT_SCHED_COUNT, .default_num = NIGHT_SCHED_SOLAR },
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_APPEARANCE_NIGHT_START,
      .type = SETTING_ENUM_U8, .offset = offsetof(LcarsRoleSettings, night_start),
      .enum_count = HALF_HOURS, .default_num = 36 },
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_APPEARANCE_NIGHT_END,
      .type = SETTING_ENUM_U8, .offset = offsetof(LcarsRoleSettings, night_end),
      .enum_count = HALF_HOURS, .default_num = 12 },
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_APPEARANCE_NIGHT_SETUP, .type = SETTING_CSTRING,
      .offset = offsetof(LcarsRoleSettings, night_setup), .size = LCARS_SETUP_LEN, .default_str = "0" },
    { .id = SETTING_COUNT, .message_key = &MESSAGE_KEY_APPEARANCE_QUIET_SETUP, .type = SETTING_CSTRING,
      .offset = offsetof(LcarsRoleSettings, quiet_setup), .size = LCARS_SETUP_LEN, .default_str = "0" },
};

static const SettingsSchema s_roles_schema = {
    .key = LCARS_ROLES_KEY,
    .version = LCARS_ROLES_VERSION,
    SETTINGS_BLOB(s_roles, LCARS_ROLES_V1_SIZE),
    .fields = s_role_fields,
    .field_count = ARRAY_LENGTH(s_role_fields),
};

#define LCARS_GOALS_VERSION 1

/**
 * @brief The daily goals and the goal buzz, saved on their own key beside the main blob.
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
} LcarsGoalSettings;

// the goals blob's first size. fields are append-only so this never changes
#define LCARS_GOALS_V1_SIZE 193

_Static_assert(sizeof(LcarsGoalSettings) == LCARS_GOALS_V1_SIZE, "lcars goals blob size is frozen at 193 bytes (v1)");

static LcarsGoalSettings s_goals;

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

uint8_t lcars_slot_lt(void)
{
    return s_look ? look_panel(0) : s_settings.slot_lt;
}

uint8_t lcars_slot_lb(void)
{
    return s_look ? look_panel(1) : s_settings.slot_lb;
}

uint8_t lcars_slot_rt(void)
{
    return s_look ? look_panel(2) : s_settings.slot_rt;
}

uint8_t lcars_slot_rb(void)
{
    return s_look ? look_panel(3) : s_settings.slot_rb;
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

#ifdef PBL_ROUND
    // TODO: the round Klingon and Romulan layouts. each reads as its Starfleet one here
    switch (layout)
    {
        case LCARS_LAYOUT_KLINGON_STARDATE:
        case LCARS_LAYOUT_ROMULAN_STARDATE:
            return LCARS_LAYOUT_STARDATE;
        case LCARS_LAYOUT_KLINGON_TACTICAL:
        case LCARS_LAYOUT_ROMULAN_TACTICAL:
            return LCARS_LAYOUT_TACTICAL;
        case LCARS_LAYOUT_KLINGON_ENGINEERING:
        case LCARS_LAYOUT_ROMULAN_ENGINEERING:
            return LCARS_LAYOUT_ENGINEERING;
        case LCARS_LAYOUT_KLINGON_TRANSPORTER:
        case LCARS_LAYOUT_ROMULAN_TRANSPORTER:
            return LCARS_LAYOUT_TRANSPORTER;
        default:
            break;
    }
#endif

    return layout;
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
            // the Transporters have a gauge down each side, so neither has a mirrored frame to turn to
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
