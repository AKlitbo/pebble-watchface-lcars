/**
 * @file look.c
 * @brief Saved setups on the watch: reading the setup codes, and putting on the Night or Quiet Time look.
 *
 * The phone writes the codes in src/pkjs/clay/builder/ts/setups/codec.ts, and codec.spec.ts pins the
 * format with literal codes. This file has no host spec of its own, so any change to the format goes
 * through that spec first.
 *
 * @ingroup watchface-lcars
 */
#include "look.h"
#include "settings_schema.h"
#include "ops/ops.h"
#include "clock/nightsched.h"
#include "layout/layout_string.h"
#include "role/role.h"
#include "io/stores/time_store.h"
#include "io/stores/weather_store.h"

/// how many numbers come before the bar: the pick, the theme, the labels, both gauges, and the core
#define LOOK_HEAD 6

// the Night and Quiet Time setups as last read, and whether each holds a whole look
static LcarsLook s_night;
static LcarsLook s_quiet;
static bool s_night_set;
static bool s_quiet_set;

/**
 * @brief How many panels a layout's panel family keeps. The Klingon and Romulan layouts keep their
 * Starfleet family's, and Romulan Transporter keeps Klingon Transporter's six.
 *
 * @param layout An LcarsLayout.
 * @return The number of panels its setup code carries.
 */
static uint8_t panels_for(uint8_t layout)
{
    static const uint8_t counts[LCARS_LAYOUT_COUNT] = {
        [LCARS_LAYOUT_STARDATE] = 4,
        [LCARS_LAYOUT_TACTICAL] = 12,
        [LCARS_LAYOUT_ENGINEERING] = 6,
        [LCARS_LAYOUT_TRANSPORTER] = 8,
        [LCARS_LAYOUT_KLINGON_TRANSPORTER] = 6,
        [LCARS_LAYOUT_KLINGON_ENGINEERING] = 6,
        [LCARS_LAYOUT_KLINGON_STARDATE] = 4,
        [LCARS_LAYOUT_ROMULAN_TRANSPORTER] = 6,
        [LCARS_LAYOUT_ROMULAN_ENGINEERING] = 6,
        [LCARS_LAYOUT_ROMULAN_STARDATE] = 4,
        [LCARS_LAYOUT_KLINGON_TACTICAL] = 12,
        [LCARS_LAYOUT_ROMULAN_TACTICAL] = 12,
        [LCARS_LAYOUT_ORBIT] = 4,
        [LCARS_LAYOUT_KLINGON_ORBIT] = 4,
        [LCARS_LAYOUT_ROMULAN_ORBIT] = 4,
    };

    return layout < LCARS_LAYOUT_COUNT ? counts[layout] : 0;
}

/**
 * @brief Reads one number and the separator after it.
 *
 * @param cursor The cursor, moved past the number and its separator.
 * @param limit The first value too big to take.
 * @param separator What has to follow the number: a comma, the bar, or the end of the code.
 * @param out Receives the number.
 * @return True when there was a number under the limit with the right separator after it.
 */
static bool read_number(const char **cursor, int limit, char separator, uint8_t *out)
{
    if (**cursor < '0' || **cursor > '9')
    {
        return false;
    }

    int value = layout_parse_int(cursor);

    if (value < 0 || value >= limit || **cursor != separator)
    {
        return false;
    }

    if (separator != '\0')
    {
        (*cursor)++;
    }

    *out = (uint8_t)value;
    return true;
}

bool look_parse(const char *code, LcarsLook *out)
{
    LcarsLook look = {0};
    const char *cursor = code;
    uint8_t head[LOOK_HEAD];
    static const int limits[LOOK_HEAD] = {LCARS_LAYOUT_PICKS, LCARS_THEME_COUNT, LCARS_SIDE_COUNT,
                                          OPS_COUNT, OPS_COUNT, OPS_COUNT};

    if (!code)
    {
        return false;
    }

    for (int index = 0; index < LOOK_HEAD; index++)
    {
        if (!read_number(&cursor, limits[index], index < LOOK_HEAD - 1 ? ',' : '|', &head[index]))
        {
            return false;
        }
    }

    look.pick = head[0];
    look.theme = head[1];
    look.labels = head[2];
    look.gauge_left = head[3];
    look.gauge_right = head[4];
    look.core = head[5];
    look.panel_count = panels_for(look.pick / 2);

    for (int cell = 0; cell < look.panel_count; cell++)
    {
        char separator = cell < look.panel_count - 1 ? ',' : '\0';

        if (!read_number(&cursor, OPS_COUNT, separator, &look.panels[cell]))
        {
            return false;
        }
    }

    *out = look;
    return true;
}

void look_switch_load(void)
{
    s_night_set = look_parse(lcars_night_setup(), &s_night);
    s_quiet_set = look_parse(lcars_quiet_setup(), &s_quiet);
}

/**
 * @brief The look a role wears.
 *
 * @param role The role.
 * @return Its setup, or NULL for the day look.
 */
static const LcarsLook *look_for(Role role)
{
    switch (role)
    {
        case ROLE_NIGHT:
            return s_night_set ? &s_night : NULL;
        case ROLE_QUIET:
            return s_quiet_set ? &s_quiet : NULL;
        default:
            return NULL;
    }
}

bool look_switch_sync(void)
{
    const struct tm *now = time_store_tm();
    int now_min = now->tm_hour * 60 + now->tm_min;

    // the fallback times stand in until the weather brings the sun's, and every day after when the
    // wearer picked their own
    bool night_on = night_schedule_active(lcars_night_mode(), now_min, weather_store_sunrise(),
                                          weather_store_sunset(), lcars_night_start_min(),
                                          lcars_night_end_min(), s_night_set);
    Role role = role_pick(quiet_time_is_active(), s_quiet_set, night_on, s_night_set);
    const LcarsLook *before = lcars_look();

    lcars_set_look(look_for(role));

    return lcars_look() != before;
}

void look_each(void (*visit)(void *data), void *data)
{
    const LcarsLook *on_show = lcars_look();
    const LcarsLook *looks[] = {NULL, s_night_set ? &s_night : NULL, s_quiet_set ? &s_quiet : NULL};

    for (size_t index = 0; index < ARRAY_LENGTH(looks); index++)
    {
        // the day look is the NULL first entry, and an unassigned setup is skipped
        if (index > 0 && !looks[index])
        {
            continue;
        }

        lcars_set_look(looks[index]);
        visit(data);
    }

    lcars_set_look(on_show);
}

bool look_any(bool (*test)(uint8_t id), uint8_t id)
{
    const LcarsLook *on_show = lcars_look();
    const LcarsLook *looks[] = {NULL, s_night_set ? &s_night : NULL, s_quiet_set ? &s_quiet : NULL};
    bool found = false;

    for (size_t index = 0; index < ARRAY_LENGTH(looks) && !found; index++)
    {
        // the day look is the NULL first entry, and an unassigned setup is skipped
        if (index > 0 && !looks[index])
        {
            continue;
        }

        lcars_set_look(looks[index]);
        found = test(id);
    }

    lcars_set_look(on_show);
    return found;
}
