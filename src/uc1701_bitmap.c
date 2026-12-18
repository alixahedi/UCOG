/**
 * @file    uc1701_bitmap.c
 * @brief   Monochrome bitmap blit.
 */
#include "uc1701_bitmap.h"

static int bit_at(const uc1701_bitmap_t *bmp, uint16_t x, uint16_t y)
{
    const uint8_t *row;
    uint8_t byte;
    if ((bmp == 0) || (bmp->bits == 0) || (x >= bmp->width) || (y >= bmp->height)) {
        return 0;
    }
    row = bmp->bits + ((uint32_t)y * (uint32_t)bmp->stride);
    byte = row[x >> 3];
    return (byte & (uint8_t)(0x80U >> (x & 7U))) ? 1 : 0;
}

void uc1701_lcd_draw_bitmap(uc1701_lcd_t *lcd, int16_t x, int16_t y,
                            const uc1701_bitmap_t *bmp, uint8_t color)
{
    uc1701_lcd_draw_bitmap_scaled(lcd, x, y, bmp, 1U, 1U, color);
}

void uc1701_lcd_draw_bitmap_scaled(uc1701_lcd_t *lcd, int16_t x, int16_t y,
                                   const uc1701_bitmap_t *bmp,
                                   uint8_t scale_x, uint8_t scale_y,
                                   uint8_t color)
{
    uint16_t px;
    uint16_t py;
    uint8_t sx;
    uint8_t sy;

    if ((lcd == 0) || (bmp == 0) || (bmp->bits == 0)) {
        return;
    }
    if (scale_x == 0U) {
        scale_x = 1U;
    }
    if (scale_y == 0U) {
        scale_y = 1U;
    }

    for (py = 0U; py < bmp->height; py++) {
        for (px = 0U; px < bmp->width; px++) {
            if (!bit_at(bmp, px, py)) {
                continue;
            }
            for (sy = 0U; sy < scale_y; sy++) {
                for (sx = 0U; sx < scale_x; sx++) {
                    uc1701_lcd_set_pixel(
                        lcd,
                        (int16_t)(x + (int16_t)(px * scale_x) + (int16_t)sx),
                        (int16_t)(y + (int16_t)(py * scale_y) + (int16_t)sy),
                        color);
                }
            }
        }
    }
}
