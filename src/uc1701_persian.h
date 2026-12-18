/**
 * @file    uc1701_persian.h
 * @brief   UTF-8 Persian (Farsi) text: reshape + RTL + selectable sizes.
 *
 *   uc1701_lcd_draw_string_fa_ex(&lcd, &uc1701_fa_font_8x8, 0, 10,
 *                                u8"سلام دنیا", 1);
 */
#ifndef UC1701_PERSIAN_H
#define UC1701_PERSIAN_H

#include <stdint.h>
#include "uc1701_lcd.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Base glyph cell height before scale (column bitmaps are 8 rows). */
#define UC1701_FA_GLYPH_BASE_H  8U

typedef struct uc1701_fa_font {
    const char *name;
    uint8_t scale_x;   /* 1 or 2 */
    uint8_t scale_y;   /* 1 or 2 */
} uc1701_fa_font_t;

extern const uc1701_fa_font_t uc1701_fa_font_8x8;    /* normal */
extern const uc1701_fa_font_t uc1701_fa_font_8x16;   /* tall */
extern const uc1701_fa_font_t uc1701_fa_font_16x8;   /* wide */
extern const uc1701_fa_font_t uc1701_fa_font_16x16;  /* large */

#define UC1701_FA_FONT_COUNT  4U

const uc1701_fa_font_t *uc1701_fa_font_by_index(uint8_t index);
int16_t uc1701_fa_font_height(const uc1701_fa_font_t *font);

/** Measure / draw with explicit font. */
int16_t uc1701_lcd_measure_string_fa_ex(const uc1701_fa_font_t *font,
                                        const char *utf8);
int16_t uc1701_lcd_draw_string_fa_ex(uc1701_lcd_t *lcd,
                                     const uc1701_fa_font_t *font,
                                     int16_t x, int16_t y,
                                     const char *utf8, uint8_t color);

/** Convenience: default 8×8 font. */
int16_t uc1701_lcd_measure_string_fa(const char *utf8);
int16_t uc1701_lcd_draw_string_fa(uc1701_lcd_t *lcd, int16_t x, int16_t y,
                                  const char *utf8, uint8_t color);

#ifdef __cplusplus
}
#endif

#endif /* UC1701_PERSIAN_H */
