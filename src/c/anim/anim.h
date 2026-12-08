/**
 * @file anim.h
 * @brief The Animations switchboard: the bars filling in and the charts growing as the face wakes,
 * Red Alert when the phone drops, and a panel's bar blinking when its reading changes.
 *
 * A wake burst runs a frame counter from 1 up to ANIM_TICKS - 1 at ANIM_FRAME_MS a frame, repainting
 * each time, then puts it back to 0 and repaints once more. At 0 every reading below is full, so the
 * face between bursts, the dev walks, and the settings-page previews all look the way they do with no
 * burst at all.
 *
 * Red Alert turns the whole screen red a few times, the clock and text included, through a layer
 * over everything that recolours what is already drawn. A blink flashes a panel's bar white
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

// TODO: this wake trigger is copied from Sketchbook Horizon's anim.c. lift both into the framework
// once a third face wants it. it would then have to share the one accelerometer subscription an app
// gets with the HRV store
/// Samples in each accelerometer batch at 10 a second, so the watch wakes twice a second to check
#define ANIM_LOOK_SAMPLES 5

/// Readings in a row inside the window before a raise counts, 0.3 seconds
#define ANIM_LOOK_HOLD 3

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

/** @brief The switchboard's picks, with the Animations switch already folded in. */
typedef struct
{
    bool red_alert;         ///< the frame pulses red when the phone drops
    bool panel_blink;       ///< a panel's bar blinks when its reading changes
    bool bars;              ///< the bars and rail gauges fill in on a wake burst
    bool charts;            ///< the hourly charts grow on a wake burst
    AnimTrigger trigger;    ///< what plays the wake burst
    AnimOften often;        ///< the shortest gap between two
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
} AnimSource;

/**
 * @brief Remember what repaints the panels, and put Red Alert's layer over everything. Starts nothing,
 * and watches for nothing until anim_enable turns it on.
 *
 * @param root The window's root layer, with every other layer already added, so Red Alert's sits on top.
 * @param repaint Repaints the panels, called once a frame during a burst or a blink and once as it ends.
 */
void anim_init(Layer *root, void (*repaint)(void));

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
