/**
 * @file panel_plugin.c
 * @brief The Plugin panel. It reads its record in READINGS_PANELS by its watch number and draws its fields
 * with the pieces the face's own panels use, so it sits on their lines and takes their bar in each frame
 * style.
 *
 * Every panel draws in the theme with its bar and the reading's name, whatever header, border, and colours
 * its record names. The settings page offers none of them, and a panel imported from a face that does, or
 * saved by an older page, then looks like LCARS's own. The record still carries the fields, and this reads
 * past them.
 *
 * @ingroup watchface-lcars
 */
#include "widgets/panel_plugin.h"

#include "layout.h"
#include "draw/fonts.h"
#include "draw/text.h"
#include "io/stores/readings_store.h"
#include "ops/plugin_ids.h"
#include "ops/plugin_word.h"
#include "ui/icon_cache.h"
#include "ui/readings_fields.h"
#include "widgets/panel_parts.h"
#include "wire/readings_panels.h"

#include <stdio.h>
#include <string.h>

/**
 * @addtogroup watchface-lcars
 * @{
 */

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

/** @brief The theme's colours a panel draws in. */
typedef struct
{
    GColor value;    ///< The readings, and a plugin's icon that takes a tint
    GColor subtitle; ///< The units, names, and captions
    GColor accent;   ///< The lit part of the bar
} PluginColours;

/** @brief Everything one panel needs to draw, read once a paint. */
typedef struct
{
    ReadingsPanelPlace place;                       ///< Its record
    ReadingsField field[READINGS_PANEL_FIELDS_MAX]; ///< The fields it shows, in order
    int count;                                      ///< How many of them
    char note[LINE_LEN];                            ///< The first field's goal caption on one line, or ""
    const char *reason;                             ///< Why the first field has no reading, or NULL
    PluginColours colours;                          ///< The colours it draws in
} PluginPanel;

/**
 * @brief Reads a panel's record and its fields, and works out its colours and why its reading is missing.
 *
 * A free number, one the settings page placed no panel on, reads as no fields, and draws as a dash under
 * a PLUGIN bar.
 */
static void read_panel(uint8_t id, PluginPanel *panel)
{
    panel->count = readings_panel_fields(plugin_id_number(id), plugin_id_room(id), &panel->place, panel->field);
    panel->reason = NULL;
    panel->note[0] = '\0';

    if (panel->count > 0)
    {
        const ReadingsField *first = &panel->field[0];

        panel->reason = readings_reason(first->kind, panel->place.complication != 0);
        // LCARS writes a goal's caption as one line, the OF line and its word with a space between
        snprintf(panel->note, sizeof(panel->note), first->word[0] ? "%s %s" : "%s", first->of_line, first->word);
    }

    uint8_t theme = stardate_active_theme();

    panel->colours = (PluginColours){
        .value = panels_reading_colour(),
        .subtitle = panels_label_colour(theme),
        .accent = panels_segment_lit(theme),
    };

    // a reading the panel cannot show draws its dash in the caption colour, so it reads as missing
    if (panel->reason)
    {
        panel->colours.value = panel->colours.subtitle;
    }
}

const char *panel_plugin_word(uint8_t id)
{
    PluginPanel panel;
    read_panel(id, &panel);

    if (panel.count == 0)
    {
        return "PLUGIN";
    }

    // the store owns the words, and they hold until its next strip, which comes after this paint
    const ReadingsField *first = &panel.field[0];

    return plugin_word(first->kind, panel.place.complication != 0, first->label, first->name);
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
static int put_value(GContext *ctx, const ReadingsField *field, const FontId *sizes, int count, GRect span, int foot,
                     GTextAlignment align, const PluginColours *colours)
{
    char value[READINGS_FIELD_VALUE_LEN];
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
static void field_line(const ReadingsField *field, char *out, size_t n)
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
        icon_tint((GBitmap *)icon, panel->colours.value);
    }

    GSize size = gbitmap_get_bounds(icon).size;
    graphics_context_set_compositing_mode(ctx, GCompOpSet);
    graphics_draw_bitmap_in_rect(ctx, icon, GRect(box.origin.x + (box.size.w - size.w) / 2,
                                                  box.origin.y + (box.size.h - size.h) / 2, size.w, size.h));
    graphics_context_set_compositing_mode(ctx, GCompOpAssign);

    return true;
}

/**
 * @brief The small lines a panel has to say under or beside its value, in the order they give way: a
 * goal's caption, then the other fields. Why a reading is missing is the bar's word.
 *
 * @return How many lines it wrote.
 */
static int caption_lines(const PluginPanel *panel, char lines[][LINE_LEN], int max)
{
    int count = 0;

    if (panel->count > 0 && panel->note[0] && count < max)
    {
        snprintf(lines[count++], LINE_LEN, "%s", panel->note);
    }

    for (int index = 1; index < panel->count && count < max; index++)
    {
        field_line(&panel->field[index], lines[count++], LINE_LEN);
    }

    return count;
}

/**
 * @brief One row of a Rows style panel: the field's name at the left, its value at the right, and a bar
 * between them for a reading with a range, where the row has room for one.
 */
static void draw_row(GContext *ctx, const ReadingsField *field, GRect span, int foot, bool bar, const PluginColours *colours)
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
    const ReadingsField *first = &panel->field[0];
    int left = body.origin.x + 3;
    int right = body.origin.x + body.size.w - WIDE_RIGHT;
    int foot = body.origin.y - TEXT_LIFT + panels_cap_foot(FONT_ANTONIO_16);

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

    if (panel->place.style == READINGS_STYLE_ROWS && panel->count > 1)
    {
        for (int index = 0; index < panel->count; index++)
        {
            int foot = body.origin.y + panels_cap_foot(FONT_ANTONIO_12) + index * TALL_ROW_H;
            draw_row(ctx, &panel->field[index], span, foot, false, &panel->colours);
        }
        return;
    }

    const ReadingsField *first = &panel->field[0];

    // the icon and the value are centred together, the way the tall panels centre a glyph and its reading
    bool tint = false;
    bool has_icon = icon_of(panel, &tint) != NULL;
    int icon_room = has_icon ? TALL_GLYPH + ICON_GAP : 0;
    GRect value_span = GRect(span.origin.x + icon_room, 0, span.size.w - icon_room, 0);
    int foot = body.origin.y + TALL_BIG_FOOT;

    if (has_icon)
    {
        char measure[READINGS_FIELD_VALUE_LEN];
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

    if (panel->place.style == READINGS_STYLE_ROWS && panel->count > 1)
    {
        for (int index = 0; index < panel->count; index++)
        {
            int foot = body.origin.y + panels_cap_foot(FONT_ANTONIO_12) + index * FULL_ROW_H;
            draw_row(ctx, &panel->field[index], span, foot, true, &panel->colours);
        }
        return;
    }

    const ReadingsField *first = &panel->field[0];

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

    if (panel->note[0])
    {
        put_small(ctx, panel->note, GRect(left, 0, big_right - left, 0), body.origin.y + TALL_SUB_FOOT, GTextAlignmentLeft,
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
        panel.field[0] = (ReadingsField){.kind = READINGS_KIND_EMPTY, .gauge = -1, .label = "", .name = "", .value = "--"};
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
