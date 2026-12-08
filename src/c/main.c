/**
 * @file main.c
 * @brief stardate-emery entry point: wires services to their stores and drives the slot
 * engine directly (no shell).
 */
#include <pebble.h>

#include "io/appmessage/appmessage.h"
#include "ui/engine/engine.h"
#include "ui/readouts.h"
#include "io/stores/calendar_store.h"
#include "io/stores/health_store.h"
#include "io/stores/music_store.h"
#include "io/stores/phone_store.h"
#include "io/stores/location_store.h"
#include "io/stores/system_store.h"
#include "io/stores/time_store.h"
#include "io/stores/weather_store.h"
#include "dev/dev.h"
#include "io/frame_log.h"
#include "layout.h"
#include "ops/ops.h"
#include "persist_keys.h"
#include "system/settings/settings.h"
#include "system/settings/setting_values.h"
#include "settings_schema.h"
#include "system/vibe/vibe.h"

// weather polls the phone this often
#define WEATHER_POLL_MIN 30

// the calendar polls the phone this often while a calendar panel shows it
#define CALENDAR_POLL_MIN 30

// the inbox the phone's messages land in
#define INBOX_SIZE 4096

static Window *s_window;

// the health store's rules as last started, so a settings change only restarts it when a chart
// panel came or went. false while the dev fixture seeds the stores, which a restart would undo
static HealthConfig s_health;
static bool s_health_live;

// whether the calendar, music, and phone stores were last started live
static bool s_calendar_live;
static bool s_music_live;
static bool s_phone_live;

/** @brief Whether a panel that shows the calendar is placed. */
static bool calendar_shown(void)
{
    return stardate_ops_shows(OPS_FULL_AGENDA) || stardate_ops_shows(OPS_WIDE_EVENT) || stardate_ops_shows(OPS_TALL_EVENT);
}

/** @brief Whether a panel that shows what is playing is placed. */
static bool music_shown(void)
{
    return stardate_ops_shows(OPS_WIDE_MUSIC) || stardate_ops_shows(OPS_FULL_MUSIC);
}

/** @brief Whether a panel or a rail gauge shows the phone's battery. */
static bool phone_shown(void)
{
    return stardate_ops_shows(OPS_PHONE_BATTERY) || stardate_gauge_shows(OPS_PHONE_BATTERY);
}

/**
 * @brief Starts the calendar, music, and phone stores live only while something on the face shows
 * them, and again when a save adds the first one or takes the last one off.
 *
 * A live calendar store asks the phone for the agenda every half hour, a live music store has the
 * phone send every change of track, and a live phone store has it send the phone's battery as it
 * moves. With nothing showing them, each would only wake the watch for nothing. A music store started
 * not live tells the phone so, and the phone stops sending.
 *
 * @param first True at launch, when both start whatever they were before.
 */
static void apply_phone_feeds(bool first)
{
    if (!s_health_live)
    {
        return;
    }

    bool calendar_live = calendar_shown();
    if (first || calendar_live != s_calendar_live)
    {
        s_calendar_live = calendar_live;
        calendar_store_init((CalendarConfig){.live = calendar_live, .poll_min = CALENDAR_POLL_MIN,
                                             .persist_key = CALENDAR_STORE_KEY}, NULL);
    }

    bool music_live = music_shown();
    if (first || music_live != s_music_live)
    {
        s_music_live = music_live;
        music_store_init((MusicConfig){.live = music_live}, NULL);
    }

    bool phone_live = phone_shown();
    if (first || phone_live != s_phone_live)
    {
        s_phone_live = phone_live;
        phone_store_init((PhoneConfig){.live = phone_live}, NULL);
    }
}

/**
 * @brief The health store's rules from what the ops panels show.
 *
 * An ops slot can show sleep, active minutes, calories, or distance, and the goal buzz watches all
 * but sleep, so those four are always on. Each costs a read the watch does not cache. The two hourly
 * parts only run while a chart panel draws them. The heart rate one reads the watch's minute log at
 * launch, which is real work for a panel nobody placed.
 */
static HealthConfig health_cfg(void)
{
    bool step_chart = stardate_ops_shows(OPS_WIDE_STEPS) || stardate_ops_shows(OPS_FULL_STEPS) ||
                      stardate_ops_shows(OPS_TALL_STEPS_HOURS);
    // the tall heart panel shows no chart, but its range and average come from the same day of hours
    bool heart_chart = stardate_ops_shows(OPS_WIDE_HEART) || stardate_ops_shows(OPS_FULL_HEART) ||
                       stardate_ops_shows(OPS_TALL_HEART_HOURS) || stardate_ops_shows(OPS_TALL_HEART);

    return (HealthConfig){
        .live = true,
        .sleep = true,
        .active = true,
        .calories = true,
        .distance = true,
        .step_history = step_chart ? HEALTH_STEP_HISTORY : NULL,
        .hr_day = heart_chart ? HEALTH_HR_DAY : NULL,
        .persist_key = HEALTH_STORE_KEY,
    };
}

/**
 * @brief The time-store rules from the current settings. The cadence follows what is on screen.
 * On a .beats clock the hourly buzz also asks for a wake at the top of each hour.
 *
 * Three things can want the .beats ticker and they are independent: the clock itself, any ops
 * slot picked as BEATS, and a date format ending in a reading. The clock and the date only count
 * while they are on the face, since Tactical can leave either off. A beat is 86.4 seconds, so
 * anything left on the minute tick sits on a stale number and reports every rollover up to a
 * minute late. The store runs both cadences at once, so the .beats ticker can drive an ops slot
 * or the date line while the clock keeps its minute tick.
 */
static TimeConfig time_cfg(void)
{
    // a .beats clock left off the face hands the minute tick back, since the panels still need it
    bool clock_beats = settings_u8(SETTING_TIME_FORMAT) == TIME_FORMAT_BEATS && stardate_shows_clock();
    bool date_beats = readout_date_shows_beats() && stardate_shows_date();
    bool hourly = settings_u8(SETTING_HOURLY_VIBE) != VIBE_NONE;

    return (TimeConfig){
        .live = true,
        .minute_tick = !clock_beats,  // .beats replaces the clock, and only the clock
        .hourly = hourly,             // a .beats clock still wakes on the hour for the buzz
        .beats = clock_beats || stardate_ops_shows_beats() || date_beats,
    };
}

/**
 * @brief Redraw after a settings change: re-theme, rebuild the slots, and re-arm the ticker and the
 * stores for the panels on show.
 *
 * @param time_or_date_changed True if a time or date format changed (unused: a rebuild re-pulls
 * every readout anyway, and the ticker is re-armed on every change, since Hourly Vibration picks it
 * too).
 */
static void on_settings_changed(bool time_or_date_changed)
{
    // swap the frame bitmap then rebuild so the slots repaint. the rebuild re-pulls every
    // readout covering a steps-mode / unit / format change
    stardate_apply_theme();
    engine_rebuild();

    time_store_reconfigure(time_cfg());  // on every change, since the formats and the buzz both pick it

    // a chart panel placed or taken away starts or stops the hourly part behind it
    HealthConfig health = health_cfg();
    if (s_health_live && (health.step_history != s_health.step_history || health.hr_day != s_health.hr_day))
    {
        s_health = health;
        health_store_init(s_health, NULL);
    }

    // a calendar or Now Playing panel placed or taken away starts or stops the phone's feed for it
    apply_phone_feeds(false);
}

/**
 * @brief Tick callback: repaint the slots and fire the hourly vibe.
 *
 * vibe_hourly buzzes once per hour however many tickers land in minute 0, and stays silent during
 * quiet time and for VIBE_NONE. On a .beats clock the hour tick time_cfg asks for is what lands it
 * there. The SDK sends no hour tick for the hour the clocks repeat in autumn, so on a .beats clock
 * that hour buzzes only when a beat lands in its minute 0. Catching the rest would take the minute
 * tick, sixty wakes an hour all year for one buzz a year.
 */
static void on_time_tick(void)
{
    // in Day / Night / Quiet mode the frame theme can change with the hour, so reload it if it moved
    stardate_refresh_theme();

    engine_mark_dirty();
    vibe_hourly(time_store_tm(), settings_u8(SETTING_HOURLY_VIBE));
}

/**
 * @brief Health store callback: repaint the slots and check the daily goals.
 *
 * The store has one subscriber slot, so the goal buzz rides on the repaint. vibe_goal buzzes each
 * goal once a day, so a call on every reading costs little.
 */
static void on_health_changed(void)
{
    engine_mark_dirty();
    vibe_goal();
}

/**
 * @brief Whether persist still holds anything of the frames a watch updated from 1.21.0 kept.
 *
 * A download writes its slot's chunks in order from the first, and the table of slots only once a
 * frame is whole, so a download cut off partway leaves its first chunk and no table. Checking the
 * table and each slot's first chunk finds both, at seven checks a launch.
 */
static bool frame_cache_left(void)
{
    if (persist_exists(FRAME_CACHE_INDEX_KEY))
    {
        return true;
    }

    for (uint32_t slot = 0; slot < FRAME_CACHE_SLOTS; slot++)
    {
        if (persist_exists(FRAME_CACHE_CHUNK_BASE + slot * FRAME_CACHE_SLOT_CHUNKS))
        {
            return true;
        }
    }

    return false;
}

/**
 * @brief Deletes the frames a watch updated from 1.21.0 still keeps in persist, which can take up to
 * 48 KB of it.
 *
 * Each slot goes from its last chunk back to its first, and the table of slots goes last of all. A
 * reset partway through leaves what frame_cache_left looks for, so the next launch finishes the job.
 */
static void clear_frame_cache(void)
{
    if (!frame_cache_left())
    {
        return;
    }

    for (uint32_t slot = 0; slot < FRAME_CACHE_SLOTS; slot++)
    {
        uint32_t first = FRAME_CACHE_CHUNK_BASE + slot * FRAME_CACHE_SLOT_CHUNKS;

        for (uint32_t key = first + FRAME_CACHE_SLOT_CHUNKS; key-- > first;)
        {
            persist_delete(key);
        }
    }

    persist_delete(FRAME_CACHE_INDEX_KEY);
}

static void init(void)
{
    settings_init(lcars_settings_schema());

    clear_frame_cache();

    // each store owns its own source. init starts it (live) or seeds it. dev mode seeds
    // every store from a fixed fixture (live=false) for deterministic screenshots, and this
    // face's own walks seed their readings over it
    if (!dev_seed_stores())
    {
        system_store_init((SystemConfig){.live = true, .vibe = vibe_bt_transition}, NULL);
        s_health = health_cfg();
        s_health_live = true;
        health_store_init(s_health, NULL);
        apply_phone_feeds(true);
        time_store_init(time_cfg(), NULL);
        weather_store_init((WeatherConfig){.live = true, .poll_min = WEATHER_POLL_MIN,
                                           .persist_key = WEATHER_STORE_KEY}, NULL);
        location_store_init((LocationConfig){.live = true,
                                             .persist_key = LOCATION_STORE_KEY}, NULL);
    }
    lcars_dev_seed_stores();

    // health_store_init reads the totals without calling back, so the goals are checked once here,
    // after both the health and time stores are up. without it a relaunch close to a goal sees the
    // goal already past on its first check, and that day's buzz is lost
    vibe_goal();

    s_window = window_create();
    stardate_setup(s_window);              // fonts + frame + overlays
    engine_init(s_window, stardate_build); // build the slot layers over the frame
    window_stack_push(s_window, true);

    // any store change repaints all slots. the time tick also drives the hourly vibe, and a health
    // reading the goal buzz
    time_store_subscribe(on_time_tick);
    health_store_subscribe(on_health_changed);
    calendar_store_subscribe(engine_mark_dirty);
    music_store_subscribe(engine_mark_dirty);
    phone_store_subscribe(engine_mark_dirty);
    weather_store_subscribe(engine_mark_dirty);
    location_store_subscribe(engine_mark_dirty);
    system_store_subscribe(engine_mark_dirty);

    // weather_store + location_store own their channels. main only wires settings
    appmessage_on_settings_changed(on_settings_changed);
    appmessage_open(INBOX_SIZE);

    // dev mode only: force the theme then paint the fixture then subscribe the tap walk
    dev_start(stardate_apply_theme);
    lcars_dev_start(stardate_apply_theme);

    FRAME_LOG("frames: heap %d free after launch", (int)heap_bytes_free());
}

static void deinit(void)
{
    dev_stop();
    lcars_dev_stop();
    system_store_deinit();
    music_store_deinit();
    engine_deinit();
    stardate_teardown();
    window_destroy(s_window);
}

int main(void)
{
    init();
    app_event_loop();
    deinit();
}
