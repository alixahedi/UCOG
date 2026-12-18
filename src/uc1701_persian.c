/**
 * @file    uc1701_persian.c
 * @brief   UTF-8 Persian reshape + RTL draw (multi-size) for uc1701_lcd.
 *
 * Joining rules follow PersianFontDotMatris (MIT).
 * Glyph bitmaps: ali77gh/PersianFontDotMatris (MIT).
 */
#include "uc1701_persian.h"
#include "font_persian_8x8.h"
#include "uc1701_font.h"
#include <stddef.h>

#ifndef UC1701_FA_MAX_CP
#define UC1701_FA_MAX_CP  64U
#endif

const uc1701_fa_font_t uc1701_fa_font_8x8 = { "FA 8x8", 1U, 1U };
const uc1701_fa_font_t uc1701_fa_font_8x16 = { "FA 8x16", 1U, 2U };
const uc1701_fa_font_t uc1701_fa_font_16x8 = { "FA 16x8", 2U, 1U };
const uc1701_fa_font_t uc1701_fa_font_16x16 = { "FA 16x16", 2U, 2U };

static const uc1701_fa_font_t * const s_fa_fonts[UC1701_FA_FONT_COUNT] = {
    &uc1701_fa_font_8x8,
    &uc1701_fa_font_8x16,
    &uc1701_fa_font_16x8,
    &uc1701_fa_font_16x16
};

typedef enum {
    FA_KIND_LETTER = 1,
    FA_KIND_SPACE,
    FA_KIND_ASCII
} fa_kind_t;

typedef struct {
    uint16_t cp;
    uint8_t  kind;
    uint8_t  idx;
    uint8_t  form;
    uint8_t  ascii;
} fa_token_t;

typedef struct {
    const uint8_t *cols;
    uint8_t base_w;     /* unscaled column count */
    uint8_t ascii;
    uint8_t is_ascii;
} fa_glyph_t;

const uc1701_fa_font_t *uc1701_fa_font_by_index(uint8_t index)
{
    if (index >= UC1701_FA_FONT_COUNT) {
        return 0;
    }
    return s_fa_fonts[index];
}

int16_t uc1701_fa_font_height(const uc1701_fa_font_t *font)
{
    uint8_t sy;
    if (font == 0) {
        return (int16_t)UC1701_FA_GLYPH_BASE_H;
    }
    sy = (font->scale_y == 0U) ? 1U : font->scale_y;
    return (int16_t)(UC1701_FA_GLYPH_BASE_H * sy);
}

static uint8_t fa_sx(const uc1701_fa_font_t *font)
{
    if ((font == 0) || (font->scale_x == 0U)) {
        return 1U;
    }
    return font->scale_x;
}

static uint8_t fa_sy(const uc1701_fa_font_t *font)
{
    if ((font == 0) || (font->scale_y == 0U)) {
        return 1U;
    }
    return font->scale_y;
}

static const uc1701_font_t *ascii_font_for(const uc1701_fa_font_t *font)
{
    uint8_t sx = fa_sx(font);
    uint8_t sy = fa_sy(font);
    if ((sx >= 2U) && (sy >= 2U)) {
        return &uc1701_font_16x16;
    }
    if (sy >= 2U) {
        return &uc1701_font_8x16;
    }
    if (sx >= 2U) {
        return &uc1701_font_8x8; /* closest; width scaled via advance*sx below */
    }
    return &uc1701_font_5x7;
}

static size_t utf8_next(const char *s, uint32_t *out_cp)
{
    const uint8_t *p = (const uint8_t *)s;
    uint8_t b0;

    if ((s == 0) || (*s == '\0')) {
        *out_cp = 0U;
        return 0U;
    }
    b0 = p[0];
    if (b0 < 0x80U) {
        *out_cp = b0;
        return 1U;
    }
    if (((b0 & 0xE0U) == 0xC0U) && (p[1] != 0U)) {
        *out_cp = ((uint32_t)(b0 & 0x1FU) << 6) | (uint32_t)(p[1] & 0x3FU);
        return 2U;
    }
    if (((b0 & 0xF0U) == 0xE0U) && (p[1] != 0U) && (p[2] != 0U)) {
        *out_cp = ((uint32_t)(b0 & 0x0FU) << 12) |
                  ((uint32_t)(p[1] & 0x3FU) << 6) |
                  (uint32_t)(p[2] & 0x3FU);
        return 3U;
    }
    if (((b0 & 0xF8U) == 0xF0U) && (p[1] != 0U) && (p[2] != 0U) && (p[3] != 0U)) {
        *out_cp = ((uint32_t)(b0 & 0x07U) << 18) |
                  ((uint32_t)(p[1] & 0x3FU) << 12) |
                  ((uint32_t)(p[2] & 0x3FU) << 6) |
                  (uint32_t)(p[3] & 0x3FU);
        return 4U;
    }
    *out_cp = (uint32_t)'?';
    return 1U;
}

static uint8_t fa_letter_index(uint32_t cp)
{
    if ((cp == 0x0622U) || (cp == 0x0623U) || (cp == 0x0625U) || (cp == 0x0671U)) {
        cp = 0x0627U;
    }
    if (cp == 0x0643U) {
        cp = 0x06A9U;
    }
    if ((cp == 0x064AU) || (cp == 0x0649U)) {
        cp = 0x06CCU;
    }
    if (cp == 0x0629U) {
        cp = 0x0647U;
    }

    switch (cp) {
    case 0x0627U: return 1U;
    case 0x0628U: return 2U;
    case 0x067EU: return 3U;
    case 0x062AU: return 4U;
    case 0x062BU: return 5U;
    case 0x062CU: return 6U;
    case 0x0686U: return 7U;
    case 0x062DU: return 8U;
    case 0x062EU: return 9U;
    case 0x062FU: return 10U;
    case 0x0630U: return 11U;
    case 0x0631U: return 12U;
    case 0x0632U: return 13U;
    case 0x0698U: return 14U;
    case 0x0633U: return 15U;
    case 0x0634U: return 16U;
    case 0x0635U: return 17U;
    case 0x0636U: return 18U;
    case 0x0637U: return 19U;
    case 0x0638U: return 20U;
    case 0x0639U: return 21U;
    case 0x063AU: return 22U;
    case 0x0641U: return 23U;
    case 0x0642U: return 24U;
    case 0x06A9U: return 25U;
    case 0x06AFU: return 26U;
    case 0x0644U: return 27U;
    case 0x0645U: return 28U;
    case 0x0646U: return 29U;
    case 0x0648U: return 30U;
    case 0x0647U: return 31U;
    case 0x06CCU: return 32U;
    default:      return 0xFFU;
    }
}

static int joins_forward(uint8_t idx)
{
    switch (idx) {
    case 0U:
    case 1U:
    case 10U:
    case 11U:
    case 12U:
    case 13U:
    case 14U:
    case 30U:
        return 0;
    default:
        return 1;
    }
}

static int joins_backward(uint8_t idx)
{
    return (idx != 0U) ? 1 : 0;
}

static const uint8_t *glyph_row(uint8_t idx, uint8_t form)
{
    switch (form) {
    case 1U: return uc1701_fa_initial[idx];
    case 2U: return uc1701_fa_final[idx];
    case 3U: return uc1701_fa_medial[idx];
    default: return uc1701_fa_isolated[idx];
    }
}

static uint8_t shape_form(int bind_prev, int bind_next)
{
    if (!bind_prev && !bind_next) {
        return 0U;
    }
    if (!bind_prev && bind_next) {
        return 1U;
    }
    if (bind_prev && !bind_next) {
        return 2U;
    }
    return 3U;
}

static unsigned decode_tokens(const char *utf8, fa_token_t *tok, unsigned max_n)
{
    unsigned n = 0U;
    const char *p = utf8;
    unsigned i;

    if ((utf8 == 0) || (tok == 0) || (max_n == 0U)) {
        return 0U;
    }

    while ((*p != '\0') && (n < max_n)) {
        uint32_t cp = 0U;
        size_t step = utf8_next(p, &cp);
        uint8_t idx;
        fa_token_t *t = &tok[n];

        if (step == 0U) {
            break;
        }
        p += step;

        t->cp = (uint16_t)cp;
        t->idx = 0U;
        t->form = 0U;
        t->ascii = 0U;

        if (cp == 0x200CU) {
            t->kind = (uint8_t)FA_KIND_SPACE;
            t->idx = 0U;
            n++;
            continue;
        }
        if (cp == (uint32_t)' ') {
            t->kind = (uint8_t)FA_KIND_SPACE;
            t->idx = 0U;
            n++;
            continue;
        }

        idx = fa_letter_index(cp);
        if (idx != 0xFFU) {
            t->kind = (uint8_t)FA_KIND_LETTER;
            t->idx = idx;
            n++;
            continue;
        }

        if ((cp >= 0x20U) && (cp <= 0x7EU)) {
            t->kind = (uint8_t)FA_KIND_ASCII;
            t->ascii = (uint8_t)cp;
            n++;
            continue;
        }
    }

    for (i = 0U; i < n; i++) {
        int bind_prev = 0;
        int bind_next = 0;
        if (tok[i].kind != (uint8_t)FA_KIND_LETTER) {
            continue;
        }
        if (i > 0U) {
            if (tok[i - 1U].kind == (uint8_t)FA_KIND_LETTER) {
                bind_prev = joins_forward(tok[i - 1U].idx);
            }
        }
        if ((i + 1U) < n) {
            if (tok[i + 1U].kind == (uint8_t)FA_KIND_LETTER) {
                bind_next = joins_backward(tok[i + 1U].idx);
            }
        }
        tok[i].form = shape_form(bind_prev, bind_next);
    }
    return n;
}

static unsigned build_glyphs(const fa_token_t *tok, unsigned n,
                             fa_glyph_t *out, unsigned max_out)
{
    unsigned i;
    unsigned g = 0U;

    for (i = 0U; (i < n) && (g < max_out); i++) {
        if (tok[i].kind == (uint8_t)FA_KIND_LETTER) {
            const uint8_t *row = glyph_row(tok[i].idx, tok[i].form);
            out[g].cols = &row[1];
            out[g].base_w = row[0];
            out[g].is_ascii = 0U;
            out[g].ascii = 0U;
            g++;
        } else if (tok[i].kind == (uint8_t)FA_KIND_SPACE) {
            if (tok[i].cp == 0x200CU) {
                continue;
            }
            out[g].cols = &uc1701_fa_isolated[0][1];
            out[g].base_w = uc1701_fa_isolated[0][0];
            out[g].is_ascii = 0U;
            out[g].ascii = 0U;
            g++;
        } else if (tok[i].kind == (uint8_t)FA_KIND_ASCII) {
            out[g].cols = 0;
            out[g].base_w = 0U; /* filled later with font advance */
            out[g].is_ascii = 1U;
            out[g].ascii = tok[i].ascii;
            g++;
        }
    }
    return g;
}

static uint8_t glyph_pixel_w(const fa_glyph_t *g, const uc1701_fa_font_t *font)
{
    uint8_t sx = fa_sx(font);
    if (g->is_ascii != 0U) {
        const uc1701_font_t *af = ascii_font_for(font);
        return (uint8_t)uc1701_font_step_x(af);
    }
    return (uint8_t)(g->base_w * sx);
}

static void draw_fa_columns(uc1701_lcd_t *lcd, int16_t x, int16_t y,
                            const uint8_t *cols, uint8_t base_w,
                            const uc1701_fa_font_t *font, uint8_t color)
{
    uint8_t sx = fa_sx(font);
    uint8_t sy = fa_sy(font);
    uint8_t col;
    uint8_t row;

    for (col = 0U; col < base_w; col++) {
        uint8_t bits = cols[col];
        for (row = 0U; row < UC1701_FA_GLYPH_H; row++) {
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
}

static int16_t measure_glyphs(const fa_glyph_t *g, unsigned n,
                              const uc1701_fa_font_t *font)
{
    int16_t w = 0;
    unsigned i;
    for (i = 0U; i < n; i++) {
        w = (int16_t)(w + (int16_t)glyph_pixel_w(&g[i], font));
    }
    return w;
}

static unsigned shape_glyphs(const char *utf8, fa_glyph_t *glyphs)
{
    fa_token_t tok[UC1701_FA_MAX_CP];
    unsigned tn = decode_tokens(utf8, tok, UC1701_FA_MAX_CP);
    return build_glyphs(tok, tn, glyphs, UC1701_FA_MAX_CP);
}

static void draw_glyphs_rtl(uc1701_lcd_t *lcd, int16_t x, int16_t y,
                            const fa_glyph_t *g, unsigned n,
                            const uc1701_fa_font_t *font, uint8_t color)
{
    int16_t cx = (int16_t)(x + measure_glyphs(g, n, font));
    unsigned i = 0U;
    const uc1701_font_t *af = ascii_font_for(font);

    while (i < n) {
        if (g[i].is_ascii != 0U) {
            unsigned j = i;
            int16_t run_w = 0;
            int16_t run_x;
            while ((j < n) && (g[j].is_ascii != 0U)) {
                run_w = (int16_t)(run_w + (int16_t)glyph_pixel_w(&g[j], font));
                j++;
            }
            cx = (int16_t)(cx - run_w);
            run_x = cx;
            while (i < j) {
                char ch[2];
                ch[0] = (char)g[i].ascii;
                ch[1] = '\0';
                uc1701_lcd_draw_text(lcd, af, run_x, y, ch, color);
                run_x = (int16_t)(run_x + (int16_t)glyph_pixel_w(&g[i], font));
                i++;
            }
        } else {
            uint8_t pw = glyph_pixel_w(&g[i], font);
            cx = (int16_t)(cx - (int16_t)pw);
            if (g[i].cols != 0) {
                draw_fa_columns(lcd, cx, y, g[i].cols, g[i].base_w, font, color);
            }
            i++;
        }
    }
}

int16_t uc1701_lcd_measure_string_fa_ex(const uc1701_fa_font_t *font,
                                        const char *utf8)
{
    fa_glyph_t glyphs[UC1701_FA_MAX_CP];
    unsigned n;
    if (utf8 == 0) {
        return 0;
    }
    if (font == 0) {
        font = &uc1701_fa_font_8x8;
    }
    n = shape_glyphs(utf8, glyphs);
    return measure_glyphs(glyphs, n, font);
}

int16_t uc1701_lcd_draw_string_fa_ex(uc1701_lcd_t *lcd,
                                     const uc1701_fa_font_t *font,
                                     int16_t x, int16_t y,
                                     const char *utf8, uint8_t color)
{
    fa_glyph_t glyphs[UC1701_FA_MAX_CP];
    unsigned n;
    int16_t total;

    if ((lcd == 0) || (utf8 == 0)) {
        return 0;
    }
    if (font == 0) {
        font = &uc1701_fa_font_8x8;
    }
    n = shape_glyphs(utf8, glyphs);
    total = measure_glyphs(glyphs, n, font);
    draw_glyphs_rtl(lcd, x, y, glyphs, n, font, color);
    return total;
}

int16_t uc1701_lcd_measure_string_fa(const char *utf8)
{
    return uc1701_lcd_measure_string_fa_ex(&uc1701_fa_font_8x8, utf8);
}

int16_t uc1701_lcd_draw_string_fa(uc1701_lcd_t *lcd, int16_t x, int16_t y,
                                  const char *utf8, uint8_t color)
{
    return uc1701_lcd_draw_string_fa_ex(lcd, &uc1701_fa_font_8x8, x, y, utf8, color);
}
