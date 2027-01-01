/**
 * @file panel_plugin.c
 * @brief The Plugin panel. It reads its record in READINGS_PANELS by its watch number and draws its fields
 * with the pieces the face's own panels use, so it sits on their lines and takes their bar in each frame
 * style.
 *
 * @ingroup watchface-lcars
 */
#include "widgets/panel_plugin.h"

#include "layout.h"
#include "draw/fonts.h"
#include "draw/text.h"
#include "io/stores/readings_store.h"
#include "ops/plugin_ids.h"
#include "system/settings/settings.h"
#include "ui/icon_cache.h"
#include "ui/readouts.h"
#include "widgets/panel_parts.h"
#include "wire/readings_panels.h"

#include <stdio.h>
#include <string.h>

/**
 * @addtogroup watchface-lcars
 * @{
 */

#define VALUE_LEN 24    ///< A value as the panel draws it, a moment the watch wrote out included
#define LINE_LEN 32     ///< A caption line, which holds a field with its unit
#define UNIT_GAP 2      ///< Between a value and its unit
#define ICON_GAP 3      ///< Between an icon and the value beside it, the single readouts' gap
#define ROW_GAP 4       ///< Between a row's name, its bar, and its value
#define ROW_BAR_MIN 20  ///< The narrowest a row's bar is drawn, so a short one is left off rather than squeezed
#define FULL_ROW_H 15   ///< From one row of a full panel's Rows style to the next
#define TALL_ROW_H 13   ///< From one row of a tall panel's Rows style to the next

// the sizes a value steps down through, biggest first. Antonio 24 and up are cut to fewer characters
// than a plugin's reading can carry, so a reading never goes past 20
static const FontId s_big_fonts[] = {FONT_ANTONIO_20, FONT_ANTONIO_16, FONT_ANTONIO_14, FONT_ANTONIO_12};
static const FontId s_line_fonts[] = {FONT_ANTONIO_16, FONT_ANTONIO_14, FONT_ANTONIO_12};
static const FontId s_small_fonts[] = {FONT_ANTONIO_12, FONT_ANTONIO_10};

/** @brief One field of a panel, read from its slot and ready to draw. */
typedef struct
{
    uint8_t slot;            ///< The reading slot it reads
    uint8_t kind;            ///< One of the READINGS_KIND_ values
    char value[VALUE_LEN];   ///< The reading as text, a moment already written out, or "--"
    const char *unit;        ///< The unit beside it, AM or PM beside a time, or NULL
    int gauge;               ///< How far along its range or goal, 0 to 100, or -1 for no bar
    char note[LINE_LEN];     ///< A goal's caption, its OF line and its word with a space between, or ""
    const char *label;       ///< The field's name, such as BATTERY LEVEL
    const char *name;        ///< The instance's name, or the wearer's own header text
} Field;

/** @brief The colours a panel draws in, each the wearer's own or the theme's. */
typedef struct
{
    GColor value;      ///< The readings
    GColor subtitle;   ///< The units, names, and captions
    GColor accent;     ///< The lit part of the bar
    GColor icon;       ///< A plugin's icon that takes a tint
    GColor background; ///< The fill behind the body, or GColorClear for none
} PluginColours;

/** @brief Everything one panel needs to draw, read once a paint. */
typedef struct
{
    ReadingsPanelPlace place;                ///< Its record
    Field field[READINGS_PANEL_FIELDS_MAX];  ///< The fields it shows, in order
    int count;                               ///< How many of them
    const char *reason;                      ///< Why the first field has no reading, or NULL
    PluginColours colours;                   ///< The colours it draws in
} PluginPanel;

static void read_place(uint8_t id, ReadingsPanelPlace *place)
{
    ReadingsPanels panels;
    readings_panels_read(settings_plugin_panels(), &panels);
    *place = panels.panel[plugin_id_number(id)];
}

static void read_field(uint8_t slot, Field *field)
{
    const ReadingSlot *reading = readings_store_slot(slot);
    *field = (Field){
        .slot = slot,
        .kind = reading ? reading->kind : READINGS_KIND_EMPTY,
        .gauge = -1,
        .label = reading ? reading->label : "",
        .name = reading ? reading->name : "",
    };
    field->unit = readout_reading(field->value, sizeof(field->value), slot);

    bool with_unit = false;
    if (reading && readings_slot_shows(reading, &with_unit) != READING_SHOWS_DASH && reading->gauge != READINGS_NO_GAUGE)
    {
        field->gauge = reading->gauge > 100 ? 100 : reading->gauge;
    }

    // the note is the OF line and its word either side of a break, and LCARS writes them as one line
    snprintf(field->note, sizeof(field->note), "%s", readings_slot_note(slot));
    char *split = strchr(field->note, READINGS_NOTE_BREAK);
    if (split)
    {
        *split = split[1] ? ' ' : '\0';
    }
}

// the words a panel shows for a reading it cannot show. a complication with nothing picked in the Pebble app
// reads as unavailable, since only the Pebble app can fix it
static const char *reason_of(const Field *field, bool complication)
{
    switch (field->kind)
    {
        case READINGS_KIND_WAITING:
            return "NEEDS ACCESS";
        case READINGS_KIND_NO_PLUGIN:
            return "NO SOURCE";
        case READINGS_KIND_UNAVAILABLE:
            return "NOT AVAILABLE";
        case READINGS_KIND_EMPTY:
            return complication ? "NOT AVAILABLE" : NULL;
        default:
            return NULL;
    }
}

// a channel of 0 keeps the theme's colour for that part
static GColor colour_or(uint8_t argb, GColor theme)
{
    return argb ? (GColor){.argb = argb} : theme;
}

/**
 * @brief Reads a panel's record and its fields, and works out its colours and why its reading is missing.
 *
 * A free number, one the settings page placed no panel on, reads as no fields, and draws as a dash under
 * a PLUGIN bar.
 */
static void read_panel(uint8_t id, PluginPanel *panel)
{
    read_place(id, &panel->place);

    const ReadingsPanelPlace *place = &panel->place;
    int fields = place->complication ? 1 : place->fields;
    int room = plugin_id_room(id);

    panel->count = fields < room ? fields : room;
    panel->reason = NULL;

    for (int index = 0; index < panel->count; index++)
    {
        read_field((uint8_t)(place->first_slot + index), &panel->field[index]);
    }

    if (panel->count > 0)
    {
        panel->reason = reason_of(&panel->field[0], place->complication != 0);
    }

    uint8_t theme = stardate_active_theme();
    GColor value = colour_or(place->colours[READINGS_COLOUR_VALUE], panels_reading_colour());

    panel->colours = (PluginColours){
        .value = value,
        .subtitle = colour_or(place->colours[READINGS_COLOUR_SUBTITLE], panels_label_colour(theme)),
        .accent = colour_or(place->colours[READINGS_COLOUR_ACCENT], panels_segment_lit(theme)),
        .icon = colour_or(place->colours[READINGS_COLOUR_ICON], value),
        .background = colour_or(place->colours[READINGS_COLOUR_BACKGROUND], GColorClear),
    };

    // a reading the panel cannot show draws its dash in the caption colour, so it reads as missing
    if (panel->reason)
    {
        panel->colours.value = panel->colours.subtitle;
    }
}

// the header's words: the instance's name or the wearer's own text, which the phone writes into the first
// field's name, or the field's own name for a Field header or a reading with no name
static const char *header_words(const ReadingsPanelPlace *place, const Field *first)
{
    if (place->header == READINGS_HEADER_OFF)
    {
        return "";
    }

    return (place->header == READINGS_HEADER_FIELD || !first->name[0]) ? first->label : first->name;
}

void panel_plugin_chrome(uint8_t id, PluginChrome *out)
{
    PluginPanel panel;
    read_panel(id, &panel);

    *out = (PluginChrome){
        .label = "PLUGIN",
        .accent = GColorClear,
        .bare = false,
    };

    if (panel.count == 0)
    {
        return;
    }

    // the store owns the words, and they hold until its next strip, which comes after this paint
    out->label = panel.reason ? panel.reason : header_words(&panel.place, &panel.field[0]);
    out->accent = colour_or(panel.place.colours[READINGS_COLOUR_ACCENT], GColorClear);
    out->bare = !panel.place.bordered;
}

// --- the pieces each shape draws with ---

// the font a value's unit takes beside it, a step smaller than the value
static FontId unit_font(FontId value)
{
    return (value == FONT_ANTONIO_20 || value == FONT_ANTONIO_16) ? FONT_ANTONIO_12 : FONT_ANTONIO_10;
}

/**
 * @brief Draws a value with its unit beside it, the biggest of the sizes that fits. A value too long even at
 * the smallest drops its unit, then loses characters from its end.
 *
 * @return How wide the two drew.
 */
static int put_value(GContext *ctx, const Field *field, const FontId *sizes, int count, GRect span, int foot,
                     GTextAlignment align, const PluginColours *colours)
{
    char value[VALUE_LEN];
    snprintf(value, sizeof(value), "%s", field->value);

    const char *unit = field->unit && field->unit[0] ? field->unit : NULL;
    FontId font = sizes[count - 1];
    int width = 0;
    bool fits = false;

    for (int index = 0; index < count && !fits; index++)
    {
        int unit_w = unit ? UNIT_GAP + text_width(unit, unit_font(sizes[index]), 40) : 0;
        width = text_width(value, sizes[index], 40) + unit_w;
        fits = width <= span.size.w;
        font = sizes[index];
    }

    if (!fits)
    {
        unit = NULL;
        panels_cut_to(value, font, span.size.w);
        width = text_width(value, font, 40);
    }

    int x = span.origin.x;
    if (align == GTextAlignmentCenter)
    {
        x += (span.size.w - width) / 2;
    }
    else if (align == GTextAlignmentRight)
    {
        x += span.size.w - width;
    }

    int value_w = unit ? width - UNIT_GAP - text_width(unit, unit_font(font), 40) : width;
    panels_put_on_line(ctx, value, font, GRect(x, 0, value_w + 2, 0), foot, GTextAlignmentLeft, colours->value);

    if (unit)
    {
        int unit_x = x + value_w + UNIT_GAP;
        panels_put_on_line(ctx, unit, unit_font(font), GRect(unit_x, 0, width - value_w, 0), foot, GTextAlignmentLeft,
                           colours->subtitle);
    }

    return width;
}

/** @brief A field as one line of small text, its value and its unit. */
static void field_line(const Field *field, char *out, size_t n)
{
    snprintf(out, n, field->unit && field->unit[0] ? "%s %s" : "%s", field->value, field->unit ? field->unit : "");
}

/** @brief A line of small text, Antonio 12 or 10 as it fits, cut short when it still runs long. */
static void put_small(GContext *ctx, const char *text, GRect span, int foot, GTextAlignment align, GColor colour)
{
    char line[LINE_LEN];
    snprintf(line, sizeof(line), "%s", text);

    FontId font = panels_fit(line, span.size.w, s_small_fonts, ARRAY_LENGTH(s_small_fonts));
    panels_cut_to(line, font, span.size.w);
    panels_put_on_line(ctx, line, font, span, foot, align, colour);
}

/**
 * @brief The first field's icon, or NULL for a panel with no reading to show, or a free number, whose dash
 * reads no slot.
 */
static const GBitmap *icon_of(const PluginPanel *panel, bool *tint)
{
    if (!panel->place.fields || panel->reason)
    {
        return NULL;
    }

    return readings_store_icon(panel->field[0].slot, tint);
}

/**
 * @brief Draws the first field's icon from the plugin, tinted for an icon and as it is for a colour image.
 *
 * @return Whether there was one to draw.
 */
static bool put_icon(GContext *ctx, const PluginPanel *panel, GRect box)
{
    bool tint = false;
    const GBitmap *icon = icon_of(panel, &tint);
    if (!icon)
    {
        return false;
    }

    // the store owns the bitmap and lets the face tint it, since it reads it again on every paint
    if (tint)
    {
        icon_tint((GBitmap *)icon, panel->colours.icon);
    }

    GSize size = gbitmap_get_bounds(icon).size;
    graphics_context_set_compositing_mode(ctx, GCompOpSet);
    graphics_draw_bitmap_in_rect(ctx, icon, GRect(box.origin.x + (box.size.w - size.w) / 2,
                                                  box.origin.y + (box.size.h - size.h) / 2, size.w, size.h));
    graphics_context_set_compositing_mode(ctx, GCompOpAssign);

    return true;
}

/**
 * @brief The small lines a panel has to say under or beside its value, in the order they give way: why
 * the reading is missing on a panel with no bar to say it on, a goal's caption, then the other fields.
 *
 * @return How many lines it wrote.
 */
static int caption_lines(const PluginPanel *panel, char lines[][LINE_LEN], int max)
{
    int count = 0;

    if (panel->reason && !panel->place.bordered && count < max)
    {
        snprintf(lines[count++], LINE_LEN, "%s", panel->reason);
    }

    if (panel->count > 0 && panel->field[0].note[0] && count < max)
    {
        snprintf(lines[count++], LINE_LEN, "%s", panel->field[0].note);
    }

    for (int index = 1; index < panel->count && count < max; index++)
    {
        field_line(&panel->field[index], lines[count++], LINE_LEN);
    }

    return count;
}

/** @brief Fills the body behind a panel in the wearer's background colour, when they gave it one. */
static void fill_background(GContext *ctx, GRect box, const PluginColours *colours)
{
    if (gcolor_equal(colours->background, GColorClear))
    {
        return;
    }

    graphics_context_set_fill_color(ctx, colours->background);
    graphics_fill_rect(ctx, box, 0, GCornerNone);
}

/**
 * @brief One row of a Rows style panel: the field's name at the left, its value at the right, and a bar
 * between them for a reading with a range, where the row has room for one.
 */
static void draw_row(GContext *ctx, const Field *field, GRect span, int foot, bool bar, const PluginColours *colours)
{
    int value_w = put_value(ctx, field, s_small_fonts, ARRAY_LENGTH(s_small_fonts), span, foot, GTextAlignmentRight,
                            colours);
    int label_room = span.size.w - value_w - ROW_GAP;
    if (label_room <= 0)
    {
        return;
    }

    char label[LINE_LEN];
    snprintf(label, sizeof(label), "%s", field->label);
    panels_cut_to(label, FONT_ANTONIO_10, label_room);
    panels_put_on_line(ctx, label, FONT_ANTONIO_10, GRect(span.origin.x, 0, label_room, 0), foot, GTextAlignmentLeft,
                       colours->subtitle);

    int bar_x = span.origin.x + text_width(label, FONT_ANTONIO_10, 40) + ROW_GAP;
    int bar_w = span.origin.x + span.size.w - value_w - ROW_GAP - bar_x;
    if (bar && field->gauge >= 0 && bar_w >= ROW_BAR_MIN)
    {
        panels_segments(ctx, bar_x, foot - PROGRESS_BAR_H, bar_w, NOTE_SEGMENTS, field->gauge * NOTE_SEGMENTS,
                        colours->accent);
    }
}

// --- the four shapes ---

/** @brief A single cell: the icon and the value where a single readout puts its glyph and reading. */
static void draw_single(GContext *ctx, const OpsGrid *grid, int slot, const PluginPanel *panel)
{
    int x = ops_cell_x(grid, slot);
    int y = grid->row_y[ops_cell_row(grid, slot)];
    int right = ops_cell_right(grid, slot);
    GRect wide = OPS_VALUE_WIDE(x, y, right, 0);

    fill_background(ctx, GRect(x, wide.origin.y, right - x, wide.size.h), &panel->colours);

    bool icon = put_icon(ctx, panel, OPS_GLYPH(x, y));
    GRect box = icon ? OPS_VALUE(x, y, right, 0) : wide;
    int foot = box.origin.y + panels_cap_foot(FONT_ANTONIO_16);

    put_value(ctx, &panel->field[0], s_line_fonts, ARRAY_LENGTH(s_line_fonts), box, foot, GTextAlignmentLeft,
              &panel->colours);
}

/**
 * @brief A row across both columns. The first field's value at the left, then a bar for a reading with a
 * range, with the caption after the value. With no bar the caption or the second field sits against the
 * right. The Rows style puts the two fields side by side.
 */
static void draw_wide(GContext *ctx, GRect body, const PluginPanel *panel)
{
    const Field *first = &panel->field[0];
    int left = body.origin.x + 3;
    int right = body.origin.x + body.size.w - WIDE_RIGHT;
    int foot = body.origin.y - TEXT_LIFT + panels_cap_foot(FONT_ANTONIO_16);

    fill_background(ctx, body, &panel->colours);

    if (put_icon(ctx, panel, GRect(left, body.origin.y + 1, TALL_GLYPH, TALL_GLYPH)))
    {
        left += TALL_GLYPH + ICON_GAP;
    }

    if (panel->place.style == READINGS_STYLE_ROWS && panel->count > 1)
    {
        int middle = body.origin.x + body.size.w / 2;
        put_value(ctx, first, s_line_fonts, ARRAY_LENGTH(s_line_fonts), GRect(left, 0, middle - ROW_GAP - left, 0),
                  foot, GTextAlignmentLeft, &panel->colours);
        put_value(ctx, &panel->field[1], s_line_fonts, ARRAY_LENGTH(s_line_fonts),
                  GRect(middle + ROW_GAP, 0, right - middle - ROW_GAP, 0), foot, GTextAlignmentLeft, &panel->colours);
        return;
    }

    char lines[2][LINE_LEN];
    int line_count = caption_lines(panel, lines, 1);
    int end = right;

    if (first->gauge >= 0)
    {
        int x0 = right - (NOTE_SPAN - 1);
        panels_segments(ctx, x0, body.origin.y + 4, NOTE_SPAN, NOTE_SEGMENTS, first->gauge * NOTE_SEGMENTS,
                        panel->colours.accent);
        end = x0 - 4;
    }

    int value_w = put_value(ctx, first, s_line_fonts, ARRAY_LENGTH(s_line_fonts), GRect(left, 0, end - left, 0), foot,
                            GTextAlignmentLeft, &panel->colours);

    // the caption follows the value beside a bar, and stands against the panel's right end without one
    int from = left + value_w + ROW_GAP;
    if (line_count > 0 && end - from > ROW_BAR_MIN)
    {
        put_small(ctx, lines[0], GRect(from, 0, end - from, 0), foot, first->gauge >= 0 ? GTextAlignmentLeft : GTextAlignmentRight,
                  panel->colours.subtitle);
    }
}

/**
 * @brief A column two rows tall. The Big style puts the first field large with its icon, a caption under
 * it, and a bar at the foot for a reading with a range, or one more line where there is none. The Rows
 * style gives each field a line, its name at the left and its value at the right.
 */
static void draw_tall(GContext *ctx, GRect body, const PluginPanel *panel)
{
    GRect span = GRect(body.origin.x + TALL_PAD, body.origin.y, body.size.w - TALL_PAD * 2, body.size.h);

    fill_background(ctx, body, &panel->colours);

    if (panel->place.style == READINGS_STYLE_ROWS && panel->count > 1)
    {
        for (int index = 0; index < panel->count; index++)
        {
            int foot = body.origin.y + panels_cap_foot(FONT_ANTONIO_12) + index * TALL_ROW_H;
            draw_row(ctx, &panel->field[index], span, foot, false, &panel->colours);
        }
        return;
    }

    const Field *first = &panel->field[0];

    // the icon and the value are centred together, the way the tall panels centre a glyph and its reading
    bool tint = false;
    bool has_icon = icon_of(panel, &tint) != NULL;
    int icon_room = has_icon ? TALL_GLYPH + ICON_GAP : 0;
    GRect value_span = GRect(span.origin.x + icon_room, 0, span.size.w - icon_room, 0);
    int foot = body.origin.y + TALL_BIG_FOOT;

    if (has_icon)
    {
        char measure[VALUE_LEN];
        snprintf(measure, sizeof(measure), "%s", first->value);
        int value_w = text_width(measure, panels_fit(measure, value_span.size.w, s_big_fonts, ARRAY_LENGTH(s_big_fonts)), 40);
        int start = span.origin.x + (span.size.w - icon_room - value_w) / 2;
        start = start < span.origin.x ? span.origin.x : start;
        put_icon(ctx, panel, GRect(start, foot - 8 - TALL_GLYPH / 2, TALL_GLYPH, TALL_GLYPH));
        value_span = GRect(start + icon_room, 0, span.origin.x + span.size.w - start - icon_room, 0);
    }

    put_value(ctx, first, s_big_fonts, ARRAY_LENGTH(s_big_fonts), value_span, foot,
              has_icon ? GTextAlignmentLeft : GTextAlignmentCenter, &panel->colours);

    char lines[3][LINE_LEN];
    int line_count = caption_lines(panel, lines, 3);
    if (line_count > 0)
    {
        put_small(ctx, lines[0], span, body.origin.y + TALL_SUB_FOOT, GTextAlignmentCenter, panel->colours.subtitle);
    }

    if (first->gauge >= 0)
    {
        // every segment takes the same whole number of pixels and the bar is centred in what is left, so its
        // two ends match
        int room = span.size.w + 1;
        int bar = room / TALL_SEGMENTS * TALL_SEGMENTS;
        panels_segments(ctx, span.origin.x + (room - bar) / 2, body.origin.y + TALL_BAR_Y, bar, TALL_SEGMENTS,
                        first->gauge * TALL_SEGMENTS, panel->colours.accent);
    }
    else if (line_count > 1)
    {
        put_small(ctx, lines[1], span, body.origin.y + TALL_BAR_Y + PROGRESS_BAR_H, GTextAlignmentCenter,
                  panel->colours.subtitle);
    }
}

/**
 * @brief Both columns two rows tall. The Big style puts the first field large at the left with its caption
 * under it, the other fields as lines of numbers at the right, and a bar across the foot for a reading
 * with a range. The Rows style gives each field a row with its name, a bar when it has a range, and its
 * value.
 */
static void draw_full(GContext *ctx, GRect body, const PluginPanel *panel)
{
    int left = body.origin.x + CHART_LEFT;
    int right = body.origin.x + body.size.w - VALUE_RIGHT;
    GRect span = GRect(left, body.origin.y, right - left, body.size.h);

    fill_background(ctx, body, &panel->colours);

    if (panel->place.style == READINGS_STYLE_ROWS && panel->count > 1)
    {
        for (int index = 0; index < panel->count; index++)
        {
            int foot = body.origin.y + panels_cap_foot(FONT_ANTONIO_12) + index * FULL_ROW_H;
            draw_row(ctx, &panel->field[index], span, foot, true, &panel->colours);
        }
        return;
    }

    const Field *first = &panel->field[0];
    char lines[2][LINE_LEN];
    int line_count = 0;

    if (panel->reason && !panel->place.bordered)
    {
        snprintf(lines[line_count++], LINE_LEN, "%s", panel->reason);
    }

    if (first->note[0])
    {
        snprintf(lines[line_count++], LINE_LEN, "%s", first->note);
    }

    // the other fields take the right hand column, so the first keeps to the left of it
    int stats_x = body.origin.x + STATS_X;
    int big_right = panel->count > 1 ? stats_x - ROW_GAP : right;
    int value_x = left;
    int foot = body.origin.y + TALL_BIG_FOOT;

    if (put_icon(ctx, panel, GRect(left, foot - 8 - TALL_GLYPH / 2, TALL_GLYPH, TALL_GLYPH)))
    {
        value_x += TALL_GLYPH + ICON_GAP;
    }

    put_value(ctx, first, s_big_fonts, ARRAY_LENGTH(s_big_fonts), GRect(value_x, 0, big_right - value_x, 0), foot,
              GTextAlignmentLeft, &panel->colours);

    if (line_count > 0)
    {
        put_small(ctx, lines[0], GRect(left, 0, big_right - left, 0), body.origin.y + TALL_SUB_FOOT, GTextAlignmentLeft,
                  panel->colours.subtitle);
    }

    for (int index = 1; index < panel->count; index++)
    {
        int row_foot = body.origin.y - TEXT_LIFT + (index - 1) * STATS_ROW_H * 2 + panels_cap_foot(FONT_ANTONIO_12) + 1;
        draw_row(ctx, &panel->field[index], GRect(stats_x, 0, right - stats_x, 0), row_foot, false, &panel->colours);
    }

    if (first->gauge >= 0)
    {
        panels_segments(ctx, left, body.origin.y + TALL_BAR_Y, right - left, NOTE_SEGMENTS, first->gauge * NOTE_SEGMENTS,
                        panel->colours.accent);
    }
}

void panel_plugin_draw(GContext *ctx, const OpsGrid *grid, uint8_t id, int slot)
{
    PluginPanel panel;
    read_panel(id, &panel);

    if (panel.count == 0)
    {
        // a free number shows a dash, the way an empty reading does
        panel.field[0] = (Field){.kind = READINGS_KIND_EMPTY, .gauge = -1, .label = "", .name = "", .value = "--"};
        panel.count = 1;
    }

    switch (plugin_id_shape(id))
    {
        case OPS_SHAPE_SINGLE:
            draw_single(ctx, grid, slot, &panel);
            break;
        case OPS_SHAPE_WIDE:
            draw_wide(ctx, panels_body(grid, slot, id), &panel);
            break;
        case OPS_SHAPE_TALL:
            draw_tall(ctx, panels_body(grid, slot, id), &panel);
            break;
        default:
            draw_full(ctx, panels_body(grid, slot, id), &panel);
            break;
    }
}

/** @} */
