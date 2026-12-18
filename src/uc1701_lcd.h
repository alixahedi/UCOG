/**
 * @file    uc1701_lcd.h
 * @brief   UCOG core — UC1701 / ST7565-compatible monochrome COG LCD driver.
 *
 * Part of **UCOG** (Universal COG LCD): Arduino · AVR · STM32 · custom ports.
 * Prefer `#include <ucog.h>` in applications.
 *
 * One `uc1701_lcd_t` instance = one display. Pins, geometry, contrast,
 * orientation and soft-mirrors live in the config struct.
 *
 * Typical use:
 *   uc1701_lcd_t lcd;
 *   uc1701_lcd_config_t cfg;
 *   uc1701_lcd_config_defaults(&cfg);
 *   // fill cfg.bus pins + cfg.port hooks
 *   uc1701_lcd_init(&lcd, &cfg);
 *   uc1701_lcd_clear(&lcd, 0);
 *   uc1701_lcd_draw_string_2x(&lcd, 4, 25, "Hello World!", 1);
 *   uc1701_lcd_update(&lcd);
 */
#ifndef UC1701_LCD_H
#define UC1701_LCD_H

#include <stdint.h>
#include "uc1701_font.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef UC1701_LCD_MAX_WIDTH
#define UC1701_LCD_MAX_WIDTH   128U
#endif
#ifndef UC1701_LCD_MAX_HEIGHT
#define UC1701_LCD_MAX_HEIGHT  64U
#endif

#define UC1701_LCD_FB_SIZE \
    ((UC1701_LCD_MAX_WIDTH * UC1701_LCD_MAX_HEIGHT) / 8U)

typedef enum {
    UC1701_OK = 0,
    UC1701_ERR_PARAM,
    UC1701_ERR_NOT_READY,
    UC1701_ERR_PORT
} uc1701_status_t;

typedef struct {
    void    *port;
    uint16_t pin;
} uc1701_gpio_t;

/** Bit-bang serial bus (SCK, SDI, CS, A0/CD, RST). */
typedef struct {
    uc1701_gpio_t sck;
    uc1701_gpio_t sdi;
    uc1701_gpio_t cs;
    uc1701_gpio_t a0;
    uc1701_gpio_t rst;
    uint8_t cs_active_low;     /* 1 = CS low selects */
    uint8_t rst_active_low;    /* 1 = RST pulse low */
    uint8_t a0_data_level;     /* 1 = A0 high means data */
    uint8_t cpol;              /* SPI clock polarity */
    uint8_t cpha;              /* SPI clock phase */
    uint16_t spi_halfperiod_loops; /* bit-bang delay */
} uc1701_bus_config_t;

/** Visible geometry + controller image settings. */
typedef struct {
    uint16_t width;            /* usually 128 */
    uint16_t height;           /* usually 64 */
    uint8_t  column_offset;    /* UC1701 DDRAM 132-wide: often 0 or 4 */
    uint8_t  seg_reverse;      /* 0=A0, 1=A1 */
    uint8_t  com_reverse;      /* 0=C0, 1=C8 */
    uint8_t  mirror_x;         /* software mirror on flush */
    uint8_t  mirror_y;         /* software mirror on flush */
    uint8_t  contrast;         /* electronic volume 0..63 */
    uint8_t  resistor_ratio;   /* e.g. 0x20..0x27 */
    uint8_t  bias_1_7;         /* 1 → 1/7 bias (0xA2), 0 → 1/9 (0xA3) */
} uc1701_display_config_t;

/**
 * Platform hooks — keep the core free of STM32 HAL types.
 * Provide these once per MCU family (see port/stm32_hal).
 */
typedef struct {
    void (*pin_write)(void *port, uint16_t pin, int level);
    void (*pin_init_output)(void *port, uint16_t pin);
    void (*delay_ms)(uint32_t ms);
} uc1701_port_t;

typedef struct {
    uc1701_bus_config_t     bus;
    uc1701_display_config_t display;
    uc1701_port_t           port;
} uc1701_lcd_config_t;

/** Display object (framebuffer included). */
typedef struct {
    uc1701_lcd_config_t cfg;
    uint8_t fb[UC1701_LCD_FB_SIZE];
    uint8_t line[UC1701_LCD_MAX_WIDTH];
    uint8_t ready;
    uint8_t burst;
} uc1701_lcd_t;

/* ---- lifecycle / settings ------------------------------------------------ */

void            uc1701_lcd_config_defaults(uc1701_lcd_config_t *cfg);
uc1701_status_t uc1701_lcd_init(uc1701_lcd_t *lcd, const uc1701_lcd_config_t *cfg);
uc1701_status_t uc1701_lcd_hw_reset(uc1701_lcd_t *lcd);
uc1701_status_t uc1701_lcd_display_on(uc1701_lcd_t *lcd);
uc1701_status_t uc1701_lcd_display_off(uc1701_lcd_t *lcd);
uc1701_status_t uc1701_lcd_set_contrast(uc1701_lcd_t *lcd, uint8_t contrast);
uc1701_status_t uc1701_lcd_set_inverse(uc1701_lcd_t *lcd, uint8_t on);
uc1701_status_t uc1701_lcd_set_orientation(uc1701_lcd_t *lcd,
                                           uint8_t seg_reverse,
                                           uint8_t com_reverse);
uc1701_status_t uc1701_lcd_set_mirrors(uc1701_lcd_t *lcd,
                                       uint8_t mirror_x,
                                       uint8_t mirror_y);
uc1701_status_t uc1701_lcd_set_column_offset(uc1701_lcd_t *lcd, uint8_t offset);
uc1701_status_t uc1701_lcd_update(uc1701_lcd_t *lcd);

uint16_t        uc1701_lcd_width(const uc1701_lcd_t *lcd);
uint16_t        uc1701_lcd_height(const uc1701_lcd_t *lcd);
uint8_t        *uc1701_lcd_framebuffer(uc1701_lcd_t *lcd);
const uc1701_lcd_config_t *uc1701_lcd_get_config(const uc1701_lcd_t *lcd);

/* ---- graphics (draw into framebuffer, then call update) ------------------ */

void uc1701_lcd_clear(uc1701_lcd_t *lcd, uint8_t color);
void uc1701_lcd_set_pixel(uc1701_lcd_t *lcd, int16_t x, int16_t y, uint8_t color);
uint8_t uc1701_lcd_get_pixel(const uc1701_lcd_t *lcd, int16_t x, int16_t y);
void uc1701_lcd_draw_line(uc1701_lcd_t *lcd, int16_t x0, int16_t y0,
                          int16_t x1, int16_t y1, uint8_t color);
void uc1701_lcd_draw_rect(uc1701_lcd_t *lcd, int16_t x, int16_t y,
                          int16_t w, int16_t h, uint8_t color);
void uc1701_lcd_fill_rect(uc1701_lcd_t *lcd, int16_t x, int16_t y,
                          int16_t w, int16_t h, uint8_t color);
void uc1701_lcd_draw_circle(uc1701_lcd_t *lcd, int16_t x0, int16_t y0,
                            int16_t r, uint8_t color);
void uc1701_lcd_fill_circle(uc1701_lcd_t *lcd, int16_t x0, int16_t y0,
                            int16_t r, uint8_t color);
void uc1701_lcd_draw_char(uc1701_lcd_t *lcd, int16_t x, int16_t y,
                          char c, uint8_t color);
void uc1701_lcd_draw_string(uc1701_lcd_t *lcd, int16_t x, int16_t y,
                            const char *s, uint8_t color);
void uc1701_lcd_draw_char_2x(uc1701_lcd_t *lcd, int16_t x, int16_t y,
                             char c, uint8_t color);
void uc1701_lcd_draw_string_2x(uc1701_lcd_t *lcd, int16_t x, int16_t y,
                               const char *s, uint8_t color);
/** Draw with an explicit font (5x7 / 8x8 / 8x16 / 16x16). */
void uc1701_lcd_draw_text(uc1701_lcd_t *lcd, const uc1701_font_t *font,
                          int16_t x, int16_t y, const char *s, uint8_t color);
/** Centered 2x "Hello World!" demo helper. */
void uc1701_lcd_draw_hello_world(uc1701_lcd_t *lcd);

/* Persian UTF-8: #include "uc1701_persian.h" */
/* Bitmaps:     #include "uc1701_bitmap.h"  → uc1701_lcd_draw_bitmap() */

#ifdef __cplusplus
}
#endif

#endif /* UC1701_LCD_H */
