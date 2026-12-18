/**
 * @file    uc1701_bus.c
 * @brief   Instance-based bit-bang serial (UC1701 S8 / ST7565).
 */
#include "uc1701_bus.h"

static void delay_loops(const uc1701_lcd_t *lcd)
{
    volatile uint32_t i;
    uint32_t n = lcd->cfg.bus.spi_halfperiod_loops;
    for (i = 0U; i < n; i++) {
        /* busy-wait half-period */
    }
}

static void pin_set(uc1701_lcd_t *lcd, const uc1701_gpio_t *g, int level)
{
    lcd->cfg.port.pin_write(g->port, g->pin, level);
}

static void select(uc1701_lcd_t *lcd)
{
    pin_set(lcd, &lcd->cfg.bus.cs,
            lcd->cfg.bus.cs_active_low ? 0 : 1);
    delay_loops(lcd);
    delay_loops(lcd);
}

static void deselect(uc1701_lcd_t *lcd)
{
    delay_loops(lcd);
    pin_set(lcd, &lcd->cfg.bus.cs,
            lcd->cfg.bus.cs_active_low ? 1 : 0);
    delay_loops(lcd);
}

static void write_byte(uc1701_lcd_t *lcd, uint8_t value)
{
    uint8_t bit;
    uint8_t mask = 0x80U;
    const uc1701_bus_config_t *b = &lcd->cfg.bus;

    for (bit = 0U; bit < 8U; bit++) {
        pin_set(lcd, &b->sdi, (value & mask) ? 1 : 0);

        if (b->cpha == 0U) {
            delay_loops(lcd);
            pin_set(lcd, &b->sck, b->cpol ? 0 : 1);
            delay_loops(lcd);
            pin_set(lcd, &b->sck, b->cpol ? 1 : 0);
        } else {
            pin_set(lcd, &b->sck, b->cpol ? 0 : 1);
            delay_loops(lcd);
            pin_set(lcd, &b->sck, b->cpol ? 1 : 0);
            delay_loops(lcd);
        }
        mask >>= 1;
    }
}

void uc1701_bus_idle(uc1701_lcd_t *lcd)
{
    const uc1701_bus_config_t *b = &lcd->cfg.bus;
    lcd->burst = 0U;
    pin_set(lcd, &b->cs, b->cs_active_low ? 1 : 0);
    pin_set(lcd, &b->sck, b->cpol ? 1 : 0);
    pin_set(lcd, &b->sdi, 0);
    pin_set(lcd, &b->a0, 0);
    pin_set(lcd, &b->rst, b->rst_active_low ? 1 : 0);
}

void uc1701_bus_init(uc1701_lcd_t *lcd)
{
    const uc1701_bus_config_t *b = &lcd->cfg.bus;
    lcd->cfg.port.pin_init_output(b->sck.port, b->sck.pin);
    lcd->cfg.port.pin_init_output(b->sdi.port, b->sdi.pin);
    lcd->cfg.port.pin_init_output(b->cs.port, b->cs.pin);
    lcd->cfg.port.pin_init_output(b->a0.port, b->a0.pin);
    lcd->cfg.port.pin_init_output(b->rst.port, b->rst.pin);
    uc1701_bus_idle(lcd);
}

void uc1701_bus_reset(uc1701_lcd_t *lcd)
{
    const uc1701_bus_config_t *b = &lcd->cfg.bus;
    lcd->burst = 0U;
    if (b->rst_active_low) {
        pin_set(lcd, &b->rst, 0);
        lcd->cfg.port.delay_ms(20U);
        pin_set(lcd, &b->rst, 1);
    } else {
        pin_set(lcd, &b->rst, 1);
        lcd->cfg.port.delay_ms(20U);
        pin_set(lcd, &b->rst, 0);
    }
    lcd->cfg.port.delay_ms(50U);
}

void uc1701_bus_begin_burst(uc1701_lcd_t *lcd)
{
    lcd->burst = 1U;
    select(lcd);
}

void uc1701_bus_end_burst(uc1701_lcd_t *lcd)
{
    deselect(lcd);
    lcd->burst = 0U;
}

void uc1701_bus_burst_cmd(uc1701_lcd_t *lcd, uint8_t cmd)
{
    pin_set(lcd, &lcd->cfg.bus.a0,
            lcd->cfg.bus.a0_data_level ? 0 : 1);
    delay_loops(lcd);
    write_byte(lcd, cmd);
}

void uc1701_bus_cmd(uc1701_lcd_t *lcd, uint8_t cmd)
{
    pin_set(lcd, &lcd->cfg.bus.a0,
            lcd->cfg.bus.a0_data_level ? 0 : 1);
    if (!lcd->burst) {
        select(lcd);
    }
    write_byte(lcd, cmd);
    if (!lcd->burst) {
        deselect(lcd);
    }
}

void uc1701_bus_write_buffer(uc1701_lcd_t *lcd, const uint8_t *buf, uint16_t len)
{
    uint16_t i;
    if (buf == 0) {
        return;
    }
    pin_set(lcd, &lcd->cfg.bus.a0,
            lcd->cfg.bus.a0_data_level ? 1 : 0);
    if (!lcd->burst) {
        select(lcd);
    }
    for (i = 0U; i < len; i++) {
        write_byte(lcd, buf[i]);
    }
    if (!lcd->burst) {
        deselect(lcd);
    }
}
