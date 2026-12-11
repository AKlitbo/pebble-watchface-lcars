/**
 * @file anim.c
 * @brief The wake burst and what starts one, Red Alert, and the panel blink.
 *
 * @ingroup watchface-lcars
 */
#include "anim/anim.h"

#include "io/stores/system_store.h"
#include "ops/ops.h"
#include "persist_keys.h"

/**
 * @addtogroup watchface-lcars
 * @{
 */

static AnimConfig s_config;
static AnimHooks s_hooks;

static uint8_t s_tick;     ///< the wake burst's frame, from 1 up during a burst and 0 when still
static AppTimer *s_timer;  ///< steps the wake burst

static Layer *s_root;          ///< the window's root, which the effects layer is put back on top of
static Layer *s_fx_layer;      ///< sits over everything and changes what is already drawn, for the clock and Red Alert
static bool s_red_on;          ///< the screen is red right now
static uint8_t s_reds[64];     ///< the red each of the 64 colours turns, by its colour bits
static uint8_t s_red_phase;    ///< the Red Alert step, red on the even ones
static AppTimer *s_red_timer;  ///< steps Red Alert

static AnimClockBox s_beam_boxes[ANIM_CLOCK_BOXES];  ///< the clock's digits the wake burst beams in
static uint8_t s_beam_count;                  ///< how many of s_beam_boxes hold a box

static AnimClockBox s_minute_boxes[ANIM_CLOCK_BOXES];  ///< the digits that just changed
static uint8_t s_minute_count;                  ///< how many of s_minute_boxes hold a box
static GColor s_minute_colours[ANIM_CLOCK_BOXES];  ///< the colour each box blinks and scans in
static uint8_t s_minute_phase;                  ///< the minute effect's step
static AppTimer *s_minute_timer;                ///< steps the minute effect

static uint8_t s_blink_sources;  ///< the AnimSource bits blinking now
static uint8_t s_blink_phase;    ///< the blink step, lit on the even ones
static AppTimer *s_blink_timer;  ///< steps the blink

#if !DEV_MODE
static bool s_watching;        ///< watching for the face coming into view and for s_watched
static AnimTrigger s_watched;  ///< the trigger being watched for while s_watching
static bool s_focused = true;  ///< the face is the one on screen, rather than covered by a notification
static int64_t s_opened_ms;    ///< when the launch played the opening burst, or 0 for none
static bool s_listening;       ///< sampling the accelerometer
static bool s_looking;         ///< counted as looking, until the watch tilts past the wider window
static uint8_t s_held;         ///< readings in a row towards going in, or towards coming out once looking
static AppTimer *s_resume;     ///< looks again after Quiet Time or a low battery paused the sampling
#endif

/**
 * @brief Whether the watch wants the face left still right now.
 *
 * @return True during Quiet Time, and on a low battery that is not charging while the Low Battery
 * switch is on.
 */
static bool keep_still(void)
{
    // the SDK asks faces to hold back from anything disturbing while Quiet Time is on
    if (quiet_time_is_active())
    {
        return true;
    }

    return s_config.skip_low_battery && system_store_battery() <= ANIM_LOW_BATTERY && !system_store_charging();
}

/** @brief Repaint the panels, once anim_init has said how. */
static void repaint(void)
{
    if (s_hooks.repaint)
    {
        s_hooks.repaint();
    }
}

/**
 * @brief Put the effects layer back on top and ask for a repaint.
 *
 * A rebuild of the panels adds their layers over it, so it goes back on top before each effect starts.
 *
 * @param raise True as an effect starts, false for its later steps.
 */
static void fx_dirty(bool raise)
{
    if (!s_fx_layer)
    {
        return;
    }

    if (raise)
    {
        layer_remove_from_parent(s_fx_layer);
        layer_add_child(s_root, s_fx_layer);
    }

    layer_mark_dirty(s_fx_layer);
}

// --- the wake burst ---

#if !DEV_MODE
/**
 * @brief Move the burst on a frame, or end it, and repaint.
 *
 * The next frame is booked before the repaint, so a slow paint eats into the gap rather than
 * stretching the burst. A paint that runs past the gap is not doubled up, since the SDK drops a
 * second repaint request while one is still waiting.
 *
 * @param data Unused.
 */
static void on_frame(void *data)
{
    s_tick++;

    if (s_tick >= ANIM_TICKS)
    {
        s_tick = 0;
        s_timer = NULL;
    }
    else
    {
        s_timer = app_timer_register(ANIM_FRAME_MS, on_frame, NULL);
    }

    repaint();
}

#endif

/** @brief End any burst where it stands and put the counter back on the still frame, with no repaint. */
static void stop_burst(void)
{
    if (s_timer)
    {
        app_timer_cancel(s_timer);
        s_timer = NULL;
    }

    s_tick = 0;
}

#if !DEV_MODE
/** @brief Cut a running burst short and repaint, so the still frame is what stays on screen. */
static void end_burst(void)
{
    bool running = s_timer || s_tick;

    stop_burst();

    if (running)
    {
        repaint();
    }
}

/**
 * @brief Whether the How Often pick lets a burst play now, and if so mark now as the last one.
 *
 * The last burst's time is saved, since the face starts afresh every time it opens and Opening the
 * Face is one of the things that plays a burst. A save happens only for a burst that plays under a
 * gap, so at most four an hour, and none at all on Every Time.
 *
 * @return True when the burst may play.
 */
static bool take_turn(void)
{
    static const int32_t gaps[ANIM_OFTEN_COUNT] = {0, 15 * 60, 60 * 60};
    int32_t gap = gaps[s_config.often < ANIM_OFTEN_COUNT ? s_config.often : ANIM_OFTEN_ALWAYS];

    if (gap == 0)
    {
        return true;
    }

    int32_t now = (int32_t)time(NULL);
    int32_t last = persist_exists(LCARS_ANIM_LAST_KEY) ? persist_read_int(LCARS_ANIM_LAST_KEY) : 0;

    // a clock set back leaves the last burst in the future. that counts as long enough ago
    if (last <= now && now - last < gap)
    {
        return false;
    }

    persist_write_int(LCARS_ANIM_LAST_KEY, now);
    return true;
}

/**
 * @brief Start a wake burst, unless one is already running, nothing would move, or the watch should
 * be left still.
 *
 * The first frame is painted straight away, so the face never shows a frame of full bars before they
 * empty.
 *
 * @param preview True for the burst a settings save plays, which ignores How Often and leaves the
 * saved time alone, so the wearer sees their picks straight away.
 */
static void start_burst(bool preview)
{
    if (s_timer || !(s_config.bars || s_config.charts || s_config.beam) || keep_still() ||
        (!preview && !take_turn()))
    {
        return;
    }

    s_tick = 1;
    s_timer = app_timer_register(ANIM_FRAME_MS, on_frame, NULL);

    // the clock's place is read as the burst starts, since a save can move it
    s_beam_count = s_config.beam && s_hooks.clock_boxes ? s_hooks.clock_boxes(s_beam_boxes) : 0;

    if (s_beam_count)
    {
        fx_dirty(true);
    }

    repaint();
}

#endif

/**
 * @brief How far the burst has got, eased so it slows as it lands.
 *
 * @return 0 to 1000, where the first frame is 0 and the still frame is 1000.
 */
static int burst_progress(void)
{
    if (s_tick == 0)
    {
        return 1000;
    }

    int linear = (s_tick - 1) * 1000 / (ANIM_TICKS - 2);
    int left = 1000 - (linear > 1000 ? 1000 : linear);

    // an ease out of the cube, so the bars race out and then settle onto their reading
    return 1000 - left * left / 1000 * left / 1000;
}

int anim_bars_fill(void)
{
    return s_config.bars ? burst_progress() : 1000;
}

int anim_chart_grow(int column, int count)
{
    if (!s_config.charts || s_tick == 0 || count < 1)
    {
        return 1000;
    }

    // each column starts a little after the one to its left. the last starts at WAVE and takes the
    // rest of the burst to grow, so every column lands by the final frame
    enum { WAVE = 450, GROW = 1000 - WAVE };
    int linear = (s_tick - 1) * 1000 / (ANIM_TICKS - 2);
    int start = column * WAVE / count;
    int grown = (linear - start) * 1000 / GROW;

    if (grown <= 0)
    {
        return 0;
    }

    if (grown >= 1000)
    {
        return 1000;
    }

    int left = 1000 - grown;
    return 1000 - left * left / 1000 * left / 1000;
}

#if !DEV_MODE
/** @brief The clock to the millisecond, for telling the launch's own focus event apart. */
static int64_t now_ms(void)
{
    time_t seconds;
    uint16_t ms;

    time_ms(&seconds, &ms);
    return (int64_t)seconds * 1000 + ms;
}

static void listen(bool on);

/**
 * @brief Whether one reading has the watch tilted between two angles.
 *
 * The screen has to face up, and the tilt along the 12 to 6 line has to sit between the two
 * angles, given as their sines squared in thousandths, such as ANIM_LOOK_MIN_SIN2 and
 * ANIM_LOOK_MAX_SIN2. The tilt is measured against the whole pull of gravity rather than a fixed
 * 1000, so a reading taken mid-swing reads about the same as one held still. Squaring the sines saves
 * a square root, which the watch has no cheap way to do.
 *
 * @param x The reading across the screen, in thousandths of a g.
 * @param y The reading along the 12 to 6 line. It goes negative as 12 rises.
 * @param z The reading out of the screen. It goes negative as the screen faces up.
 * @param min_sin2 The flattest tilt, as its sine squared in thousandths.
 * @param max_sin2 The steepest tilt, the same way.
 * @return True inside the window.
 */
static bool tilted_between(int32_t x, int32_t y, int32_t z, int32_t min_sin2, int32_t max_sin2)
{
    if (z >= 0 || y >= 0)
    {
        return false;
    }

    int64_t all = (int64_t)x * x + (int64_t)y * y + (int64_t)z * z;
    int64_t along = (int64_t)y * y * 1000;

    return along >= all * min_sin2 && along <= all * max_sin2;
}

/**
 * @brief Quiet Time or a low battery paused the sampling. Look again a minute later.
 *
 * @param data Unused.
 */
static void on_resume(void *data)
{
    s_resume = NULL;

    if (!s_watching || s_watched != ANIM_ON_RAISE || !s_focused)
    {
        return;
    }

    if (keep_still())
    {
        s_resume = app_timer_register(ANIM_LOOK_PAUSE_MS, on_resume, NULL);
        return;
    }

    listen(true);
}

/**
 * @brief How many readings in a row inside the window a raise needs, from the Raise Delay.
 *
 * @return 2, 3, or 5 readings at 10 a second for Short, Medium, and Long. A batch only arrives every
 * half second, so the burst can land up to that much later.
 */
static uint8_t raise_hold(void)
{
    static const uint8_t holds[ANIM_RAISE_DELAY_COUNT] = {2, 3, 5};

    return holds[s_config.raise_delay < ANIM_RAISE_DELAY_COUNT ? s_config.raise_delay : ANIM_RAISE_DELAY_MEDIUM];
}

/**
 * @brief Count one reading towards starting a burst or towards leaving the window.
 *
 * Each step needs a few readings in a row rather than one, so a single jolt counts for nothing.
 * Going in takes as many readings inside the window as the Raise Delay asks for. Coming out takes ANIM_LOOK_LEAVE readings
 * past the wider one.
 *
 * @param x The reading across the screen.
 * @param y The reading along the 12 to 6 line.
 * @param z The reading out of the screen.
 */
static void take(int32_t x, int32_t y, int32_t z)
{
    if (s_looking)
    {
        bool still_in = tilted_between(x, y, z, ANIM_LOOK_LEAVE_MIN_SIN2, ANIM_LOOK_LEAVE_MAX_SIN2);

        s_held = still_in ? 0 : s_held + 1;

        if (s_held >= ANIM_LOOK_LEAVE)
        {
            s_looking = false;
            s_held = 0;
        }

        return;
    }

    if (!tilted_between(x, y, z, ANIM_LOOK_MIN_SIN2, ANIM_LOOK_MAX_SIN2))
    {
        s_held = 0;
        return;
    }

    s_held++;

    if (s_held >= raise_hold())
    {
        s_looking = true;
        s_held = 0;

        if (s_focused)
        {
            start_burst(false);
        }
    }
}

/**
 * @brief Accelerometer batch: a raise of the wrist into the viewing window starts a burst.
 *
 * Each reading counts on its own rather than as a batch average, so a raise that settles partway
 * through a batch counts from where it settled. A reading taken while the watch was buzzing breaks
 * the run, so a notification's buzz cannot shake the watch into the window. The watch has to stay in
 * the window for the Raise Delay's readings before a burst starts, so an arm swinging through it while
 * walking starts nothing. Once it has, the watch has to tilt past a wider window before another can
 * start, so holding it up near either edge plays one burst rather than one per wobble.
 *
 * Quiet Time and a low battery keep the face still anyway, so they also stop the sampling and its
 * two wakes a second. on_resume looks again once a minute, which costs far less.
 *
 * @param data The batch.
 * @param count How many samples are in it.
 */
static void on_accel(AccelData *data, uint32_t count)
{
    // a batch already on its way when the sampling stopped is dropped
    if (!s_listening)
    {
        return;
    }

    if (keep_still())
    {
        listen(false);

        if (!s_resume)
        {
            s_resume = app_timer_register(ANIM_LOOK_PAUSE_MS, on_resume, NULL);
        }

        return;
    }

    for (uint32_t i = 0; i < count; i++)
    {
        if (data[i].did_vibrate)
        {
            s_held = 0;
        }
        else
        {
            take(data[i].x, data[i].y, data[i].z);
        }
    }
}

/**
 * @brief Start or stop sampling the accelerometer for the wrist raise.
 *
 * The first batch after it starts never plays a burst, since it counts as already looking. The
 * opening burst covers the moment the face comes into view, so a watch already held up does not get
 * a second one straight after.
 *
 * @param on True to sample.
 */
static void listen(bool on)
{
    if (on == s_listening)
    {
        return;
    }

    s_listening = on;

    if (on)
    {
        s_looking = true;
        s_held = 0;
        accel_data_service_subscribe(ANIM_LOOK_SAMPLES, on_accel);
        accel_service_set_sampling_rate(ACCEL_SAMPLING_10HZ);
    }
    else
    {
        accel_data_service_unsubscribe();
    }
}

/**
 * @brief Accelerometer tap: a flick of the wrist starts a burst while the face is on screen.
 *
 * @param axis Unused.
 * @param direction Unused.
 */
static void on_flick(AccelAxisType axis, int32_t direction)
{
    if (s_focused)
    {
        start_burst(false);
    }
}

/**
 * @brief Something is about to cover the face, such as a notification. A running burst ends on its
 * still frame, so the face is still when it comes back into view.
 *
 * @param in_focus False when the face is about to be covered.
 */
static void on_will_focus(bool in_focus)
{
    if (in_focus)
    {
        return;
    }

    s_focused = false;
    end_burst();

    // nothing a raise does while the face is covered can start a burst, so the sampling rests too
    if (s_watching && s_watched == ANIM_ON_RAISE)
    {
        listen(false);
    }
}

/**
 * @brief The face came into view, at launch or with a notification closing over it. Raise to Look
 * starts sampling again.
 *
 * @param in_focus True once the face is the one on screen.
 */
static void on_did_focus(bool in_focus)
{
    if (!in_focus)
    {
        return;
    }

    s_focused = true;

    if (s_watching && s_watched == ANIM_ON_RAISE && !s_resume)
    {
        listen(!keep_still());

        if (!s_listening)
        {
            s_resume = app_timer_register(ANIM_LOOK_PAUSE_MS, on_resume, NULL);
        }
    }

    // the face coming into view at launch fires this too, just after anim_enable played the opening
    // burst. the SDK cannot say whether a launch came up under a notification, so a short window
    // tells the two apart, and the face coming back from one later still plays
    bool opening = s_opened_ms && now_ms() - s_opened_ms < ANIM_OPEN_GRACE_MS;

    s_opened_ms = 0;

    if (opening)
    {
        return;
    }

    if (s_watching)
    {
        start_burst(false);
    }
}

/**
 * @brief Start or stop watching for a trigger. The face coming into view is watched from anim_init on,
 * so s_focused stays right whatever the picks do.
 *
 * @param on True to watch.
 * @param trigger What to watch for besides the face coming into view. Only read when on.
 */
static void watch(bool on, AnimTrigger trigger)
{
    if (on == s_watching && (!on || trigger == s_watched))
    {
        return;
    }

    if (s_watching)
    {
        if (s_watched == ANIM_ON_FLICK)
        {
            accel_tap_service_unsubscribe();
        }

        listen(false);

        if (s_resume)
        {
            app_timer_cancel(s_resume);
            s_resume = NULL;
        }

        s_watching = false;
    }

    if (!on)
    {
        return;
    }

    s_watching = true;
    s_watched = trigger;

    if (trigger == ANIM_ON_FLICK)
    {
        accel_tap_service_subscribe(on_flick);
    }
    else if (trigger == ANIM_ON_RAISE)
    {
        // a save that lands while a notification covers the face leaves the sampling for the face
        // coming back into view
        listen(s_focused && !keep_still());

        if (!s_listening && s_focused)
        {
            s_resume = app_timer_register(ANIM_LOOK_PAUSE_MS, on_resume, NULL);
        }
    }
}
#endif

// --- Red Alert ---

/**
 * @brief The red a colour turns during Red Alert, picked by how bright it is.
 *
 * Black stays black, so the gaps keep reading. Everything else turns a red, the clock and the white
 * text included, with a brighter colour taking a lighter red so the frame keeps its shape and its
 * smoothed edges.
 *
 * @param colour The colour.
 * @return Its red.
 */
static GColor red_of(GColor colour)
{
    int r = colour.r;
    int g = colour.g;
    int b = colour.b;

    if (r + g + b == 0)
    {
        return colour;
    }

    // brightness out of 255, from channels that each run 0 to 3
    int light = (30 * r + 59 * g + 11 * b) * 85 / 100;

    return light > 200 ? GColorSunsetOrange
         : light > 120 ? GColorRed
         : light > 60  ? GColorDarkCandyAppleRed
         : GColorBulgarianRose;
}

/** @brief Turn everything already drawn red. Each pixel is one lookup in s_reds. */
static void paint_red(GBitmap *screen)
{
    GRect bounds = gbitmap_get_bounds(screen);

    for (int y = bounds.origin.y; y < bounds.origin.y + bounds.size.h; y++)
    {
        GBitmapDataRowInfo row = gbitmap_get_data_row_info(screen, y);

        for (int x = row.min_x; x <= row.max_x; x++)
        {
            row.data[x] = s_reds[row.data[x] & 0x3F];
        }
    }
}

/**
 * @brief A steady random number for a pixel and a step, so the sparkle holds still within a frame.
 *
 * @param x The pixel's column.
 * @param y Its row.
 * @param step The frame, or any number that picks another set.
 * @return 0 to 999.
 */
static int pixel_roll(int x, int y, int step)
{
    uint32_t h = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u + (uint32_t)step * 2246822519u;

    h = (h ^ (h >> 13)) * 1274126177u;
    return (int)((h ^ (h >> 16)) % 1000);
}

/**
 * @brief The rows of a box that are on the screen.
 *
 * @param screen The frame buffer.
 * @param box The box.
 * @param top Set to its first row on screen.
 * @param bottom Set to one past its last.
 */
static void rows_on_screen(GBitmap *screen, GRect box, int *top, int *bottom)
{
    GRect bounds = gbitmap_get_bounds(screen);

    *top = box.origin.y < bounds.origin.y ? bounds.origin.y : box.origin.y;
    *bottom = box.origin.y + box.size.h;

    if (*bottom > bounds.origin.y + bounds.size.h)
    {
        *bottom = bounds.origin.y + bounds.size.h;
    }
}

/**
 * @brief The colour bits of the frame's own pixel at a spot, for a 16 colour frame.
 *
 * @param frame The frame.
 * @param x The column.
 * @param y The row.
 * @return The low six colour bits, or 0xFF where the frame has no pixel to read.
 */
static uint8_t frame_colour(GBitmap *frame, int x, int y)
{
    GRect bounds = gbitmap_get_bounds(frame);

    if (x < bounds.origin.x || y < bounds.origin.y || x >= bounds.origin.x + bounds.size.w ||
        y >= bounds.origin.y + bounds.size.h)
    {
        return 0xFF;
    }

    const uint8_t *data = gbitmap_get_data(frame);
    const GColor *palette = gbitmap_get_palette(frame);

    // two pixels a byte, the left one in the high half
    uint8_t byte = data[y * gbitmap_get_bytes_per_row(frame) + x / 2];
    uint8_t index = x % 2 == 0 ? byte >> 4 : byte & 0x0F;

    return palette[index].argb & 0x3F;
}

/**
 * @brief Calls back once for each of a box's pixels drawn in the digits' colour, with a pointer to it.
 *
 * The box is cut to the screen first, so a clock near an edge never reaches past it. A Klingon or
 * Romulan clock sits over the frame's mesh or grid, which some themes, such as Mono, draw in the
 * clock's own colour. A pixel where the frame itself has that colour belongs to the frame, so it is
 * left alone.
 *
 * @param screen The frame buffer.
 * @param digits The box and the digits' colour.
 * @param visit Called for each pixel, with its place and the pixel.
 * @param data Handed on to visit.
 */
static void each_lit(GBitmap *screen, AnimClockBox digits, void (*visit)(int x, int y, uint8_t *pixel, void *data),
                     void *data)
{
    GRect box = digits.box;
    // the low six bits hold the colour. the top two are the alpha, which the screen keeps opaque
    uint8_t colour = digits.colour.argb & 0x3F;
    GBitmap *frame = s_hooks.frame ? s_hooks.frame() : NULL;
    int top;
    int bottom;

    if (frame && (gbitmap_get_format(frame) != GBitmapFormat4BitPalette || !gbitmap_get_palette(frame)))
    {
        frame = NULL;
    }

    rows_on_screen(screen, box, &top, &bottom);

    for (int y = top; y < bottom; y++)
    {
        GBitmapDataRowInfo row = gbitmap_get_data_row_info(screen, y);
        int left = box.origin.x < row.min_x ? row.min_x : box.origin.x;
        int right = box.origin.x + box.size.w - 1;

        if (right > row.max_x)
        {
            right = row.max_x;
        }

        for (int x = left; x <= right; x++)
        {
            if ((row.data[x] & 0x3F) == colour && !(frame && frame_colour(frame, x, y) == colour))
            {
                visit(x, y, &row.data[x], data);
            }
        }
    }
}

/**
 * @brief Transporter Beam: a digit pixel stays dark until its turn, with a sparkle playing over the
 * digits that are still on their way.
 *
 * @param x The pixel's column.
 * @param y Its row.
 * @param pixel The pixel.
 * @param data The burst's progress, 0 to 1000, as an int pointer.
 */
static void beam_pixel(int x, int y, uint8_t *pixel, void *data)
{
    int progress = *(const int *)data;

    // every pixel lands somewhere between ANIM_BEAM_START and ANIM_BEAM_END of the way through
    int ready = ANIM_BEAM_START + pixel_roll(x, y, 7) * (ANIM_BEAM_END - ANIM_BEAM_START) / 1000;

    if (progress >= ready)
    {
        return;
    }

    *pixel = pixel_roll(x, y, s_tick) < ANIM_BEAM_SPARKLE ? GColorCelesteARGB8 : GColorBlackARGB8;
}

/**
 * @brief Minute Blink: a digit pixel takes the accent.
 *
 * @param x Unused.
 * @param y Unused.
 * @param pixel The pixel.
 * @param data The colour, as a GColor pointer.
 */
static void blink_pixel(int x, int y, uint8_t *pixel, void *data)
{
    *pixel = ((const GColor *)data)->argb;
}

/**
 * @brief Digit Scan: a digit pixel below the scan line goes dark.
 *
 * @param x Unused.
 * @param y The pixel's row.
 * @param pixel The pixel.
 * @param data The scan line's row, as an int pointer.
 */
static void scan_pixel(int x, int y, uint8_t *pixel, void *data)
{
    if (y > *(const int *)data)
    {
        *pixel = GColorBlackARGB8;
    }
}

/**
 * @brief Draw the minute effect's step over the digits that just changed.
 *
 * @param screen The frame buffer.
 */
static void paint_minute(GBitmap *screen)
{
    for (int i = 0; i < s_minute_count; i++)
    {
        AnimClockBox digits = s_minute_boxes[i];
        GRect box = digits.box;

        if (s_config.minute == ANIM_MINUTE_BLINK)
        {
            if (s_minute_phase % 2 == 0)
            {
                each_lit(screen, digits, blink_pixel, &s_minute_colours[i]);
            }

            continue;
        }

        // the line runs from the top of the digits to their foot over the steps, then the digits stand whole
        int line = box.origin.y + s_minute_phase * box.size.h / (ANIM_SCAN_STEPS - 1);

        each_lit(screen, digits, scan_pixel, &line);

        // the scan line itself, across the whole box, kept to the rows on screen
        int top;
        int bottom;

        rows_on_screen(screen, box, &top, &bottom);

        for (int y = line < top ? top : line; y < line + ANIM_SCAN_LINE && y < bottom; y++)
        {
            GBitmapDataRowInfo row = gbitmap_get_data_row_info(screen, y);

            for (int x = box.origin.x; x < box.origin.x + box.size.w; x++)
            {
                if (x >= row.min_x && x <= row.max_x)
                {
                    row.data[x] = s_minute_colours[i].argb;
                }
            }
        }
    }
}

/**
 * @brief The effects layer's paint: the beam and the minute effect over the clock, then Red Alert over
 * everything.
 *
 * It sits over every other layer and changes the pixels already drawn, so the clock and the panels
 * keep drawing as they always do. Nothing here runs between effects.
 *
 * @param layer Unused.
 * @param ctx The graphics context.
 */
static void draw_fx(Layer *layer, GContext *ctx)
{
    bool beam = s_config.beam && s_tick != 0 && s_beam_count > 0;
    bool minute = s_minute_timer != NULL && s_minute_count > 0;

    if (!beam && !minute && !s_red_on)
    {
        return;
    }

    GBitmap *screen = graphics_capture_frame_buffer(ctx);

    if (!screen)
    {
        return;
    }

    if (beam)
    {
        int progress = (s_tick - 1) * 1000 / (ANIM_TICKS - 2);

        for (int i = 0; i < s_beam_count; i++)
        {
            each_lit(screen, s_beam_boxes[i], beam_pixel, &progress);
        }
    }

    if (minute)
    {
        paint_minute(screen);
    }

    if (s_red_on)
    {
        paint_red(screen);
    }

    graphics_release_frame_buffer(ctx, screen);
}

/**
 * @brief Turn the screen red or give it back its own colours.
 *
 * @param red True for red.
 */
static void set_red(bool red)
{
    s_red_on = red;
    fx_dirty(red);
}

/** @brief Stop Red Alert where it stands and give the screen its own colours back. */
static void stop_red(void)
{
    if (s_red_timer)
    {
        app_timer_cancel(s_red_timer);
        s_red_timer = NULL;
        set_red(false);
    }
}

/**
 * @brief Step Red Alert on: red on the even steps, the screen's own colours on the odd ones.
 *
 * @param data Unused.
 */
static void on_red(void *data)
{
    s_red_phase++;

    if (s_red_phase >= ANIM_RED_PULSES * 2)
    {
        s_red_timer = NULL;
        set_red(false);
        return;
    }

    s_red_timer = app_timer_register(ANIM_RED_MS, on_red, NULL);
    set_red(s_red_phase % 2 == 0);
}

void anim_red_alert(void)
{
#if DEV_MODE
    // the dev walks shoot still frames, so nothing flashes over them
    return;
#endif

    if (!s_config.red_alert || !s_fx_layer || keep_still())
    {
        return;
    }

#if !DEV_MODE
    // under a notification the pulses would be over before the wearer saw them
    if (!s_focused)
    {
        return;
    }
#endif

    stop_red();
    s_red_phase = 0;
    s_red_timer = app_timer_register(ANIM_RED_MS, on_red, NULL);
    set_red(true);
}

// --- Panel Blink ---

/** @brief Stop the blink where it stands, with no repaint. */
static void stop_blink(void)
{
    if (s_blink_timer)
    {
        app_timer_cancel(s_blink_timer);
        s_blink_timer = NULL;
    }

    s_blink_sources = ANIM_SOURCE_NONE;
}

/**
 * @brief Step the blink on: lit on the even steps, the bar's own colour on the odd ones.
 *
 * @param data Unused.
 */
static void on_blink(void *data)
{
    s_blink_phase++;

    if (s_blink_phase >= ANIM_BLINKS * 2)
    {
        s_blink_timer = NULL;
        s_blink_sources = ANIM_SOURCE_NONE;
    }
    else
    {
        s_blink_timer = app_timer_register(ANIM_BLINK_MS, on_blink, NULL);
    }

    repaint();
}

void anim_blink(uint8_t sources)
{
#if DEV_MODE
    // each step of a dev walk seeds fresh readings, and a blink over them would spoil its shots
    return;
#endif

    if (!s_config.panel_blink || sources == ANIM_SOURCE_NONE || keep_still())
    {
        return;
    }

#if !DEV_MODE
    if (!s_focused)
    {
        return;
    }
#endif

    uint8_t carried = s_blink_sources;

    stop_blink();
    s_blink_sources = carried | sources;
    s_blink_phase = 0;
    s_blink_timer = app_timer_register(ANIM_BLINK_MS, on_blink, NULL);
    repaint();
}

/**
 * @brief What a readout belongs to, for the blink.
 *
 * @param id The OpsId.
 * @return One AnimSource bit, or ANIM_SOURCE_NONE for a readout that never blinks.
 */
static uint8_t source_of(uint8_t id)
{
    switch (id)
    {
        case OPS_WEATHER_TEMP:
        case OPS_WEATHER_COND:
        case OPS_SENSORS:
        case OPS_HUMIDITY:
        case OPS_WIND:
        case OPS_UV:
        case OPS_HILO:
        case OPS_PRECIP:
        case OPS_FEELS_LIKE:
        case OPS_PRESSURE:
        case OPS_DEW_POINT:
        case OPS_FULL_FORECAST_HOURLY:
        case OPS_FULL_FORECAST_DAILY:
        case OPS_WIDE_UV:
        case OPS_TALL_UV:
            return ANIM_SOURCE_WEATHER;
        case OPS_FULL_AGENDA:
        case OPS_WIDE_EVENT:
        case OPS_TALL_EVENT:
            return ANIM_SOURCE_CALENDAR;
        case OPS_WIDE_STEP_GOAL:
        case OPS_TALL_STEP_GOAL:
            return ANIM_SOURCE_STEP_GOAL;
        case OPS_WIDE_DISTANCE_GOAL:
        case OPS_TALL_DISTANCE_GOAL:
            return ANIM_SOURCE_DISTANCE_GOAL;
        case OPS_WIDE_CALORIE_GOAL:
        case OPS_TALL_CALORIE_GOAL:
            return ANIM_SOURCE_CALORIE_GOAL;
        case OPS_WIDE_ACTIVE_GOAL:
        case OPS_TALL_ACTIVE_GOAL:
            return ANIM_SOURCE_ACTIVE_GOAL;
        case OPS_STOCK:
        case OPS_TALL_STOCK:
        case OPS_WIDE_STOCK:
        case OPS_FULL_STOCK:
        case OPS_CRYPTO:
        case OPS_TALL_CRYPTO:
        case OPS_WIDE_CRYPTO:
        case OPS_FULL_CRYPTO:
            return ANIM_SOURCE_STOCKS;
        default:
            return ANIM_SOURCE_NONE;
    }
}

bool anim_blink_lit(uint8_t id)
{
    return s_blink_timer && s_blink_phase % 2 == 0 && (s_blink_sources & source_of(id));
}

// --- the minute change ---

/** @brief Stop the minute effect where it stands, with no repaint. */
static void stop_minute(void)
{
    if (s_minute_timer)
    {
        app_timer_cancel(s_minute_timer);
        s_minute_timer = NULL;
    }
}

/**
 * @brief Step the minute effect on, or end it and give the digits back.
 *
 * @param data Unused.
 */
static void on_minute(void *data)
{
    s_minute_phase++;

    int steps = s_config.minute == ANIM_MINUTE_BLINK ? ANIM_MINUTE_BLINKS * 2 : ANIM_SCAN_STEPS;
    int step_ms = s_config.minute == ANIM_MINUTE_BLINK ? ANIM_MINUTE_BLINK_MS : ANIM_FRAME_MS;

    s_minute_timer = s_minute_phase < steps ? app_timer_register(step_ms, on_minute, NULL) : NULL;
    fx_dirty(false);
}

bool anim_minute_on(void)
{
    return s_config.minute != ANIM_MINUTE_OFF;
}

void anim_minute(const AnimClockBox *boxes, uint8_t count)
{
#if DEV_MODE
    // the dev walks shoot still frames, so nothing moves over them
    return;
#endif

    if (s_config.minute == ANIM_MINUTE_OFF || count == 0 || !s_fx_layer || keep_still())
    {
        return;
    }

#if !DEV_MODE
    if (!s_focused)
    {
        return;
    }
#endif

    stop_minute();
    s_minute_count = count > ANIM_CLOCK_BOXES ? ANIM_CLOCK_BOXES : count;
    memcpy(s_minute_boxes, boxes, s_minute_count * sizeof(AnimClockBox));

    GColor accent = s_hooks.accent ? s_hooks.accent() : GColorOrange;

    // a box whose digits are already the accent would blink and scan to no effect, so it takes white,
    // or orange on white digits. each box checks its own, since a stacked clock colours its hours and
    // minutes apart
    for (int i = 0; i < s_minute_count; i++)
    {
        GColor own = boxes[i].colour;

        s_minute_colours[i] = !gcolor_equal(accent, own)        ? accent
                            : gcolor_equal(own, GColorWhite)    ? GColorOrange
                            : GColorWhite;
    }
    s_minute_phase = 0;

    int step_ms = s_config.minute == ANIM_MINUTE_BLINK ? ANIM_MINUTE_BLINK_MS : ANIM_FRAME_MS;

    s_minute_timer = app_timer_register(step_ms, on_minute, NULL);
    fx_dirty(true);
}

void anim_rebuilt(void)
{
    if (s_tick == 0)
    {
        return;
    }

    // the rebuild can move the clock or change its colour, and its new layers sit over the effects layer
    s_beam_count = s_config.beam && s_hooks.clock_boxes ? s_hooks.clock_boxes(s_beam_boxes) : 0;
    fx_dirty(true);
}

// --- the switchboard ---

void anim_init(Layer *root, const AnimHooks *hooks)
{
    s_hooks = *hooks;

    for (int bits = 0; bits < 64; bits++)
    {
        s_reds[bits] = red_of((GColor){.argb = (uint8_t)(0xC0 | bits)}).argb;
    }

    s_root = root;
    s_fx_layer = layer_create(layer_get_bounds(root));
    layer_set_update_proc(s_fx_layer, draw_fx);
    layer_add_child(root, s_fx_layer);

#if !DEV_MODE
    app_focus_service_subscribe_handlers((AppFocusHandlers){.will_focus = on_will_focus,
                                                            .did_focus = on_did_focus});
#endif
}

void anim_enable(AnimConfig config, bool launch)
{
    s_config = config;

    if (!config.red_alert)
    {
        stop_red();
    }

    if (!config.panel_blink && s_blink_timer)
    {
        stop_blink();
        repaint();
    }

    // a save rebuilds the face and can move the clock or switch between Blink and Scan, so a minute
    // change still playing just stops. the next minute plays the new pick
    if (s_minute_timer)
    {
        stop_minute();
        fx_dirty(false);
    }

    bool waking = config.bars || config.charts || config.beam;

    // a burst still running when a save lands keeps going, over the rebuilt face
    anim_rebuilt();

#if DEV_MODE
    // the dev walk steps on the same tap and shoots still frames, so it keeps the face still
    (void)waking;
    (void)launch;
#else
    watch(waking, config.trigger);

    if (!waking)
    {
        end_burst();
        return;
    }

    // playing the opening burst here rather than on the launch's focus event means the first paint
    // already has the bars empty. a burst on a save shows the picks on the watch straight away, and
    // one already running is left to finish. a save that lands while a notification covers the face
    // plays nothing, since nobody would see it
    if (!s_focused)
    {
        return;
    }

    s_opened_ms = launch ? now_ms() : 0;
    start_burst(!launch);
#endif
}

void anim_deinit(void)
{
#if !DEV_MODE
    watch(false, ANIM_ON_OPEN);
    app_focus_service_unsubscribe();
#endif

    // the window is on its way down, so everything just stops with no repaint
    stop_burst();
    stop_blink();
    stop_minute();

    if (s_red_timer)
    {
        app_timer_cancel(s_red_timer);
        s_red_timer = NULL;
    }

    if (s_fx_layer)
    {
        layer_destroy(s_fx_layer);
        s_fx_layer = NULL;
    }
}

/** @} */
