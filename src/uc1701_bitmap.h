/**
 * @file    uc1701_bitmap.h
 * @brief   Monochrome bitmap blit for uc1701_lcd.
 *
 * Bit format: row-major, each row is `stride` bytes, MSB = leftmost pixel.
 * Only set bits are drawn (transparent background).
 */
#ifndef UC1701_BITMAP_H
#define UC1701_BITMAP_H

#include <stdint.h>
#include "uc1701_lcd.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint16_t width;   /* pixels */
    uint16_t height;  /* pixels */
    uint16_t stride;  /* bytes per row (usually (width + 7) / 8) */
    const uint8_t *bits;
} uc1701_bitmap_t;

/** Draw bitmap at (x,y). Set bits → `color` (0 or 1). */
void uc1701_lcd_draw_bitmap(uc1701_lcd_t *lcd, int16_t x, int16_t y,
                            const uc1701_bitmap_t *bmp, uint8_t color);

/** Same, each source pixel becomes scale_x × scale_y block. */
void uc1701_lcd_draw_bitmap_scaled(uc1701_lcd_t *lcd, int16_t x, int16_t y,
                                   const uc1701_bitmap_t *bmp,
                                   uint8_t scale_x, uint8_t scale_y,
                                   uint8_t color);

/* Built-in sample: Persian "سلام دنیا" (pre-rasterized, 2×). */
extern const uc1701_bitmap_t bmp_fa_salam_donya;
/* Small checker for verifying blit. */
extern const uc1701_bitmap_t bmp_checker_16x16;

#ifdef __cplusplus
}
#endif

#endif /* UC1701_BITMAP_H */
