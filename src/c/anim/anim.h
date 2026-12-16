/**
 * @file anim.h
 * @brief The Animations switchboard: the bars filling in, the charts growing, and the clock beaming in
 * as the face wakes, Red Alert when the phone drops, a panel's bar blinking when its reading changes,
 * and the digits that just changed blinking or scanning in each minute.
 *
 * A wake burst runs a frame counter from 1 up to ANIM_TICKS - 1 at ANIM_FRAME_MS a frame, repainting
 * each time, then puts it back to 0 and repaints once more. At 0 every reading below is full, so the
 * face between bursts, the dev walks, and the settings-page previews all look the way they do with no
 * burst at all.
 *
 * The beam, the minute change, and Red Alert draw on a layer over everything that changes the pixels
 * already drawn, so the clock and the panels draw as they always do. Red Alert turns the whole screen
 * red a few times, the clock and text included. A blink flashes a panel's bar white
 * ANIM_BLINKS times. Quiet Time keeps the face still, and so
 * does a low battery while the Low Battery switch is on.
 *
 * @ingroup watchface-lcars
 */
#pragma once

#include <pebble.h>

/**
 * @addtogroup watchface-lcars
 * @{
 */

/// How long one frame of a wake burst stays up, about 13 frames a second
#define ANIM_FRAME_MS 75

/// How many frames a wake burst runs, 0.9 seconds
#define ANIM_TICKS 12

/// At or under this charge, and off the charger, the Low Battery switch keeps the face still
#define ANIM_LOW_BATTERY 20

/// How long a Red Alert pulse stays red, and then how long the frame shows its own colours
#define ANIM_RED_MS 260

/// A focus event this soon after a launch's opening burst is the launch's own, and plays nothing more
#define ANIM_OPEN_GRACE_MS 1500

/// How many times the screen pulses red
#define ANIM_RED_PULSES 3

/// How long a blinking bar stays white, and then how long it shows its own colour
#define ANIM_BLINK_MS 110

/// How many times a bar blinks
#define ANIM_BLINKS 2

/// How long the changed digits stay in the accent for Minute Blink, and then how long they show their own colour
#define ANIM_MINUTE_BLINK_MS 140

/// How many times the changed digits blink
#define ANIM_MINUTE_BLINKS 2

/// How many frames Digit Scan takes to wipe the digits in, at ANIM_FRAME_MS each
#define ANIM_SCAN_STEPS 6

/// How many rows tall the scan line is
#define ANIM_SCAN_LINE 2

/// How far through the wake burst, in thousandths, the first digit pixels of the beam land
#define ANIM_BEAM_START 120

/// How far through it the last of them land, leaving a few frames of whole digits at the end
#define ANIM_BEAM_END 820

/// In thousandths, how many of the digit pixels still on their way sparkle in a frame
#define ANIM_BEAM_SPARKLE 140

/// The most boxes the clock takes, the hours and the minutes on a stacked clock
#define ANIM_CLOCK_BOXES 2

/**
 * @brief Where some of the clock's digits sit, and the colour they are drawn in. The effects only touch
 * the pixels in the box that are that colour, so anything else drawn inside it, such as an AM tab,
 * is left alone.
 */
typedef struct
{
    GRect box;      ///< the digits' box on screen
    GColor colour;  ///< the digits' colour
} AnimClockBox;

// TODO: this wake trigger is copied from Sketchbook Horizon's anim.c. lift both into the framework
// once a third face wants it. it would then have to share the one accelerometer subscription an app
// gets with the HRV store
/// Samples in each accelerometer batch at 10 a second, so the watch wakes twice a second to check
#define ANIM_LOOK_SAMPLES 5

/// How many Raise Delay choices there are, Short, Medium, and Long
#define ANIM_RAISE_DELAY_COUNT 3

/// The Raise Delay a new watch starts on
#define ANIM_RAISE_DELAY_MEDIUM 1

/// sin² of the flattest tilt that counts as looking, 20°, in thousandths
#define ANIM_LOOK_MIN_SIN2 117

/// sin² of the steepest, 60°, in thousandths
#define ANIM_LOOK_MAX_SIN2 750

/// sin² of the flattest tilt that still counts once looking, 15°, in thousandths. The gap below
/// 20° keeps a watch held near the edge from wobbling in and out
#define ANIM_LOOK_LEAVE_MIN_SIN2 67

/// sin² of the steepest that still counts once looking, 70°, in thousandths
#define ANIM_LOOK_LEAVE_MAX_SIN2 883

/// Readings in a row past the wider window before another burst can start, half a second
#define ANIM_LOOK_LEAVE 5

/// How long the sampling waits before looking again once Quiet Time or a low battery pauses it
#define ANIM_LOOK_PAUSE_MS 60000

/** @brief What plays the wake burst. The values are what the settings page saves. */
typedef enum
{
    ANIM_ON_OPEN = 0,   ///< only the face coming into view
    ANIM_ON_FLICK = 1,  ///< that, or a flick of the wrist, from the tap service, which costs almost nothing
    ANIM_ON_RAISE = 2,  ///< that, or raising the wrist to read the watch, which samples twice a second
    ANIM_TRIGGER_COUNT,
} AnimTrigger;

/** @brief The shortest gap between two wake bursts. The values are what the settings page saves. */
typedef enum
{
    ANIM_OFTEN_ALWAYS = 0,   ///< every time
    ANIM_OFTEN_QUARTER = 1,  ///< at most once every 15 minutes
    ANIM_OFTEN_HOUR = 2,     ///< at most once an hour
    ANIM_OFTEN_COUNT,
} AnimOften;

/** @brief What the digits that just changed do each minute. The values are what the settings page saves. */
typedef enum
{
    ANIM_MINUTE_OFF = 0,    ///< nothing
    ANIM_MINUTE_BLINK = 1,  ///< they flash in the theme's accent twice
    ANIM_MINUTE_SCAN = 2,   ///< they wipe in from the top behind an accent line
    ANIM_MINUTE_COUNT,
} AnimMinute;

/** @brief The switchboard's picks, with the Animations switch already folded in. */
typedef struct
{
    bool red_alert;         ///< the screen pulses red when the phone drops
    bool panel_blink;       ///< a panel's bar blinks when its reading changes
    bool bars;              ///< the bars and rail gauges fill in on a wake burst
    bool charts;            ///< the hourly charts grow on a wake burst
    bool beam;              ///< the clock beams in on a wake burst
    AnimMinute minute;      ///< what the digits that just changed do each minute
    AnimTrigger trigger;    ///< what plays the wake burst
    AnimOften often;        ///< the shortest gap between two
    uint8_t raise_delay;    ///< how long Raise to Look waits, from 0 for Short to 2 for Long
    bool skip_low_battery;  ///< everything sits out at ANIM_LOW_BATTERY or under, off the charger
} AnimConfig;

/** @brief What a reading that blinks its panel's bar belongs to. */
typedef enum
{
    ANIM_SOURCE_NONE = 0,
    ANIM_SOURCE_WEATHER = 1 << 0,        ///< a new weather reading landed
    ANIM_SOURCE_CALENDAR = 1 << 1,       ///< the next event changed
    ANIM_SOURCE_STEP_GOAL = 1 << 2,      ///< the step goal was met
    ANIM_SOURCE_DISTANCE_GOAL = 1 << 3,  ///< the distance goal was met
    ANIM_SOURCE_CALORIE_GOAL = 1 << 4,   ///< the calorie goal was met
    ANIM_SOURCE_ACTIVE_GOAL = 1 << 5,    ///< the active minutes goal was met
    ANIM_SOURCE_STOCKS = 1 << 6,         ///< a stock quote turned up or down, or its status changed
    ANIM_SOURCE_CRYPTO = 1 << 7,         ///< a crypto pair turned up or down, or its status changed
} AnimSource;

/** @brief What the switchboard asks the face for. */
typedef struct
{
    /// repaints the panels, called once a frame during a burst or a blink and once as it ends
    void (*repaint)(void);

    /// fills in the boxes the clock's digits sit in and says how many, 0 for a layout showing no clock
    uint8_t (*clock_boxes)(AnimClockBox boxes[ANIM_CLOCK_BOXES]);

    /// the theme's accent, which Minute Blink and Digit Scan draw in
    GColor (*accent)(void);

    /// the frame's own colour at a spot as an argb value, or 0 for none, so a pixel of the frame in the
    /// digits' colour is not taken for a digit
    uint8_t (*frame_colour)(int x, int y);
} AnimHooks;

/**
 * @brief Remember what the face offers, and put the effects layer over everything. Starts nothing,
 * and watches for nothing until anim_enable turns it on.
 *
 * @param root The window's root layer, with every other layer already added, so the effects layer sits on top.
 * @param hooks What the face offers. Copied, so it need not outlive the call.
 */
void anim_init(Layer *root, const AnimHooks *hooks);

/**
 * @brief Take up the switchboard's picks.
 *
 * With the bars or the charts on, it watches for the face coming into view and for the flick or the
 * raise the picks ask for, and plays a burst straight away. At launch that is the opening burst, and
 * after a save it shows the picks on the watch whatever How Often says. With both off it stops
 * watching and ends any burst on its still frame. A dev build never watches, since the dev walk steps
 * on taps.
 *
 * @param config The picks.
 * @param launch True at launch, false after a settings save.
 */
void anim_enable(AnimConfig config, bool launch);

/** @brief Stop everything that is running, with no repaint, stop watching, and take Red Alert's layer down. */
void anim_deinit(void);

/** @brief The phone just dropped. Pulse the screen red, if Red Alert is on. A dev build never does. */
void anim_red_alert(void);

/**
 * @brief New readings landed. Blink the bars of the panels that show them, if Panel Blink is on.
 *
 * A new weather reading blinks even when it matches the last one, since it is fresh data. A blink
 * already running starts over with these added. A dev build never blinks, since each step of a dev
 * walk seeds new readings.
 *
 * @param sources One or more AnimSource bits.
 */
void anim_blink(uint8_t sources);

/**
 * @brief The clock just moved on. Play the Minute Change over the digits that changed, if it is on.
 *
 * Quiet Time, a low battery with Rest on Low Battery on, and a notification over the face all skip it.
 * A dev build never plays it, since the dev walks shoot still frames.
 *
 * @param boxes The boxes the changed digits sit in.
 * @param count How many boxes, 0 when nothing changed.
 */
void anim_minute(const AnimClockBox *boxes, uint8_t count);

/**
 * @brief The face rebuilt its layers, such as for a theme swap on a tick. A wake burst still running
 * takes the clock's place again, and the effects layer goes back over the new layers.
 */
void anim_rebuilt(void);

/**
 * @brief Whether the Minute Change is on, so the face can skip measuring digits nothing will use.
 *
 * @return True for Blink or Scan.
 */
bool anim_minute_on(void);

/**
 * @brief Whether a panel's bar is lit white right now.
 *
 * @param id The OpsId the panel shows.
 * @return True during the on half of a blink, for a panel showing a reading that changed.
 */
bool anim_blink_lit(uint8_t id);

/**
 * @brief How far the bars and gauges have filled in.
 *
 * @return 0 to 1000. 1000 between bursts and with Bars Fill In off.
 */
int anim_bars_fill(void);

/**
 * @brief How far one column of an hourly chart has grown. The columns rise in a wave from the left.
 *
 * @param column The column, from 0 on the left.
 * @param count How many columns the chart has.
 * @return 0 to 1000. 1000 between bursts and with Charts Grow off.
 */
int anim_chart_grow(int column, int count);

/** @} */
