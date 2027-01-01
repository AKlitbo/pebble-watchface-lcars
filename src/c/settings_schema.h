/**
 * @file settings_schema.h
 * @brief The face's settings schema. A blob saved before the settings had a version is
 * lifted across by a migration. Key 5 and the 21-byte v1 size never change, since
 * changing either makes every watch already running the face lose its settings.
 *
 * @ingroup watchface-lcars
 */
#pragma once
#include "anim/anim.h"
#include "look.h"
#include "system/settings/settings.h"

/**
 * @addtogroup watchface-lcars
 * @{
 */

/**
 * @brief Gets the settings schema for this face.
 *
 * @return A pointer to the schema.
 */
const SettingsSchema *lcars_settings_schema(void);

/**
 * @brief The look on show when it is a saved setup, or NULL while the watch wears the day look.
 *
 * @return The setup on show, or NULL.
 */
const LcarsLook *lcars_look(void);

/**
 * @brief Puts a saved setup on show, or the day look back. Every accessor below that reads part of the
 * look (the layout, its mirror, the theme, Bar Labels, the gauges, the core, and the panels) reads it
 * from the setup while one is on show.
 *
 * @param look The setup, or NULL for the day look. It has to outlive its time on show.
 */
void lcars_set_look(const LcarsLook *look);

/**
 * @brief The Frame Theme of the look on show.
 *
 * @return A theme setting value.
 */
uint8_t lcars_theme(void);

/**
 * @brief When night comes for the Night setup, a NightSchedMode: never, at sunset and sunrise, or at the
 * set times.
 *
 * @return NIGHT_SCHED_OFF, NIGHT_SCHED_SOLAR, or NIGHT_SCHED_FIXED.
 */
int lcars_night_mode(void);

/**
 * @brief When the Night setup comes on at the set times, and until the weather brings a sunset.
 *
 * @return Minutes past midnight, on the half hour.
 */
int lcars_night_start_min(void);

/**
 * @brief When the day look comes back at the set times, and until the weather brings a sunrise.
 *
 * @return Minutes past midnight, on the half hour.
 */
int lcars_night_end_min(void);

/**
 * @brief The Night setup's code as the phone sent it.
 *
 * @return The code, or "0" for none.
 */
const char *lcars_night_setup(void);

/**
 * @brief The Quiet Time setup's code as the phone sent it.
 *
 * @return The code, or "0" for none.
 */
const char *lcars_quiet_setup(void);

/** @brief The layouts the face can be drawn as. The number is what is saved. */
typedef enum
{
    LCARS_LAYOUT_STARDATE, ///< The default: the big clock over a 2x2 ops grid
    LCARS_LAYOUT_TACTICAL,   ///< Tactical: three 2x2 grids, top, middle, and bottom, with the clock and date placed as panels
    LCARS_LAYOUT_ENGINEERING,     ///< Engineering: the rail is a power core sweeping into both strips, the clock stacked, and six panels in one column
    LCARS_LAYOUT_TRANSPORTER,     ///< Transporter: a gauge rail down each side, the clock across the top, and eight panels between
    LCARS_LAYOUT_KLINGON_TRANSPORTER,         ///< Klingon Transporter: Klingon shapes, the clock in a hexagon over six panels between two slat gauges
    LCARS_LAYOUT_KLINGON_ENGINEERING, ///< Klingon Engineering: Klingon shapes, the stacked clock in a tall hexagon beside Engineering's six panels
    LCARS_LAYOUT_KLINGON_STARDATE, ///< Klingon Stardate: Klingon shapes, the clock in a hexagon over the date and the Stardate layout's four panels
    LCARS_LAYOUT_ROMULAN_TRANSPORTER, ///< Romulan Transporter: Romulan shapes, the clock in a funnel over Klingon Transporter's six panels between two gauges
    LCARS_LAYOUT_ROMULAN_ENGINEERING, ///< Romulan Engineering: Romulan shapes, the stacked clock in a tall funnel beside Engineering's six panels
    LCARS_LAYOUT_ROMULAN_STARDATE,    ///< Romulan Stardate: Romulan shapes, the date over the clock in a funnel and the Stardate layout's four panels
    LCARS_LAYOUT_KLINGON_TACTICAL,    ///< Klingon Tactical: Klingon shapes round Tactical's three grids, with Chang's lamps and readout in the strip
    LCARS_LAYOUT_ROMULAN_TACTICAL,    ///< Romulan Tactical: Romulan shapes round Tactical's three grids, with a chip cluster, a radar, and a readout box in the strip
    LCARS_LAYOUT_ORBIT,               ///< Orbit: the time on two rings round the Stardate layout's four panels, only on a round watch
    LCARS_LAYOUT_KLINGON_ORBIT,       ///< Klingon Orbit: Orbit with straight sided rings, only on a round watch
    LCARS_LAYOUT_ROMULAN_ORBIT,       ///< Romulan Orbit: Orbit in a notched border, only on a round watch
    LCARS_LAYOUT_COUNT
} LcarsLayout;

/// How many values the Layout pick can hold. Each layout saves as twice its LcarsLayout, so Stardate
/// is 0, Tactical 2, Engineering 4, Transporter 6, Klingon Transporter 8, Klingon Engineering 10,
/// Klingon Stardate 12, Romulan Transporter 14, Romulan Engineering 16, Romulan Stardate 18, Klingon
/// Tactical 20, and Romulan Tactical 22.
/// One more than a layout's number reads as that layout mirrored, the same as its Mirrored switch. The
/// Transporters have a gauge down each side, so a 7, a 9, and a 15 draw as the even pick below them
#define LCARS_LAYOUT_PICKS (LCARS_LAYOUT_COUNT * 2)

/// How many frame themes the picker offers. A setup code's theme counts the same set, and so does the
/// frame table in theme.c, so adding a theme is one bump here and one to THEME_COUNT in the setups'
/// codec.ts
#define LCARS_THEME_COUNT 15

/**
 * @brief A side of the face. Bar Labels saves it as its number. The rail's side rides the Layout pick
 * instead, read through lcars_rail_right.
 */
typedef enum
{
    LCARS_SIDE_LEFT,  ///< The default for both
    LCARS_SIDE_RIGHT,
    LCARS_SIDE_COUNT
} LcarsSide;

/**
 * @brief Whether the frame is mirrored, with its rail down the right. Each layout but the Transporters,
 * which have a gauge down each side, has a Mirrored switch, and an odd Layout pick counts too. Klingon
 * and Romulan Engineering share Engineering's, and Klingon and Romulan Stardate share Stardate's.
 *
 * @return True for the right.
 */
bool lcars_rail_right(void);

/**
 * @brief Whether the mesh behind a Klingon clock, or the grid behind a Romulan one, shows. Night and Quiet
 * Time setups follow the same switch.
 *
 * @return True to draw it.
 */
bool lcars_clock_mesh(void);

/**
 * @brief The Animations switchboard as one set of picks. The Animations switch is already folded in,
 * so with it off every animation reads as off.
 *
 * @return The picks.
 */
AnimConfig lcars_anim(void);

/**
 * @brief Whether each bar's word sits at its right end.
 *
 * @return True for the right.
 */
bool lcars_labels_right(void);

/// How many cells Tactical holds, three grids of four
#define LCARS_TACTICAL_CELLS 12

/**
 * @brief Which layout the face is drawn as, whichever side its rail is on.
 *
 * @return A LcarsLayout.
 */
uint8_t lcars_layout(void);

/**
 * @brief What one cell of Tactical is set to show.
 *
 * The saved list is read from the front, so a list longer than the twelve cells gives its first
 * twelve picks and the rest are never read.
 *
 * @param cell The cell, 0 to 11. Each grid's four run down each column, top grid first.
 * @return An OpsId, OPS_EMPTY for a cell the saved list leaves out or holds no number for.
 */
uint8_t lcars_slot_tactical(int cell);

/// How many cells Engineering holds, one column of six
#define LCARS_ENGINEERING_CELLS 6

/**
 * @brief What one cell of Engineering is set to show, read from its saved list the same way as Tactical's.
 *
 * @param cell The cell, 0 to 5, top to bottom.
 * @return An OpsId, OPS_EMPTY for a cell the saved list leaves out or holds no number for.
 */
uint8_t lcars_slot_engineering(int cell);

/// How many cells Transporter holds, two grids of four
#define LCARS_TRANSPORTER_CELLS 8

/**
 * @brief What one cell of Transporter is set to show, read from its saved list the same way as Tactical's.
 *
 * @param cell The cell, 0 to 7. Each grid's four run down each column, top grid first.
 * @return An OpsId, OPS_EMPTY for a cell the saved list leaves out or holds no number for.
 */
uint8_t lcars_slot_transporter(int cell);

/// How many cells Klingon Transporter holds, two columns of three
#define LCARS_KLINGON_TRANSPORTER_CELLS 6

/**
 * @brief What one cell of Klingon Transporter is set to show, read from its saved list the same way as
 * Tactical's.
 *
 * @param cell The cell, 0 to 5. The three cells of each column run top to bottom, the left column first.
 * @return An OpsId, OPS_EMPTY for a cell the saved list leaves out or holds no number for.
 */
uint8_t lcars_slot_klingon_transporter(int cell);

/**
 * @brief A wind speed in the wearer's Wind Speed Unit, or the weather plugin's own unit while it is
 * the source.
 *
 * @param kmh The wind speed in km/h, as the weather store keeps it.
 * @return The wind speed in that unit, rounded to a whole number.
 */
int lcars_wind(int kmh);

/** @brief Which HRV bursts count for the main reading, an HrvCount. */
uint8_t lcars_hrv_count(void);

/** @brief The most the wrist may move for an HRV burst to be still, in milli-g a sample. */
int lcars_hrv_still_mg(void);

/** @brief The steps through an HRV burst that make it a walk. */
int lcars_hrv_walk_steps(void);

/** @brief The beat gaps an HRV burst leaves out at its start while the sensor settles. */
int lcars_hrv_settle_gaps(void);

/**
 * @brief What Transporter's left rail gauge is set to show.
 *
 * @return An OpsId, one of the tall panels with a bar, such as OPS_TALL_BATTERY.
 */
uint8_t lcars_gauge_left(void);

/**
 * @brief What Transporter's right rail gauge is set to show.
 *
 * @return An OpsId, one of the tall panels with a bar.
 */
uint8_t lcars_gauge_right(void);

/**
 * @brief What Engineering's power core is set to show.
 *
 * @return An OpsId, one of the tall panels with a bar.
 */
uint8_t lcars_engineering_core(void);

/**
 * @brief What one cell of the Stardate layout is set to show. Its four cells each have their own setting.
 *
 * @param cell The cell, 0 to 3. The two cells of each column run top to bottom, the left column first.
 * @return An OpsId. One under a panel that fills its whole column is never drawn.
 */
uint8_t lcars_slot_stardate(int cell);

/**
 * @brief Whether the first alternate time zone is picked at all.
 *
 * The setting is empty until the wearer picks a zone, and empty again once they clear the picker.
 *
 * @return True when a zone is set.
 */
bool lcars_zone_1_is_set(void);

/**
 * @brief How far the first alternate time zone runs from UTC.
 *
 * The setting arrives from Clay's location search as "offset,City, Region, CC", so this is the
 * number in front of the first comma.
 *
 * @return Minutes ahead of UTC, negative behind it. Zero when nothing is set.
 */
int16_t lcars_zone_1_offset_minutes(void);

/**
 * @brief The first alternate time zone's place name, for the holder box.
 *
 * @return Everything after the first comma, or "" when nothing is set. Never NULL.
 */
const char *lcars_zone_1_name(void);

/** @} */
