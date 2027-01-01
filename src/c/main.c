/**
 * @file main.c
 * @brief stardate-emery entry point: wires services to their stores and drives the slot
 * engine directly (no shell).
 */
#include <pebble.h>

#include "anim/anim.h"
#include "health/goal_latch.h"
#include "health/goals.h"
#include "io/appmessage/appmessage.h"
#include "ui/engine/engine.h"
#include "ui/readouts.h"
#include "io/stores/calendar_store.h"
#include "io/stores/health_store.h"
#include "io/stores/music_store.h"
#include "io/stores/phone_store.h"
#include "io/stores/crypto_store.h"
#include "io/stores/location_store.h"
#include "io/stores/readings_store.h"
#include "io/stores/stock_store.h"
#include "io/stores/system_store.h"
#include "io/stores/time_store.h"
#include "io/stores/weather_store.h"
#include "dev/dev.h"
#include "frame/draw_log.h"
#include "layout.h"
#include "look.h"
#include "ops/ops.h"
#include "ops/ops_quotes.h"
#include "ops/plugin_slots.h"
#include "persist_keys.h"
#include "system/settings/settings.h"
#include "system/settings/setting_values.h"
#include "settings_schema.h"
#include "system/vibe/vibe.h"

// weather polls the phone this often
#define WEATHER_POLL_MIN 30

// the calendar polls the phone this often while a calendar panel shows it
#define CALENDAR_POLL_MIN 30

// the stock and crypto stores ask the phone this often while a panel shows them. the plugin sends each
// change by itself, so this is only a long fallback
#define QUOTES_POLL_MIN 60

// how often the watch takes a burst of beat gaps while an HRV panel is placed, in seconds. a burst holds the
// heart rate sensor on for up to 90 seconds, so a shorter one costs battery
#define HRV_PERIOD_S 300

// the inbox the phone's messages land in. a save sends every key on the settings page, at 7 bytes a key
// plus its value: 80 keys come to about 560 bytes, and the longest values are the goal buzz patterns at
// 186, the panel lists and the two setup codes at about 280, and the Plugin panels' places at 145 and
// their kept copy at up to 1 KB. the saved setups library and the panel library stay on the phone. that
// comes to about 2.7 KB, and a full readings strip is about 1.4 KB, so 4096 leaves room to spare
#define INBOX_SIZE 4096

static Window *s_window;

// the health store's rules as last started, so a settings change only restarts it when a chart
// panel came or went. false while the dev fixture seeds the stores, which a restart would undo
static HealthConfig s_health;
static bool s_health_live;

// whether the calendar, music, phone, stock, and crypto stores were last started live
static bool s_calendar_live;
static bool s_music_live;
static bool s_phone_live;
static bool s_stock_live;
static bool s_crypto_live;

/** @brief Whether a panel that shows what is playing is placed. */
static bool music_shown(void)
{
    return stardate_ops_placed(OPS_WIDE_MUSIC) || stardate_ops_placed(OPS_FULL_MUSIC);
}

/** @brief Whether a panel or a rail gauge shows the phone's battery. */
static bool phone_shown(void)
{
    return stardate_ops_placed(OPS_PHONE_BATTERY) || stardate_gauge_placed(OPS_PHONE_BATTERY);
}

/// the size the Plugin panels draw a plugin's icon at, the size of the single readouts' glyphs
#define PLUGIN_ICON_SIDE 14

/**
 * @brief The readings store's rules for the Plugin panels any look places.
 *
 * The store is always live, even with no panel placed. Its mask then says it shows nothing, so the phone
 * ends a subscription an earlier save asked for and asks the wearer for no permission. The mask holds
 * the slots of every panel the day look, the Night setup, and the Quiet Time setup show, since those are
 * the only looks that reach the watch.
 *
 * @return The store's rules.
 */
static ReadingsConfig readings_cfg(void)
{
    uint8_t shapes[PLUGIN_IDS_NUMBERS] = {0};
    stardate_plugin_shapes(shapes);

    ReadingsPanels panels;
    readings_panels_read(settings_plugin_panels(), &panels);

    ReadingsPanelSlots slots = plugin_slots(shapes, &panels);

    return (ReadingsConfig){.live = true, .mask = slots.mask, .icon_size = GSize(PLUGIN_ICON_SIDE, PLUGIN_ICON_SIDE),
                            .iconless = readings_panel_slots_iconless(&slots)};
}

/**
 * @brief Starts the calendar, music, phone, stock, and crypto stores live only while something on the
 * face shows them, and again when a save adds the first one or takes the last one off. Hands the readings
 * store the slots the placed Plugin panels read.
 *
 * A live calendar store asks the phone for the agenda every half hour, a live music store has the
 * phone send every change of track, a live phone store has it send the phone's battery as it moves,
 * and a live stock or crypto store has it send each quote the plugin moves. With nothing showing them,
 * each would only wake the watch for nothing. A music, phone, stock, or crypto store started not live
 * tells the phone so, and the phone stops sending.
 *
 * "Showing" counts every look the watch can wear, the Night and Quiet Time setups as well as the day
 * look. A feed then runs by day for a panel only the Night setup shows, which costs a few wakes an hour.
 * Starting it only when night comes would leave that panel empty until its first reading arrived, and
 * the agenda half an hour behind.
 *
 * @param first True at launch, when both start whatever they were before.
 */
static void apply_phone_feeds(bool first)
{
    if (!s_health_live)
    {
        return;
    }

    bool calendar_live = stardate_source_placed(ANIM_SOURCE_CALENDAR);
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

    bool stock_live = stardate_source_placed(ANIM_SOURCE_STOCKS);
    if (first || stock_live != s_stock_live)
    {
        s_stock_live = stock_live;
        stock_store_init((StockConfig){.live = stock_live, .poll_min = QUOTES_POLL_MIN,
                                       .persist_key = STOCK_STORE_KEY}, NULL);
    }

    bool crypto_live = stardate_source_placed(ANIM_SOURCE_CRYPTO);
    if (first || crypto_live != s_crypto_live)
    {
        s_crypto_live = crypto_live;
        crypto_store_init((CryptoConfig){.live = crypto_live, .poll_min = QUOTES_POLL_MIN,
                                         .persist_key = CRYPTO_STORE_KEY}, NULL);
    }

    // a save hands the store its rules every time, and it does nothing when the mask and the icon size
    // are unchanged
    if (first)
    {
        readings_store_init(readings_cfg(), NULL);
    }
    else
    {
        readings_store_reconfigure(readings_cfg());
    }
}

/** @brief Whether any heart rate variability panel is placed. */
static bool hrv_placed(void)
{
    // the HRV panels sit together in the catalogue. one added later goes at its end, outside this run
    for (uint8_t id = OPS_HRV; id <= OPS_FULL_HRV_TUNING; id++)
    {
        if (stardate_ops_placed(id))
        {
            return true;
        }
    }

    return false;
}

/**
 * @brief The health store's rules from what the ops panels show.
 *
 * An ops slot can show sleep, active minutes, calories, or distance, and the goal buzz watches all
 * but sleep, so those four are always on. Each costs a read the watch does not cache. The two hourly
 * parts only run while a chart panel draws them. The heart rate one reads the watch's minute log at
 * launch, which is real work for a panel nobody placed.
 *
 * HRV is sampled only while one of its panels is placed. A walking burst is dropped early to rest the
 * sensor, unless a panel that lists walking readings is placed. While HRV Tuning is on screen the face also
 * redraws once a second through a burst, to show it live.
 */
static HealthConfig health_cfg(void)
{
    bool step_chart = stardate_ops_placed(OPS_WIDE_STEPS) || stardate_ops_placed(OPS_FULL_STEPS) ||
                      stardate_ops_placed(OPS_TALL_STEPS_HOURS);
    // the tall heart panel shows no chart, but its range and average come from the same day of hours
    bool heart_chart = stardate_ops_placed(OPS_WIDE_HEART) || stardate_ops_placed(OPS_FULL_HEART) ||
                       stardate_ops_placed(OPS_TALL_HEART_HOURS) || stardate_ops_placed(OPS_TALL_HEART);
    bool tuning = stardate_ops_placed(OPS_FULL_HRV_TUNING);

    return (HealthConfig){
        .live = true,
        .hrv_period_sec = hrv_placed() ? HRV_PERIOD_S : 0,
        .hrv_still_mg = (uint16_t)lcars_hrv_still_mg(),
        .hrv_walk_steps = (uint16_t)lcars_hrv_walk_steps(),
        .hrv_settle_gaps = (uint16_t)lcars_hrv_settle_gaps(),
        .hrv_count = (HrvCount)lcars_hrv_count(),
        .hrv_keep_all = tuning || stardate_ops_placed(OPS_WIDE_HRV_RECENT) || stardate_ops_placed(OPS_TALL_HRV_STATES),
        .hrv_live_redraw = stardate_ops_shows(OPS_FULL_HRV_TUNING),
        .hrv_persist_key = HRV_STORE_KEY,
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
 * @brief Hands the store the HRV rules for the settings and the look on show. It leaves the store running,
 * since a restart would drop the burst being held.
 */
static void apply_hrv_rules(void)
{
    if (!s_health_live)
    {
        return;
    }

    HealthConfig health = health_cfg();

    health_store_set_hrv_rules(health.hrv_still_mg, health.hrv_walk_steps, health.hrv_settle_gaps,
                               health.hrv_count, health.hrv_keep_all, health.hrv_live_redraw);
}

/**
 * @brief The time-store rules from the current settings. The cadence follows what is on screen.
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

    return (TimeConfig){
        .live = true,
        .minute_tick = !clock_beats,  // .beats replaces the clock, and only the clock
        .beats = clock_beats || stardate_ops_shows_beats() || date_beats,
    };
}

static bool next_event_moved(void);
#if FRAME_LOG_ON
static void log_persist(void);
#endif

/**
 * @brief Redraw after a settings change: re-theme, rebuild the slots, and re-arm the ticker and the
 * stores for the panels on show.
 *
 * @param time_or_date_changed True if a time or date format changed (unused: a rebuild re-pulls
 * every readout anyway, and the ticker is re-armed on every change).
 */
static void on_settings_changed(bool time_or_date_changed)
{
    // the Night and Quiet Time setups may have changed, so read them again and put on the look the
    // hour calls for before the frame and the rebuild below use it
    look_switch_load();
    look_switch_sync();

    // swap the frame bitmap then rebuild so the slots repaint. the rebuild re-pulls every
    // readout covering a steps-mode / unit / format change
    stardate_apply_theme();
    engine_rebuild();

    time_store_reconfigure(time_cfg());  // on every change, since the formats and the panels pick it

    // a chart panel placed or taken away starts or stops the hourly part behind it
    HealthConfig health = health_cfg();
    if (s_health_live && (health.step_history != s_health.step_history || health.hr_day != s_health.hr_day))
    {
        s_health = health;
        health_store_init(s_health, NULL);
    }
    else if (s_health_live)
    {
        apply_hrv_rules();
        health_store_set_hrv_period(health.hrv_period_sec);
    }

    // a calendar, Now Playing, phone, stock, or crypto panel placed or taken away starts or stops the
    // phone's feed for it
    apply_phone_feeds(false);

    // a calendar store just started has its saved agenda back without calling back, so note its next
    // event now, or the first reply would blink for an event that was already there. the same goes for
    // the quotes a stock or crypto store just started has back
    next_event_moved();
    ops_quotes_turned(OPS_QUOTES_STOCK);
    ops_quotes_turned(OPS_QUOTES_CRYPTO);

    anim_enable(lcars_anim(), false);

#if FRAME_LOG_ON
    log_persist();
#endif
}

/**
 * @brief Sets the time store up again for the look on show, from a timer of its own.
 *
 * A look swap lands on a tick, and that tick can be a .beats one. Reconfiguring from inside it lets the
 * .beats timer set itself again after the reconfigure stopped it, so a look with no .beats reading would
 * keep the watch waking every 86.4 seconds. Waiting for the tick to finish costs nothing a wearer sees.
 *
 * @param data Unused.
 */
static void reconfigure_time(void *data)
{
    (void)data;
    time_store_reconfigure(time_cfg());
}

/**
 * @brief Puts on the look night or Quiet Time calls for. A new look can be a new layout, panels, or
 * clock, so it rebuilds the way a settings save does. The rebuild goes first, so the old layers and
 * fonts are let go before the new frame is drawn.
 *
 * @return Whether the look on show changed.
 */
static bool put_on_look(void)
{
    if (!look_switch_sync())
    {
        return false;
    }

    engine_rebuild();
    app_timer_register(0, reconfigure_time, NULL);
    apply_hrv_rules();
    return true;
}

/**
 * @brief Tick callback: put on the look night or Quiet Time calls for and repaint the slots.
 */
static void on_time_tick(void)
{
    // night or Quiet Time can start or end with the minute, so put on its setup when it does
    put_on_look();

    // a frame that could not be drawn, such as on a heap too short at a swap, is tried again every
    // tick. with the frame already drawn this does nothing. a new frame can turn a block under a word
    // from light to dark, so it builds the face again for the words to read its colours
    if (stardate_apply_theme())
    {
        engine_rebuild();
    }

    anim_rebuilt();

    engine_mark_dirty();

    // the digits that just changed, for the minute change, measured after any theme swap so their
    // place and colour are the ones now on screen
    AnimClockBox changed[ANIM_CLOCK_BOXES];
    anim_minute(changed, stardate_clock_changed(changed, anim_minute_on()));
}

/// how fresh a weather reading has to be for its callback to count as one that just landed, rather
/// than the store repainting an old one, such as after a units change
#define WEATHER_FRESH_S 10

/// the goals met so far today, for the panel blink. it keeps its own marks rather than the goal buzz's,
/// so the blink still plays with the buzz set to None
static GoalLatch s_goal_blink = GOAL_LATCH_EMPTY;

/// when the weather reading on show was taken, so a callback that only repaints it does not blink
static time_t s_weather_taken;

/// the next event as last seen, so a calendar reading only blinks when it really moved
static time_t s_next_start;
static char s_next_title[CAL_TITLE_LEN];

/**
 * @brief A goal's target, or 0 when the face keeps no such goal.
 *
 * @param id The goal's setting.
 * @param lookup Turns the setting's pick into a target.
 * @return The target.
 */
static int goal_target(SettingId id, int (*lookup)(uint8_t index))
{
    return settings_enum_count(id) ? lookup(settings_u8(id)) : 0;
}

/**
 * @brief Which goals were met since the last look, as AnimSource bits.
 *
 * The first look of a day only marks what is already met, so a launch late in the day does not
 * blink every goal panel at once.
 *
 * @return The goals just met, or ANIM_SOURCE_NONE.
 */
static uint8_t goals_just_met(void)
{
    const int readings[GOAL_LATCH_COUNT] = {
        [GOAL_LATCH_STEPS] = health_store_steps(),
        [GOAL_LATCH_CALORIES] = health_store_calories(),
        [GOAL_LATCH_DISTANCE] = health_store_distance_m(),
        [GOAL_LATCH_ACTIVE] = health_store_active_min(),
    };
    const int targets[GOAL_LATCH_COUNT] = {
        [GOAL_LATCH_STEPS] = goal_target(SETTING_GOAL_STEPS, goals_steps),
        [GOAL_LATCH_CALORIES] = goal_target(SETTING_GOAL_CALORIES, goals_calories),
        [GOAL_LATCH_DISTANCE] = goal_target(SETTING_GOAL_DISTANCE, goals_distance_m),
        [GOAL_LATCH_ACTIVE] = goal_target(SETTING_GOAL_ACTIVE, goals_active_min),
    };
    uint8_t met = goal_latch_update(&s_goal_blink, time_store_tm()->tm_yday, readings, targets);
    uint8_t sources = ANIM_SOURCE_NONE;

    if (met & GOAL_LATCH_BIT(GOAL_LATCH_STEPS))
    {
        sources |= ANIM_SOURCE_STEP_GOAL;
    }

    if (met & GOAL_LATCH_BIT(GOAL_LATCH_CALORIES))
    {
        sources |= ANIM_SOURCE_CALORIE_GOAL;
    }

    if (met & GOAL_LATCH_BIT(GOAL_LATCH_DISTANCE))
    {
        sources |= ANIM_SOURCE_DISTANCE_GOAL;
    }

    if (met & GOAL_LATCH_BIT(GOAL_LATCH_ACTIVE))
    {
        sources |= ANIM_SOURCE_ACTIVE_GOAL;
    }

    return sources;
}

/**
 * @brief Health store callback: repaint the slots, check the daily goals, and blink a goal just met.
 *
 * The store has one subscriber slot, so the goal buzz rides on the repaint. vibe_goal buzzes each
 * goal once a day, so a call on every reading costs little.
 */
static void on_health_changed(void)
{
    engine_mark_dirty();
    vibe_goal();
    anim_blink(goals_just_met());
}

/**
 * @brief Weather store callback: put on the look the sun's new times call for, repaint the slots, and
 * blink the weather panels for a reading that just landed.
 */
static void on_weather_changed(void)
{
    // a sunset that arrives in the evening can mean night has already begun, so the Night setup goes
    // on now rather than at the next minute. a new frame can turn a block under a word from light to
    // dark, so the face is built again for the words to read its colours, as on the tick
    if (put_on_look())
    {
        if (stardate_apply_theme())
        {
            engine_rebuild();
        }

        anim_rebuilt();
    }

    engine_mark_dirty();

    int age = weather_store_age_s();

    if (age < 0 || age >= WEATHER_FRESH_S)
    {
        return;
    }

    // the store also calls back to repaint a reading it already has, such as after a units change.
    // the taken time only moves for a new one, give or take a second of rounding
    time_t taken = time(NULL) - age;

    if (taken > s_weather_taken + 1)
    {
        s_weather_taken = taken;
        anim_blink(ANIM_SOURCE_WEATHER);
    }
}

/**
 * @brief The next event the panels show, the first that has not ended yet.
 *
 * @return The event, or NULL when none is left.
 */
static const CalendarEvent *next_event(void)
{
    const CalendarStrip *strip = calendar_store_strip();
    time_t now = time(NULL);

    for (uint8_t index = 0; index < strip->count; index++)
    {
        if (strip->event[index].end > now)
        {
            return &strip->event[index];
        }
    }

    return NULL;
}

/**
 * @brief Remember the next event, and say whether it moved since the last look.
 *
 * An agenda with nothing left in it is no new event, so it reads as false and the event from before
 * is kept. The same list coming back after a moment empty then blinks nothing.
 *
 * @return True when the next event is another one, or its time or name changed.
 */
static bool next_event_moved(void)
{
    const CalendarEvent *next = next_event();

    if (!next)
    {
        return false;
    }

    bool moved = next->start != s_next_start || strncmp(next->title, s_next_title, sizeof(s_next_title)) != 0;

    s_next_start = next->start;
    strncpy(s_next_title, next->title, sizeof(s_next_title) - 1);
    s_next_title[sizeof(s_next_title) - 1] = '\0';

    return moved;
}

/** @brief Calendar store callback: repaint the slots, and blink the calendar panels when the next event moved. */
static void on_calendar_changed(void)
{
    engine_mark_dirty();

    if (next_event_moved())
    {
        anim_blink(ANIM_SOURCE_CALENDAR);
    }
}

/**
 * @brief Stock store callback: repaint the slots, and blink the stock panels when a quote turned.
 *
 * The plugin sends each change of price, so a blink on every reply would blink all day. Only a quote
 * that starts rising or falling, or whose status changes, blinks.
 */
static void on_stocks_changed(void)
{
    engine_mark_dirty();

    if (ops_quotes_turned(OPS_QUOTES_STOCK))
    {
        anim_blink(ANIM_SOURCE_STOCKS);
    }
}

/** @brief Crypto store callback: repaint the slots, and blink the crypto panels when a pair turned. */
static void on_crypto_changed(void)
{
    engine_mark_dirty();

    if (ops_quotes_turned(OPS_QUOTES_CRYPTO))
    {
        anim_blink(ANIM_SOURCE_CRYPTO);
    }
}

/**
 * @brief The phone link came up or dropped. Buzz as Vibrate on Connect says when it comes up, and play
 * Red Alert when it drops.
 *
 * The face has no buzz on a drop, since the watch's own vibration settings have one.
 *
 * @param connected True when the link just came up.
 */
static void on_bluetooth_changed(bool connected)
{
    if (connected)
    {
        vibe_choice(settings_u8(SETTING_BLUETOOTH_VIBE_CONNECT));
    }
    else
    {
        anim_red_alert();
    }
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

#if FRAME_LOG_ON
/**
 * @brief Logs how much of persist each key the face and the framework keep takes, and the cap the watch
 * gives the app, for checking the allowance on a real watch. Only a dev build or one with FRAMES_LOG set
 * has it.
 */
static void log_persist(void)
{
    static const uint16_t keys[] = {
        LCARS_SETTINGS_KEY, LCARS_GOALS_KEY, LCARS_ANIM_LAST_KEY, LCARS_ROLES_KEY,
        SETTINGS_PANELS_FIRST_KEY, SETTINGS_PANELS_FIRST_KEY + 1, SETTINGS_PANELS_FIRST_KEY + 2,
        SETTINGS_PANELS_FIRST_KEY + 3, SETTINGS_PANELS_FIRST_KEY + 4,
        CRYPTO_STORE_KEY, SETTINGS_PLUGIN_SOURCE_KEY, HRV_STORE_KEY, CALENDAR_STORE_KEY, HEALTH_STORE_KEY,
        LOCATION_STORE_KEY, STOCK_STORE_KEY, WEATHER_STORE_KEY,
    };
    int total = 0;

    for (size_t index = 0; index < ARRAY_LENGTH(keys); index++)
    {
        // a key with nothing saved reads as a negative status rather than a size
        int size = persist_exists(keys[index]) ? persist_get_size(keys[index]) : 0;

        total += size > 0 ? size : 0;
        FRAME_LOG("persist: key %d holds %d bytes", (int)keys[index], size);
    }

    FRAME_LOG("persist: %d bytes in all, of %d the watch allows", total, (int)persist_get_max_size());
}
#endif

/**
 * @brief The dev walks' hook before each rebuild. A step can set the Night or Quiet Time setup and pin
 * the clock past sunset, so it reads the setups again and puts on the look that clock calls for before
 * the frame loads.
 */
static void dev_apply_look(void)
{
    look_switch_load();
    look_switch_sync();
    stardate_apply_theme();
}

static void init(void)
{
    settings_init(lcars_settings_schema());

    // the setups are read now, since the feeds below start for every look the watch can wear. which
    // one is on show waits for the clock and the weather, further down
    look_switch_load();

    clear_frame_cache();

    // each store owns its own source. init starts it (live) or seeds it. dev mode seeds
    // every store from a fixed fixture (live=false) for deterministic screenshots, and this
    // face's own walks seed their readings over it
    if (!dev_seed_stores())
    {
        system_store_init((SystemConfig){.live = true, .vibe = on_bluetooth_changed}, NULL);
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
    // the blink's own marks take the goals already met the same way, and the next event and the quotes
    // are noted, so none of them blinks for what was already there at launch
    goals_just_met();
    next_event_moved();
    ops_quotes_turned(OPS_QUOTES_STOCK);
    ops_quotes_turned(OPS_QUOTES_CRYPTO);

    int weather_age = weather_store_age_s();

    if (weather_age >= 0)
    {
        s_weather_taken = time(NULL) - weather_age;
    }

    // the time store reads 00:00 until it starts, which would always pick night, so the look is only
    // put on now. a setup with another clock or a .beats panel needs the ticker set up for it
    if (look_switch_sync())
    {
        time_store_reconfigure(time_cfg());
        apply_hrv_rules();
    }

    s_window = window_create();
    stardate_setup(s_window);              // fonts + frame + overlays
    engine_init(s_window, stardate_build); // build the slot layers over the frame
    window_stack_push(s_window, true);

    // any store change repaints all slots. a health reading also drives the goal buzz
    time_store_subscribe(on_time_tick);
    health_store_subscribe(on_health_changed);
    calendar_store_subscribe(on_calendar_changed);
    music_store_subscribe(engine_mark_dirty);
    // every slot of this face repaints on any change, so a reading needs no tag of its own, and a time a
    // Plugin panel shows turns into a weekday on the minute tick's repaint
    readings_store_subscribe(engine_mark_dirty);
    phone_store_subscribe(engine_mark_dirty);
    stock_store_subscribe(on_stocks_changed);
    crypto_store_subscribe(on_crypto_changed);
    weather_store_subscribe(on_weather_changed);
    location_store_subscribe(engine_mark_dirty);
    system_store_subscribe(engine_mark_dirty);

    // weather_store + location_store own their channels. main only wires settings
    appmessage_on_settings_changed(on_settings_changed);
    appmessage_open(INBOX_SIZE);

    // the switchboard comes last, so the opening burst paints over a face that is all there
    anim_init(window_get_root_layer(s_window), &(AnimHooks){
        .repaint = engine_mark_dirty,
        .clock_boxes = stardate_clock_boxes,
        .accent = stardate_accent,
        .frame_colour = stardate_frame_colour,
    });
    anim_enable(lcars_anim(), true);

    // dev mode only: force the theme then paint the fixture then subscribe the tap walk
    dev_start(dev_apply_look);
    lcars_dev_start(dev_apply_look);

    FRAME_LOG("frames: heap %d free after launch", (int)heap_bytes_free());
#if FRAME_LOG_ON
    log_persist();
#endif
}

static void deinit(void)
{
    anim_deinit();
    dev_stop();
    lcars_dev_stop();
    system_store_deinit();
    // the watch keeps sampling beat gaps for an hour after the face closes unless it is told to stop
    health_store_deinit();
    music_store_deinit();
    readings_store_deinit();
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
