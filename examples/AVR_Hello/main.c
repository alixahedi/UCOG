/**
 * UCOG — bare-metal AVR example (ATmega328P @ 16 MHz)
 *
 * Build (avr-gcc sketch):
 *   -DF_CPU=16000000UL -mmcu=atmega328p
 *   add -I../../src
 *
 * Example wiring on PORTB:
 *   PB5=SCK  PB3=SDI  PB1=A0  PB2=CS  PB0=RST
 */
#include "ucog.h"
#include "port/avr/uc1701_port_avr.h"

int main(void)
{
    static uc1701_lcd_t lcd;
    uc1701_lcd_config_t cfg;

    uc1701_lcd_config_defaults(&cfg);
    uc1701_port_avr(&cfg.port);

    cfg.bus.sck.port = (void *)&PORTB; cfg.bus.sck.pin = 5;
    cfg.bus.sdi.port = (void *)&PORTB; cfg.bus.sdi.pin = 3;
    cfg.bus.a0.port  = (void *)&PORTB; cfg.bus.a0.pin  = 1;
    cfg.bus.cs.port  = (void *)&PORTB; cfg.bus.cs.pin  = 2;
    cfg.bus.rst.port = (void *)&PORTB; cfg.bus.rst.pin = 0;

    cfg.display.column_offset = 4;
    cfg.display.seg_reverse   = 1;
    cfg.display.mirror_y      = 1;
    cfg.display.contrast      = 0x3F;

    if (uc1701_lcd_init(&lcd, &cfg) != UC1701_OK) {
        for (;;) { }
    }

    uc1701_lcd_clear(&lcd, 0);
    uc1701_lcd_draw_string_2x(&lcd, 4, 20, "UCOG AVR", 1);
    uc1701_lcd_update(&lcd);

    for (;;) { }
    return 0;
}
