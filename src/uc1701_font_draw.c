/**
 * @file    uc1701_font_draw.c
 * @brief   Draw text with any uc1701_font_t.
 */
#include "uc1701_lcd.h"
#include "uc1701_font.h"

static const uint8_t *glyph_ptr(const uc1701_font_t *font, char c)
{
    uint8_t code = (uint8_t)c;
    if ((code < font->first) || (code > font->last)) {
        code = (uint8_t)'?';
        if ((code < font->first) || (code > font->last)) {
            code = font->first;
        }
    }
    return font->data + (uint32_t)(code - font->first) * font->bytes_per_glyph;
}

static void draw_glyph(uc1701_lcd_t *lcd, const uc1701_font_t *font,
                       int16_t x, int16_t y, char c, uint8_t color)
{
    const uint8_t *g = glyph_ptr(font, c);
    uint8_t sx = (font->scale_x == 0U) ? 1U : font->scale_x;
    uint8_t sy = (font->scale_y == 0U) ? 1U : font->scale_y;
    uint8_t row;
    uint8_t col;

    if (font->enc == UC1701_FONT_COL_LSB_TOP) {
        for (col = 0U; col < font->glyph_w; col++) {
            uint8_t bits = g[col];
            for (row = 0U; row < font->glyph_h; row++) {
                if (bits & (uint8_t)(1U << row)) {
                    uint8_t dx;
                    uint8_t dy;
                    for (dy = 0U; dy < sy; dy++) {
                        for (dx = 0U; dx < sx; dx++) {
                            uc1701_lcd_set_pixel(
                                lcd,
                                (int16_t)(x + (int16_t)(col * sx) + (int16_t)dx),
                                (int16_t)(y + (int16_t)(row * sy) + (int16_t)dy),
                                color);
                        }
                    }
                }
            }
        }
    } else {
        /* ROW_LSB_LEFT: g[row] bit0 = left */
        for (row = 0U; row < font->glyph_h; row++) {
            uint8_t bits = g[row];
            for (col = 0U; col < font->glyph_w; col++) {
                if (bits & (uint8_t)(1U << col)) {
                    uint8_t dx;
                    uint8_t dy;
                    for (dy = 0U; dy < sy; dy++) {
                        for (dx = 0U; dx < sx; dx++) {
                            uc1701_lcd_set_pixel(
                                lcd,
                                (int16_t)(x + (int16_t)(col * sx) + (int16_t)dx),
                                (int16_t)(y + (int16_t)(row * sy) + (int16_t)dy),
                                color);
                        }
                    }
                }
            }
        }
    }
}

int16_t uc1701_font_step_x(const uc1701_font_t *font)
{
    if (font == 0) {
        return 0;
    }
    return (int16_t)font->advance;
}

int16_t uc1701_font_cell_height(const uc1701_font_t *font)
{
    uint8_t sy;
    if (font == 0) {
        return 0;
    }
    sy = (font->scale_y == 0U) ? 1U : font->scale_y;
    return (int16_t)(font->glyph_h * sy);
}

void uc1701_lcd_draw_text(uc1701_lcd_t *lcd, const uc1701_font_t *font,
                          int16_t x, int16_t y, const char *s, uint8_t color)
{
    int16_t cx = x;
    int16_t adv;
    if ((lcd == 0) || (font == 0) || (s == 0)) {
        return;
    }
    adv = uc1701_font_step_x(font);
    while (*s) {
        draw_glyph(lcd, font, cx, y, *s++, color);
        cx = (int16_t)(cx + adv);
    }
}
