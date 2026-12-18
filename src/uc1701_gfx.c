/**
 * @file    uc1701_gfx.c
 * @brief   Framebuffer drawing primitives for uc1701_lcd_t.
 */
#include "uc1701_lcd.h"
#include <string.h>

/* 5x7 font, 5 columns, bit0 = top row. ASCII 32..126 */
static const uint8_t s_font5x7[][5] = {
    {0x00,0x00,0x00,0x00,0x00}, {0x00,0x00,0x5F,0x00,0x00}, {0x00,0x07,0x00,0x07,0x00},
    {0x14,0x7F,0x14,0x7F,0x14}, {0x24,0x2A,0x7F,0x2A,0x12}, {0x23,0x13,0x08,0x64,0x62},
    {0x36,0x49,0x55,0x22,0x50}, {0x00,0x05,0x03,0x00,0x00}, {0x00,0x1C,0x22,0x41,0x00},
    {0x00,0x41,0x22,0x1C,0x00}, {0x08,0x2A,0x1C,0x2A,0x08}, {0x08,0x08,0x3E,0x08,0x08},
    {0x00,0x50,0x30,0x00,0x00}, {0x08,0x08,0x08,0x08,0x08}, {0x00,0x60,0x60,0x00,0x00},
    {0x20,0x10,0x08,0x04,0x02}, {0x3E,0x51,0x49,0x45,0x3E}, {0x00,0x42,0x7F,0x40,0x00},
    {0x42,0x61,0x51,0x49,0x46}, {0x21,0x41,0x45,0x4B,0x31}, {0x18,0x14,0x12,0x7F,0x10},
    {0x27,0x45,0x45,0x45,0x39}, {0x3C,0x4A,0x49,0x49,0x30}, {0x01,0x71,0x09,0x05,0x03},
    {0x36,0x49,0x49,0x49,0x36}, {0x06,0x49,0x49,0x29,0x1E}, {0x00,0x36,0x36,0x00,0x00},
    {0x00,0x56,0x36,0x00,0x00}, {0x00,0x08,0x14,0x22,0x41}, {0x14,0x14,0x14,0x14,0x14},
    {0x41,0x22,0x14,0x08,0x00}, {0x02,0x01,0x51,0x09,0x06}, {0x32,0x49,0x79,0x41,0x3E},
    {0x7E,0x11,0x11,0x11,0x7E}, {0x7F,0x49,0x49,0x49,0x36}, {0x3E,0x41,0x41,0x41,0x22},
    {0x7F,0x41,0x41,0x22,0x1C}, {0x7F,0x49,0x49,0x49,0x41}, {0x7F,0x09,0x09,0x01,0x01},
    {0x3E,0x41,0x41,0x51,0x32}, {0x7F,0x08,0x08,0x08,0x7F}, {0x00,0x41,0x7F,0x41,0x00},
    {0x20,0x40,0x41,0x3F,0x01}, {0x7F,0x08,0x14,0x22,0x41}, {0x7F,0x40,0x40,0x40,0x40},
    {0x7F,0x02,0x04,0x02,0x7F}, {0x7F,0x04,0x08,0x10,0x7F}, {0x3E,0x41,0x41,0x41,0x3E},
    {0x7F,0x09,0x09,0x09,0x06}, {0x3E,0x41,0x51,0x21,0x5E}, {0x7F,0x09,0x19,0x29,0x46},
    {0x46,0x49,0x49,0x49,0x31}, {0x01,0x01,0x7F,0x01,0x01}, {0x3F,0x40,0x40,0x40,0x3F},
    {0x1F,0x20,0x40,0x20,0x1F}, {0x7F,0x20,0x18,0x20,0x7F}, {0x63,0x14,0x08,0x14,0x63},
    {0x03,0x04,0x78,0x04,0x03}, {0x61,0x51,0x49,0x45,0x43}, {0x00,0x7F,0x41,0x41,0x00},
    {0x02,0x04,0x08,0x10,0x20}, {0x00,0x41,0x41,0x7F,0x00}, {0x04,0x02,0x01,0x02,0x04},
    {0x40,0x40,0x40,0x40,0x40}, {0x00,0x01,0x02,0x04,0x00}, {0x20,0x54,0x54,0x54,0x78},
    {0x7F,0x48,0x44,0x44,0x38}, {0x38,0x44,0x44,0x44,0x20}, {0x38,0x44,0x44,0x48,0x7F},
    {0x38,0x54,0x54,0x54,0x18}, {0x08,0x7E,0x09,0x01,0x02}, {0x08,0x14,0x54,0x54,0x3C},
    {0x7F,0x08,0x04,0x04,0x78}, {0x00,0x44,0x7D,0x40,0x00}, {0x20,0x40,0x44,0x3D,0x00},
    {0x7F,0x10,0x28,0x44,0x00}, {0x00,0x41,0x7F,0x40,0x00}, {0x7C,0x04,0x18,0x04,0x78},
    {0x7C,0x08,0x04,0x04,0x78}, {0x38,0x44,0x44,0x44,0x38}, {0x7C,0x14,0x14,0x14,0x08},
    {0x08,0x14,0x14,0x18,0x7C}, {0x7C,0x08,0x04,0x04,0x08}, {0x48,0x54,0x54,0x54,0x20},
    {0x04,0x3F,0x44,0x40,0x20}, {0x3C,0x40,0x40,0x20,0x7C}, {0x1C,0x20,0x40,0x20,0x1C},
    {0x3C,0x40,0x30,0x40,0x3C}, {0x44,0x28,0x10,0x28,0x44}, {0x0C,0x50,0x50,0x50,0x3C},
    {0x44,0x64,0x54,0x4C,0x44}, {0x00,0x08,0x36,0x41,0x00}, {0x00,0x00,0x7F,0x00,0x00},
    {0x00,0x41,0x36,0x08,0x00}, {0x08,0x04,0x08,0x10,0x08}
};

static uint16_t fb_stride(const uc1701_lcd_t *lcd)
{
    return lcd->cfg.display.width;
}

void uc1701_lcd_clear(uc1701_lcd_t *lcd, uint8_t color)
{
    uint32_t bytes;
    if (lcd == 0) {
        return;
    }
    bytes = (uint32_t)lcd->cfg.display.width *
            ((uint32_t)lcd->cfg.display.height / 8U);
    if (bytes > sizeof(lcd->fb)) {
        bytes = sizeof(lcd->fb);
    }
    memset(lcd->fb, color ? 0xFFU : 0x00U, bytes);
}

void uc1701_lcd_set_pixel(uc1701_lcd_t *lcd, int16_t x, int16_t y, uint8_t color)
{
    uint16_t page;
    uint8_t mask;
    uint16_t w;
    uint16_t h;
    if (lcd == 0) {
        return;
    }
    w = lcd->cfg.display.width;
    h = lcd->cfg.display.height;
    if ((x < 0) || (y < 0) || (x >= (int16_t)w) || (y >= (int16_t)h)) {
        return;
    }
    page = (uint16_t)(y >> 3);
    mask = (uint8_t)(1U << (y & 7));
    if (color) {
        lcd->fb[page * fb_stride(lcd) + (uint16_t)x] |= mask;
    } else {
        lcd->fb[page * fb_stride(lcd) + (uint16_t)x] &= (uint8_t)(~mask);
    }
}

uint8_t uc1701_lcd_get_pixel(const uc1701_lcd_t *lcd, int16_t x, int16_t y)
{
    uint16_t page;
    uint8_t mask;
    if (lcd == 0) {
        return 0U;
    }
    if ((x < 0) || (y < 0) ||
        (x >= (int16_t)lcd->cfg.display.width) ||
        (y >= (int16_t)lcd->cfg.display.height)) {
        return 0U;
    }
    page = (uint16_t)(y >> 3);
    mask = (uint8_t)(1U << (y & 7));
    return (lcd->fb[page * fb_stride(lcd) + (uint16_t)x] & mask) ? 1U : 0U;
}

void uc1701_lcd_draw_line(uc1701_lcd_t *lcd, int16_t x0, int16_t y0,
                          int16_t x1, int16_t y1, uint8_t color)
{
    int16_t dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
    int16_t sx = (x0 < x1) ? 1 : -1;
    int16_t dy = (y1 > y0) ? (y0 - y1) : (y1 - y0);
    int16_t sy = (y0 < y1) ? 1 : -1;
    int16_t err = dx + dy;
    for (;;) {
        int16_t e2;
        uc1701_lcd_set_pixel(lcd, x0, y0, color);
        if ((x0 == x1) && (y0 == y1)) {
            break;
        }
        e2 = (int16_t)(2 * err);
        if (e2 >= dy) {
            err = (int16_t)(err + dy);
            x0 = (int16_t)(x0 + sx);
        }
        if (e2 <= dx) {
            err = (int16_t)(err + dx);
            y0 = (int16_t)(y0 + sy);
        }
    }
}

void uc1701_lcd_draw_rect(uc1701_lcd_t *lcd, int16_t x, int16_t y,
                          int16_t w, int16_t h, uint8_t color)
{
    if ((w <= 0) || (h <= 0)) {
        return;
    }
    uc1701_lcd_draw_line(lcd, x, y, (int16_t)(x + w - 1), y, color);
    uc1701_lcd_draw_line(lcd, x, (int16_t)(y + h - 1),
                         (int16_t)(x + w - 1), (int16_t)(y + h - 1), color);
    uc1701_lcd_draw_line(lcd, x, y, x, (int16_t)(y + h - 1), color);
    uc1701_lcd_draw_line(lcd, (int16_t)(x + w - 1), y,
                         (int16_t)(x + w - 1), (int16_t)(y + h - 1), color);
}

void uc1701_lcd_fill_rect(uc1701_lcd_t *lcd, int16_t x, int16_t y,
                          int16_t w, int16_t h, uint8_t color)
{
    int16_t yy;
    if ((w <= 0) || (h <= 0)) {
        return;
    }
    for (yy = y; yy < (y + h); yy++) {
        uc1701_lcd_draw_line(lcd, x, yy, (int16_t)(x + w - 1), yy, color);
    }
}

void uc1701_lcd_draw_circle(uc1701_lcd_t *lcd, int16_t x0, int16_t y0,
                            int16_t r, uint8_t color)
{
    int16_t x = -r;
    int16_t y = 0;
    int16_t err = 2 - 2 * r;
    if (r <= 0) {
        return;
    }
    do {
        uc1701_lcd_set_pixel(lcd, (int16_t)(x0 - x), (int16_t)(y0 + y), color);
        uc1701_lcd_set_pixel(lcd, (int16_t)(x0 - y), (int16_t)(y0 - x), color);
        uc1701_lcd_set_pixel(lcd, (int16_t)(x0 + x), (int16_t)(y0 - y), color);
        uc1701_lcd_set_pixel(lcd, (int16_t)(x0 + y), (int16_t)(y0 + x), color);
        r = err;
        if (r <= y) {
            err += ++y * 2 + 1;
        }
        if ((r > x) || (err > y)) {
            err += ++x * 2 + 1;
        }
    } while (x < 0);
}

void uc1701_lcd_fill_circle(uc1701_lcd_t *lcd, int16_t x0, int16_t y0,
                            int16_t r, uint8_t color)
{
    int16_t y;
    if (r <= 0) {
        return;
    }
    for (y = -r; y <= r; y++) {
        int16_t xspan = 0;
        int16_t yy = (y < 0) ? (int16_t)(-y) : y;
        while ((xspan * xspan + yy * yy) <= (r * r)) {
            xspan++;
        }
        xspan--;
        uc1701_lcd_draw_line(lcd, (int16_t)(x0 - xspan), (int16_t)(y0 + y),
                             (int16_t)(x0 + xspan), (int16_t)(y0 + y), color);
    }
}

void uc1701_lcd_draw_char(uc1701_lcd_t *lcd, int16_t x, int16_t y,
                          char c, uint8_t color)
{
    uint8_t idx;
    uint8_t col;
    uint8_t row;
    if ((c < 32) || (c > 126)) {
        c = '?';
    }
    idx = (uint8_t)(c - 32);
    for (col = 0U; col < 5U; col++) {
        uint8_t line = s_font5x7[idx][col];
        for (row = 0U; row < 7U; row++) {
            if (line & (1U << row)) {
                uc1701_lcd_set_pixel(lcd, (int16_t)(x + (int16_t)col),
                                     (int16_t)(y + (int16_t)row), color);
            }
        }
    }
}

void uc1701_lcd_draw_string(uc1701_lcd_t *lcd, int16_t x, int16_t y,
                            const char *s, uint8_t color)
{
    /* Glyph is 5px wide; pitch 7 → 2px gap (helps mixed upper/lower). */
    const int16_t pitch = 7;
    int16_t cx = x;
    if ((lcd == 0) || (s == 0)) {
        return;
    }
    while (*s) {
        uc1701_lcd_draw_char(lcd, cx, y, *s++, color);
        cx = (int16_t)(cx + pitch);
    }
}

void uc1701_lcd_draw_char_2x(uc1701_lcd_t *lcd, int16_t x, int16_t y,
                             char c, uint8_t color)
{
    uint8_t idx;
    uint8_t col;
    uint8_t row;
    if ((c < 32) || (c > 126)) {
        c = '?';
    }
    idx = (uint8_t)(c - 32);
    for (col = 0U; col < 5U; col++) {
        uint8_t line = s_font5x7[idx][col];
        for (row = 0U; row < 7U; row++) {
            if (line & (1U << row)) {
                int16_t px = (int16_t)(x + (int16_t)(col * 2));
                int16_t py = (int16_t)(y + (int16_t)(row * 2));
                uc1701_lcd_fill_rect(lcd, px, py, 2, 2, color);
            }
        }
    }
}

void uc1701_lcd_draw_string_2x(uc1701_lcd_t *lcd, int16_t x, int16_t y,
                               const char *s, uint8_t color)
{
    int16_t cx = x;
    if ((lcd == 0) || (s == 0)) {
        return;
    }
    while (*s) {
        uc1701_lcd_draw_char_2x(lcd, cx, y, *s++, color);
        cx = (int16_t)(cx + 12);
    }
}

void uc1701_lcd_draw_hello_world(uc1701_lcd_t *lcd)
{
    static const char msg[] = "Hello World!";
    const int16_t pitch = 10;
    const int16_t nchars = 12;
    int16_t text_w;
    int16_t text_h = 14;
    int16_t x;
    int16_t y;
    int16_t cx;
    const char *p;

    if (lcd == 0) {
        return;
    }
    text_w = (int16_t)(nchars * pitch);
    uc1701_lcd_clear(lcd, 0U);
    x = (int16_t)(((int16_t)lcd->cfg.display.width - text_w) / 2);
    y = (int16_t)(((int16_t)lcd->cfg.display.height - text_h) / 2);
    cx = x;
    for (p = msg; *p != '\0'; p++) {
        uc1701_lcd_draw_char_2x(lcd, cx, y, *p, 1U);
        cx = (int16_t)(cx + pitch);
    }
}
