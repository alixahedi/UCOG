/**
 * @file    uc1701_lcd.c
 * @brief   UC1701 / ST7565-compatible display object (init, settings, flush).
 */
#include "uc1701_lcd.h"
#include "uc1701_bus.h"
#include <string.h>

static uint8_t bitrev8(uint8_t b)
{
    b = (uint8_t)((b >> 4) | (b << 4));
    b = (uint8_t)(((b & 0xCCU) >> 2) | ((b & 0x33U) << 2));
    b = (uint8_t)(((b & 0xAAU) >> 1) | ((b & 0x55U) << 1));
    return b;
}

static void set_page(uc1701_lcd_t *lcd, uint8_t page)
{
    uc1701_bus_cmd(lcd, (uint8_t)(0xB0U | (page & 0x0FU)));
}

static void set_column(uc1701_lcd_t *lcd, uint8_t col)
{
    uint8_t c = (uint8_t)(col + lcd->cfg.display.column_offset);
    uc1701_bus_cmd(lcd, (uint8_t)(0x10U | ((c >> 4) & 0x0FU)));
    uc1701_bus_cmd(lcd, (uint8_t)(0x00U | (c & 0x0FU)));
}

static void apply_orientation(uc1701_lcd_t *lcd)
{
    uc1701_bus_cmd(lcd, lcd->cfg.display.seg_reverse ? 0xA1U : 0xA0U);
    uc1701_bus_cmd(lcd, lcd->cfg.display.com_reverse ? 0xC8U : 0xC0U);
}

void uc1701_lcd_config_defaults(uc1701_lcd_config_t *cfg)
{
    if (cfg == 0) {
        return;
    }
    memset(cfg, 0, sizeof(*cfg));

    cfg->bus.cs_active_low = 1U;
    cfg->bus.rst_active_low = 1U;
    cfg->bus.a0_data_level = 1U;
    cfg->bus.cpol = 0U;
    cfg->bus.cpha = 0U;
    cfg->bus.spi_halfperiod_loops = 40U;

    cfg->display.width = 128U;
    cfg->display.height = 64U;
    cfg->display.column_offset = 4U;
    cfg->display.seg_reverse = 1U;
    cfg->display.com_reverse = 0U;
    cfg->display.mirror_x = 0U;
    cfg->display.mirror_y = 1U;
    cfg->display.contrast = 0x3FU;
    cfg->display.resistor_ratio = 0x27U;
    cfg->display.bias_1_7 = 1U;
}

static int port_ok(const uc1701_port_t *p)
{
    return (p != 0) && (p->pin_write != 0) && (p->pin_init_output != 0) &&
           (p->delay_ms != 0);
}

uc1701_status_t uc1701_lcd_init(uc1701_lcd_t *lcd, const uc1701_lcd_config_t *cfg)
{
    uc1701_display_config_t *d;

    if ((lcd == 0) || (cfg == 0) || !port_ok(&cfg->port)) {
        return UC1701_ERR_PARAM;
    }
    if ((cfg->display.width == 0U) || (cfg->display.height == 0U) ||
        (cfg->display.width > UC1701_LCD_MAX_WIDTH) ||
        (cfg->display.height > UC1701_LCD_MAX_HEIGHT)) {
        return UC1701_ERR_PARAM;
    }

    memset(lcd, 0, sizeof(*lcd));
    lcd->cfg = *cfg;
    d = &lcd->cfg.display;

    uc1701_bus_init(lcd);
    uc1701_bus_reset(lcd);
    lcd->cfg.port.delay_ms(100U);

    uc1701_bus_begin_burst(lcd);
    uc1701_bus_burst_cmd(lcd, 0xE2U); /* soft reset */
    uc1701_bus_end_burst(lcd);
    lcd->cfg.port.delay_ms(50U);

    uc1701_bus_begin_burst(lcd);
    uc1701_bus_burst_cmd(lcd, 0xAEU); /* display off */
    uc1701_bus_burst_cmd(lcd, 0x40U); /* start line 0 */
    uc1701_bus_burst_cmd(lcd, d->bias_1_7 ? 0xA2U : 0xA3U);
    uc1701_bus_burst_cmd(lcd, d->seg_reverse ? 0xA1U : 0xA0U);
    uc1701_bus_burst_cmd(lcd, d->com_reverse ? 0xC8U : 0xC0U);
    uc1701_bus_burst_cmd(lcd, 0x2CU); /* power control step */
    uc1701_bus_end_burst(lcd);
    lcd->cfg.port.delay_ms(5U);

    uc1701_bus_begin_burst(lcd);
    uc1701_bus_burst_cmd(lcd, 0x2EU);
    uc1701_bus_end_burst(lcd);
    lcd->cfg.port.delay_ms(5U);

    uc1701_bus_begin_burst(lcd);
    uc1701_bus_burst_cmd(lcd, 0x2FU); /* power all on */
    uc1701_bus_end_burst(lcd);
    lcd->cfg.port.delay_ms(50U);

    uc1701_bus_begin_burst(lcd);
    uc1701_bus_burst_cmd(lcd, 0xF8U);
    uc1701_bus_burst_cmd(lcd, 0x00U);
    uc1701_bus_burst_cmd(lcd, d->resistor_ratio);
    uc1701_bus_burst_cmd(lcd, 0x81U);
    uc1701_bus_burst_cmd(lcd, (uint8_t)(d->contrast & 0x3FU));
    uc1701_bus_burst_cmd(lcd, 0xACU);
    uc1701_bus_burst_cmd(lcd, 0x00U);
    uc1701_bus_burst_cmd(lcd, 0xA6U); /* normal (not inverse) */
    uc1701_bus_burst_cmd(lcd, 0xA4U); /* show SRAM */
    uc1701_bus_burst_cmd(lcd, 0xAFU); /* display on */
    uc1701_bus_end_burst(lcd);
    lcd->cfg.port.delay_ms(20U);

    apply_orientation(lcd);
    memset(lcd->fb, 0, sizeof(lcd->fb));
    lcd->ready = 1U;
    return UC1701_OK;
}

uc1701_status_t uc1701_lcd_hw_reset(uc1701_lcd_t *lcd)
{
    if (lcd == 0) {
        return UC1701_ERR_PARAM;
    }
    uc1701_bus_reset(lcd);
    return UC1701_OK;
}

uc1701_status_t uc1701_lcd_display_on(uc1701_lcd_t *lcd)
{
    if ((lcd == 0) || !lcd->ready) {
        return UC1701_ERR_NOT_READY;
    }
    uc1701_bus_cmd(lcd, 0xAFU);
    return UC1701_OK;
}

uc1701_status_t uc1701_lcd_display_off(uc1701_lcd_t *lcd)
{
    if ((lcd == 0) || !lcd->ready) {
        return UC1701_ERR_NOT_READY;
    }
    uc1701_bus_cmd(lcd, 0xAEU);
    return UC1701_OK;
}

uc1701_status_t uc1701_lcd_set_contrast(uc1701_lcd_t *lcd, uint8_t contrast)
{
    if ((lcd == 0) || !lcd->ready) {
        return UC1701_ERR_NOT_READY;
    }
    lcd->cfg.display.contrast = (uint8_t)(contrast & 0x3FU);
    uc1701_bus_begin_burst(lcd);
    uc1701_bus_burst_cmd(lcd, 0x81U);
    uc1701_bus_burst_cmd(lcd, lcd->cfg.display.contrast);
    uc1701_bus_end_burst(lcd);
    return UC1701_OK;
}

uc1701_status_t uc1701_lcd_set_inverse(uc1701_lcd_t *lcd, uint8_t on)
{
    if ((lcd == 0) || !lcd->ready) {
        return UC1701_ERR_NOT_READY;
    }
    uc1701_bus_cmd(lcd, on ? 0xA7U : 0xA6U);
    return UC1701_OK;
}

uc1701_status_t uc1701_lcd_set_orientation(uc1701_lcd_t *lcd,
                                           uint8_t seg_reverse,
                                           uint8_t com_reverse)
{
    if ((lcd == 0) || !lcd->ready) {
        return UC1701_ERR_NOT_READY;
    }
    lcd->cfg.display.seg_reverse = seg_reverse ? 1U : 0U;
    lcd->cfg.display.com_reverse = com_reverse ? 1U : 0U;
    apply_orientation(lcd);
    return UC1701_OK;
}

uc1701_status_t uc1701_lcd_set_mirrors(uc1701_lcd_t *lcd,
                                       uint8_t mirror_x,
                                       uint8_t mirror_y)
{
    if (lcd == 0) {
        return UC1701_ERR_PARAM;
    }
    lcd->cfg.display.mirror_x = mirror_x ? 1U : 0U;
    lcd->cfg.display.mirror_y = mirror_y ? 1U : 0U;
    return UC1701_OK;
}

uc1701_status_t uc1701_lcd_set_column_offset(uc1701_lcd_t *lcd, uint8_t offset)
{
    if (lcd == 0) {
        return UC1701_ERR_PARAM;
    }
    lcd->cfg.display.column_offset = offset;
    return UC1701_OK;
}

uc1701_status_t uc1701_lcd_update(uc1701_lcd_t *lcd)
{
    uint8_t page;
    uint16_t pages;
    uint16_t col;
    uint16_t width;
    uint16_t fb_stride;

    if ((lcd == 0) || !lcd->ready) {
        return UC1701_ERR_NOT_READY;
    }

    width = lcd->cfg.display.width;
    fb_stride = width;
    pages = (uint16_t)((lcd->cfg.display.height + 7U) / 8U);

    for (page = 0U; page < (uint8_t)pages; page++) {
        uint8_t src_page = lcd->cfg.display.mirror_y
                               ? (uint8_t)((pages - 1U) - page)
                               : page;
        for (col = 0U; col < width; col++) {
            uint16_t src_col = lcd->cfg.display.mirror_x
                                   ? (uint16_t)((width - 1U) - col)
                                   : col;
            uint8_t v = lcd->fb[(uint16_t)src_page * fb_stride + src_col];
            if (lcd->cfg.display.mirror_y) {
                v = bitrev8(v);
            }
            lcd->line[col] = v;
        }
        set_page(lcd, page);
        set_column(lcd, 0U);
        uc1701_bus_write_buffer(lcd, lcd->line, width);
    }
    return UC1701_OK;
}

uint16_t uc1701_lcd_width(const uc1701_lcd_t *lcd)
{
    return (lcd != 0) ? lcd->cfg.display.width : 0U;
}

uint16_t uc1701_lcd_height(const uc1701_lcd_t *lcd)
{
    return (lcd != 0) ? lcd->cfg.display.height : 0U;
}

uint8_t *uc1701_lcd_framebuffer(uc1701_lcd_t *lcd)
{
    return (lcd != 0) ? lcd->fb : 0;
}

const uc1701_lcd_config_t *uc1701_lcd_get_config(const uc1701_lcd_t *lcd)
{
    return (lcd != 0) ? &lcd->cfg : 0;
}
