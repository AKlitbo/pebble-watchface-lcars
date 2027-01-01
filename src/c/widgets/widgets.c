/**
 * @file widgets.c
 * @brief Painted overlays: battery gauge, bar labels, the slot glyphs, and the bluetooth and
 * quiet-time glyphs, drawn over the frame by the engine's overlays draw-slot.
 *
 * @ingroup watchface-lcars
 */
#include "widgets.h"

#include "layout.h"
#include "layout_culture.h"
#include "layout_klingon.h"
#include "layout_romulan.h"
#include "draw/fonts.h"
#include "draw/text.h"
#include "theme/theme.h"
#include "ui/icon_cache.h"

// --- LCARS skin primitives ---
// stateless painters (ctx in and pixels out) for the chrome only LCARS faces draw:
// the holder-box label and the segmented battery gauge

/**
 * @addtogroup watchface-lcars
 * @{
 */

/**
 * @brief Draw a label inside a black LCARS holder box, at the start or the end of its area.
 *
 * @param ctx The graphics context.
 * @param area The area to draw in.
 * @param text The label text.
 * @param font The font to use.
 * @param text_color The text colour.
 * @param pad Padding inside the box.
 * @param right True to sit the box at the area's right end.
 */
static void lcars_label(GContext *ctx, GRect area, const char *text, FontId font, GColor text_color, int pad,
                        bool right)
{
    // an ops slot set to show nothing hands over an empty word. painting it would leave a bare
    // black box on the bar, which reads as a label that failed to load rather than an empty slot
    if (!text || !text[0])
    {
        return;
    }

    GSize sz = graphics_text_layout_get_content_size(text, fonts_get(font), area, GTextOverflowModeFill, GTextAlignmentLeft);

    int box_w = sz.w + pad * 2;
    if (box_w > area.size.w)
    {
        box_w = area.size.w;
    }

    int box_x = right ? area.origin.x + area.size.w - box_w : area.origin.x;

    graphics_context_set_fill_color(ctx, GColorBlack);
    graphics_fill_rect(ctx, GRect(box_x, area.origin.y, box_w, area.size.h), 0, GCornerNone);

    // flush with the holder box. the drawn bar has a hard top edge so the label
    // needs no lift to sit on it
    text_put(ctx, text, font, GRect(box_x + pad, area.origin.y, box_w - pad, area.size.h + 4), GTextAlignmentLeft,
             text_color);
}

/**
 * @brief Draw one LCARS header bar: a rounded cap at each end with a square body between.
 *
 * The two notches that separate the caps from the body are not drawn. They are the black field
 * showing through the gap, which is what gives the bar its segmented LCARS look.
 *
 * @param ctx The graphics context.
 * @param area The whole bar including both caps.
 * @param cap The end-cap colour.
 * @param body The middle colour.
 */
static void lcars_bar(GContext *ctx, GRect area, GColor cap, GColor body)
{
    // half the cap's width rounds it into a proper half-pill. the SDK clamps a
    // radius bigger than the box so this is the largest one that still reads as a
    // curve rather than a corner
    graphics_context_set_fill_color(ctx, cap);
    graphics_fill_rect(ctx, GRect(area.origin.x, area.origin.y, BAR_CAP_W, area.size.h),
                       BAR_CAP_W / 2, GCornersLeft);
    graphics_fill_rect(ctx, GRect(area.origin.x + area.size.w - BAR_CAP_W, area.origin.y,
                                  BAR_CAP_W, area.size.h),
                       BAR_CAP_W / 2, GCornersRight);

    int inset = BAR_CAP_W + BAR_NOTCH;
    graphics_context_set_fill_color(ctx, body);
    graphics_fill_rect(ctx, GRect(area.origin.x + inset, area.origin.y,
                                  area.size.w - inset * 2, area.size.h),
                       0, GCornerNone);
}

/**
 * @brief Draw the 5-segment battery gauge, colour-coded by level.
 *
 * @param ctx The graphics context.
 * @param area The bounding box of the battery icon.
 * @param level Battery charge level percentage.
 * @param accent_color The outline and nub colour.
 * @param fill_color The lit-segment colour (already level- and theme-resolved).
 * @param flipped True to point the nub left and fill from the right, for a rail down the right.
 */
static void lcars_battery_gauge(GContext *ctx, GRect area, int level, GColor accent_color, GColor fill_color,
                                bool flipped)
{
    if (level < 0)
    {
        level = 0;
    }

    if (level > 100)
    {
        level = 100;
    }

    GRect body = area;
    int nub_x = flipped ? area.origin.x - 3 : area.origin.x + area.size.w;
    GRect nub = GRect(nub_x, area.origin.y + area.size.h / 4, 3, area.size.h / 2);

    graphics_context_set_fill_color(ctx, GColorBlack);
    graphics_fill_rect(ctx, body, 2, GCornersAll);
    graphics_fill_rect(ctx, nub, 1, flipped ? GCornersLeft : GCornersRight);

    GRect inner = GRect(body.origin.x + 2, body.origin.y + 2, body.size.w - 4, body.size.h - 4);

    const int segments = 5, gap = 2;
    int seg_w = (inner.size.w - (segments - 1) * gap) / segments;
    if (seg_w < 1)
    {
        seg_w = 1;
    }

    int lit = widgets_lit_cells(level, segments);
    if (lit == 0 && level > 0)
    {
        lit = 1;
    }

    for (int i = 0; i < segments; i++)
    {
        // a flipped gauge counts its cells from the right, so like the unflipped one it fills from the
        // end away from its nub
        int step = flipped ? segments - 1 - i : i;
        GRect cell = GRect(inner.origin.x + step * (seg_w + gap), inner.origin.y, seg_w, inner.size.h);

        // lit cells are filled solid and empty cells are hollow. a black interior with
        // an accent outline so the cell stays visible without reading as charged
        graphics_context_set_fill_color(ctx, i < lit ? fill_color : GColorBlack);
        graphics_fill_rect(ctx, cell, 1, GCornersAll);

        if (i >= lit)
        {
            graphics_context_set_stroke_color(ctx, accent_color);
            graphics_draw_round_rect(ctx, cell, 1);
        }
    }
}

/**
 * @brief Label definition mapping an area to its string text.
 */
typedef struct
{
    GRect area;
    const char *text;
} LcarsLabel;

/**
 * @brief Blit a transparent icon bitmap, skipping nulls.
 *
 * @param ctx The graphics context.
 * @param bmp The bitmap to draw.
 * @param r The destination rectangle.
 */
static void draw_icon(GContext *ctx, GBitmap *bmp, GRect r)
{
    if (!bmp)
    {
        return;
    }

    graphics_context_set_compositing_mode(ctx, GCompOpSet);  // honor PNG transparency
    graphics_draw_bitmap_in_rect(ctx, bmp, r);
}

// the ops glyphs come from the catalogue and are not all cut to the same shape: a thermometer is
// taller than it is wide. graphics_draw_bitmap_in_rect repeats a bitmap that is smaller than the
// box it is given, so the destination has to be the picture's own size or the glyph tiles
void widgets_draw_glyph(GContext *ctx, uint32_t res, GRect box)
{
    GBitmap *bmp = icon_get(res);
    if (!bmp)
    {
        return;
    }

    // on the Klingon layouts a glyph takes the reading colour beside it, since nothing else there is
    // white. the cache is emptied on leaving them, so the LCARS layouts get their white masters back
    if (layout_culture() != CULTURE_STARFLEET)
    {
        icon_tint(bmp, layout_colours().reading);
    }

    GSize sz = icon_size(res);
    draw_icon(ctx, bmp, GRect(box.origin.x + (box.size.w - sz.w) / 2,
                              box.origin.y + (box.size.h - sz.h) / 2,
                              sz.w, sz.h));
}

/** @brief Where a slot's bar starts on the screen, from its column and row in the grid. */
static GPoint slot_origin(const OpsChrome *chrome, int slot)
{
    const OpsGrid *grid = chrome->grid;

    return GPoint(ops_cell_x(grid, slot), grid->row_y[ops_cell_row(grid, slot)]);
}

/** @brief How wide a bar runs from the left column to the end of the right one, for a wide or full panel. */
static int span_width(const OpsChrome *chrome)
{
    const OpsGrid *grid = chrome->grid;

    return grid->col_x[grid->cols - 1] + OPS_BAR(0, 0).size.w - grid->col_x[0];
}

/**
 * @brief Whether a slot draws its own chrome at all.
 *
 * A slot a bigger panel covers does not. Its bar, word and glyph all belong to the panel, such as
 * the lower slot under a tall panel.
 *
 * @param chrome What the slots resolved to.
 * @param slot The slot index.
 * @return True when the slot owns its row.
 */
static bool slot_draws(const OpsChrome *chrome, int slot)
{
    return !chrome->covered[slot] && !chrome->bare[slot];
}

/** @brief Whether a slot's pick runs across both columns. */
static bool spans_columns(const OpsChrome *chrome, int slot)
{
    return chrome->shape[slot] == OPS_SHAPE_WIDE || chrome->shape[slot] == OPS_SHAPE_FULL;
}

/** @brief A slot's bar, stretched across both columns for a wide or full panel. */
static GRect slot_bar(const OpsChrome *chrome, int slot)
{
    GPoint at = slot_origin(chrome, slot);
    GRect bar = OPS_BAR(at.x, at.y);

    if (spans_columns(chrome, slot))
    {
        bar.size.w = span_width(chrome);
    }

    return bar;
}

/** @brief A slot's label box, with the longer room a stretched bar gives it. */
static GRect slot_label(const OpsChrome *chrome, int slot)
{
    GPoint at = slot_origin(chrome, slot);
    GRect label = OPS_LABEL(at.x, at.y);

    if (spans_columns(chrome, slot))
    {
        label.size.w = span_width(chrome) - (OPS_BAR(at.x, at.y).size.w - label.size.w);
    }

    return label;
}

/**
 * @brief How far a Klingon or Romulan panel's word starts from the left of its bar. Romulan's tile sits
 * ahead of it.
 *
 * @param culture The layout's look.
 * @return The gap in pixels.
 */
static int word_inset(Culture culture)
{
    return culture == CULTURE_ROMULAN ? ROMULAN_MARK_W + 2 : 0;
}

/**
 * @brief How wide the mark in a Klingon or Romulan panel header is.
 *
 * @param culture The layout's look.
 * @return The mark's width.
 */
static int mark_width(Culture culture)
{
    return culture == CULTURE_ROMULAN ? ROMULAN_MARK_W : KLINGON_MARK_W;
}

/**
 * @brief The room a Klingon or Romulan panel's word has in its bar: past Romulan's tile and short of
 * Klingon's triangle. With Bar Labels on the right the header is a mirror of the left one, so the box is
 * the left one flipped across the bar.
 *
 * @param bar The slot's bar.
 * @param culture The layout's look.
 * @param labels_right True when the word sits at the bar's right end.
 * @return The word's box.
 */
static GRect word_box(GRect bar, Culture culture, bool labels_right)
{
    int w = bar.size.w - mark_width(culture) - 4;
    int x = labels_right ? bar.origin.x + mark_width(culture) + 4 - word_inset(culture) : bar.origin.x + word_inset(culture);

    return GRect(x, bar.origin.y - 1, w, bar.size.h + 2);
}

/**
 * @brief The x of a piece of a header flipped across its bar, for the right-hand mirror of a left header.
 *
 * @param bar The slot's bar.
 * @param x The piece's left edge in the left header.
 * @param w The piece's width.
 * @param labels_right True to flip it.
 * @return The piece's left edge.
 */
static int mirrored_x(GRect bar, int x, int w, bool labels_right)
{
    return labels_right ? 2 * bar.origin.x + bar.size.w - x - w : x;
}

/**
 * @brief Draw one of the Klingon or Romulan layouts' panel headers in the layout's colours. Klingon's is
 * a thin rule from just past the word out to a triangle at the bar's right end. Romulan's is a small
 * slanted tile ahead of the word and a rule after it that turns down at the end, with a shorter one under
 * it. With Bar Labels on the right the whole header is a mirror of that, the tile's slant too. The word
 * itself is drawn with the labels.
 *
 * Each piece is laid out as the left header has it, then flipped across the bar for the right one.
 *
 * @param ctx The graphics context.
 * @param bar The slot's bar, stretched across both columns for a wide or full panel.
 * @param word The panel's word, so the rule starts clear of it.
 * @param culture The layout's look.
 * @param labels_right True for the mirrored header, with the word at the bar's right end.
 * @param blink True to draw the rule and the mark in one colour, for the panel blink.
 */
static void draw_angular_head(GContext *ctx, GRect bar, const char *word, Culture culture, bool labels_right, bool blink)
{
    int right = bar.origin.x + bar.size.w;
    int word_w = word[0] ? graphics_text_layout_get_content_size(word, fonts_get(FONT_ANTONIO_10), GRect(0, 0, bar.size.w, 20),
                                                                 GTextOverflowModeFill, GTextAlignmentLeft).w
                         : 0;
    int rule_x = bar.origin.x + word_inset(culture) + word_w + 3;

    CultureColours colours = layout_colours();

    if (blink)
    {
        colours.rule = colours.flash;
        colours.mark = colours.flash;
    }

    graphics_context_set_fill_color(ctx, colours.rule);

    if (culture == CULTURE_ROMULAN)
    {
        if (rule_x < right - ROMULAN_RULE_TURN)
        {
            int y = bar.origin.y + 3;
            int half = (right - rule_x) / 2;

            graphics_fill_rect(ctx, GRect(mirrored_x(bar, rule_x, right - rule_x, labels_right), y, right - rule_x, 1), 0, GCornerNone);
            graphics_fill_rect(ctx, GRect(mirrored_x(bar, right - 1, 1, labels_right), y, 1, ROMULAN_RULE_TURN), 0, GCornerNone);

            if (half >= ROMULAN_SHORT_RULE_MIN)
            {
                graphics_fill_rect(ctx, GRect(mirrored_x(bar, right - 2 - half, half, labels_right), y + 2, half, 1), 0, GCornerNone);
            }
        }

        // the tile is six rows of six, each row's start shifted so its top leans right like the frame's tiles,
        // and left in the mirror
        static const int8_t shift[6] = {2, 2, 1, 1, 0, 0};

        graphics_context_set_fill_color(ctx, colours.mark);

        for (int row = 0; row < 6; row++)
        {
            graphics_fill_rect(ctx, GRect(mirrored_x(bar, bar.origin.x + shift[row], 6, labels_right), bar.origin.y + 2 + row, 6, 1), 0, GCornerNone);
        }

        return;
    }

    int mark_x = right - KLINGON_MARK_W;

    if (rule_x < mark_x - 3)
    {
        graphics_fill_rect(ctx, GRect(mirrored_x(bar, rule_x, mark_x - 2 - rule_x, labels_right), bar.origin.y + 4, mark_x - 2 - rule_x, KLINGON_RULE_H), 0, GCornerNone);
    }

    // the triangle is a picture rather than a path, since its divots are a pixel or two across and a
    // path drawn that small fills them back in. it is the crown's own triangle, cut the same way. its shape
    // is the same both ways round, so the mirror only moves it, and a few half-shaded edge pixels stay as drawn
    GBitmap *mark = icon_get(RESOURCE_ID_IMAGE_KLINGON_MARK);

    if (mark)
    {
        icon_tint(mark, colours.mark);
        graphics_context_set_compositing_mode(ctx, GCompOpSet);
        graphics_draw_bitmap_in_rect(ctx, mark, GRect(mirrored_x(bar, mark_x, KLINGON_MARK_W, labels_right), bar.origin.y, KLINGON_MARK_W, gbitmap_get_bounds(mark).size.h));
        graphics_context_set_compositing_mode(ctx, GCompOpAssign);
    }
}

void widgets_draw_bars(GContext *ctx, const OpsChrome *chrome)
{
    if (chrome->culture != CULTURE_STARFLEET)
    {
        // in place of a bar, each panel gets a rule and a small mark beside its word
        for (int slot = 0; slot < ops_cell_count(chrome->grid); slot++)
        {
            if (slot_draws(chrome, slot))
            {
                draw_angular_head(ctx, slot_bar(chrome, slot), chrome->label[slot], chrome->culture,
                                  chrome->labels_right, chrome->blink[slot]);
            }
        }

        return;
    }

    uint8_t theme = stardate_active_theme();
    GColor cap = bar_cap_for_theme(theme);
    GColor body = bar_body_for_theme(theme);
    GColor flash = bar_flash_for_theme(theme);

    for (int slot = 0; slot < ops_cell_count(chrome->grid); slot++)
    {
        if (slot_draws(chrome, slot))
        {
            bool lit = chrome->blink[slot];

            lcars_bar(ctx, slot_bar(chrome, slot), lit ? flash : cap, lit ? flash : body);
        }
    }
}

/**
 * @brief The room a word has between a bar's two caps, for a word that sits at the bar's right end.
 *
 * @param bar The bar.
 * @return The bar less its caps.
 */
static GRect between_caps(GRect bar)
{
    return GRect(bar.origin.x + BAR_CAP_W, bar.origin.y, bar.size.w - 2 * BAR_CAP_W, bar.size.h);
}

void widgets_draw_labels(GContext *ctx, const OpsChrome *chrome)
{
    if (chrome->culture != CULTURE_STARFLEET)
    {
        // the word sits straight on the black in the theme's word colour, with no holder box behind it
        graphics_context_set_text_color(ctx, layout_colours().word);

        for (int slot = 0; slot < ops_cell_count(chrome->grid); slot++)
        {
            if (slot_draws(chrome, slot))
            {
                graphics_draw_text(ctx, chrome->label[slot], fonts_get(FONT_ANTONIO_10), word_box(slot_bar(chrome, slot), chrome->culture, chrome->labels_right),
                                   GTextOverflowModeTrailingEllipsis, chrome->labels_right ? GTextAlignmentRight : GTextAlignmentLeft, NULL);
            }
        }

        return;
    }

    GColor lbl_color = label_color_for_theme(stardate_active_theme());

    for (int slot = 0; slot < ops_cell_count(chrome->grid); slot++)
    {
        if (slot_draws(chrome, slot))
        {
            GRect area = chrome->labels_right ? between_caps(slot_bar(chrome, slot)) : slot_label(chrome, slot);
            lcars_label(ctx, area, chrome->label[slot], FONT_ANTONIO_10, lbl_color, 3, chrome->labels_right);
        }
    }
}

void widgets_draw_stardate(GContext *ctx, GRect bar, bool label_right)
{
    uint8_t theme = stardate_active_theme();

    lcars_bar(ctx, bar, bar_cap_for_theme(theme), bar_body_for_theme(theme));
    lcars_label(ctx, between_caps(bar), "STARDATE", FONT_ANTONIO_10, label_color_for_theme(theme), 3, label_right);
}

void widgets_draw_word(GContext *ctx, GRect area, const char *text, FontId font, bool right)
{
    lcars_label(ctx, area, text, font, label_color_for_theme(stardate_active_theme()), 3, right);
}

void widgets_draw_rail_word(GContext *ctx, GRect box, const char *text, FontId font, int drop, int radius,
                            bool lit)
{
    if (!lit)
    {
        graphics_context_set_fill_color(ctx, GColorBlack);
        graphics_fill_rect(ctx, box, 0, GCornerNone);
        graphics_context_set_stroke_color(ctx, GColorDarkGray);
        graphics_draw_round_rect(ctx, box, radius);
    }

    text_put(ctx, text, font, GRect(box.origin.x, box.origin.y + drop, box.size.w, box.size.h), GTextAlignmentCenter,
             lit ? GColorBlack : GColorDarkGray);
}

void widgets_draw_core(GContext *ctx, GRect first, int pitch, int cells, int lit)
{
    for (int cell = 0; cell < cells - lit; cell++)
    {
        GRect box = GRect(first.origin.x, first.origin.y + cell * pitch, first.size.w, first.size.h);

        graphics_context_set_fill_color(ctx, GColorBlack);
        graphics_fill_rect(ctx, box, 0, GCornerNone);
        graphics_context_set_stroke_color(ctx, GColorDarkGray);
        graphics_draw_rect(ctx, box);
    }
}

GColor widgets_slat_colour(int index, int lit)
{
    CultureColours colours = layout_colours();

    if (index >= lit)
    {
        return colours.unlit;
    }

    return index == lit - 1 ? colours.top : colours.lit;
}

void widgets_draw_slats(GContext *ctx, int x, int top, int bottom, int w, bool right, int lean, int pct)
{
    int count = (bottom - top) / CULTURE_SLAT_PITCH;
    int lit = widgets_lit_cells(pct, count);

    // a slat on the left has its top edge shifted right, toward the face, and one on the right the other way
    GPoint lean_right[4] = {GPoint(2, 0), GPoint(w + 2, 0), GPoint(w, CULTURE_SLAT_H), GPoint(0, CULTURE_SLAT_H)};
    GPoint lean_left[4] = {GPoint(0, 0), GPoint(w, 0), GPoint(w + 2, CULTURE_SLAT_H), GPoint(2, CULTURE_SLAT_H)};
    GPathInfo info = {.num_points = 4, .points = right ? lean_left : lean_right};
    GPath *path = gpath_create(&info);

    for (int n = 0; n < count; n++)
    {
        int y = bottom - (n + 1) * CULTURE_SLAT_PITCH;
        int shift = lean ? (bottom - y) / lean : 0;

        graphics_context_set_fill_color(ctx, widgets_slat_colour(n, lit));
        gpath_move_to(path, GPoint(right ? x - shift : x + shift, y));
        gpath_draw_filled(ctx, path);
    }

    gpath_destroy(path);
}

void widgets_draw_battery(GContext *ctx, int level, GRect box, bool flipped)
{
    uint8_t theme = stardate_active_theme();
    GColor accent = panel_accent_for_theme(theme);
    GColor fill = battery_fill_for_theme(theme, level);
    lcars_battery_gauge(ctx, box, level, accent, fill, flipped);
}

void widgets_draw_glyphs(GContext *ctx, const OpsChrome *chrome)
{
    // the cache loads each glyph once and hands back the same picture on later paints
    for (int slot = 0; slot < ops_cell_count(chrome->grid); slot++)
    {
        if (!slot_draws(chrome, slot))
        {
            continue;
        }

        GPoint at = slot_origin(chrome, slot);

        // a glyph drawn in code takes white, or the reading colour on the Klingon and Romulan layouts, the
        // same as a resource glyph
        if (chrome->glyph[slot])
        {
            chrome->glyph[slot](ctx, OPS_GLYPH(at.x, at.y),
                                layout_culture() != CULTURE_STARFLEET ? layout_colours().reading : GColorWhite);
        }
        // a slot showing nothing hands over 0 and the cache has no picture for that
        else if (chrome->icon[slot])
        {
            widgets_draw_glyph(ctx, chrome->icon[slot], OPS_GLYPH(at.x, at.y));
        }
    }
}

void widgets_draw_status(GContext *ctx, GRect bt_box, GRect qt_box, bool bt_show, bool bt_connected, bool qt_show,
                         bool qt_active)
{
    if (bt_show)
    {
        GBitmap *bt = icon_get(bt_connected ? RESOURCE_ID_ICON_BLUETOOTH : RESOURCE_ID_ICON_BLUETOOTH_SLASH);
        icon_tint(bt, GColorBlack);  // the same colour as a word on that block
        draw_icon(ctx, bt, bt_box);
    }

    if (qt_show && qt_active)
    {
        // a muted speaker while Quiet Time holds, and nothing when sound is on
        GBitmap *qt = icon_get(RESOURCE_ID_ICON_VOLUME_MUTED);
        icon_tint(qt, GColorBlack);
        draw_icon(ctx, qt, qt_box);
    }
}

/** @} */
