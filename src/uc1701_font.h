/**
 * @file    uc1701_font.h
 * @brief   Selectable bitmap fonts for uc1701_lcd.
 */
#ifndef UC1701_FONT_H
#define UC1701_FONT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Glyph packing: how bits map to pixels. */
typedef enum {
    /* 5x7 GLCD: each byte is one column, bit0 = top row */
    UC1701_FONT_COL_LSB_TOP = 0,
    /* font8x8: each byte is one row, bit0 = leftmost pixel */
    UC1701_FONT_ROW_LSB_LEFT = 1
} uc1701_font_encoding_t;

typedef struct uc1701_font {
    const char *name;          /* short label for demos */
    uint8_t glyph_w;           /* bitmap width in px */
    uint8_t glyph_h;           /* bitmap height in px */
    uint8_t advance;           /* cursor step including gap */
    uint8_t scale_x;           /* 1 or 2 */
    uint8_t scale_y;           /* 1 or 2 */
    uint8_t first;             /* first ASCII code in table */
    uint8_t last;              /* last ASCII code in table */
    uc1701_font_encoding_t enc;
    /** Pointer to glyph[0]; stride = bytes per glyph */
    const uint8_t *data;
    uint8_t bytes_per_glyph;
} uc1701_font_t;

/* Built-in fonts (ASCII printable subset) */
extern const uc1701_font_t uc1701_font_5x7;     /* classic small */
extern const uc1701_font_t uc1701_font_8x8;     /* VGA / public domain */
extern const uc1701_font_t uc1701_font_8x16;    /* VGA tall (2x height) */
extern const uc1701_font_t uc1701_font_16x16;   /* VGA large (2x2) */

#define UC1701_FONT_COUNT 4U

const uc1701_font_t *uc1701_font_by_index(uint8_t index);
int16_t uc1701_font_step_x(const uc1701_font_t *font);
int16_t uc1701_font_cell_height(const uc1701_font_t *font);

#ifdef __cplusplus
}
#endif

#endif /* UC1701_FONT_H */
