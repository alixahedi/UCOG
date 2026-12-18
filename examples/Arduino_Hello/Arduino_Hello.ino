/**
 * UCOG — Arduino Hello World
 * UC1701 / ST7565 128x64 COG LCD over bit-bang SPI
 *
 * Wiring (change pins to match your board):
 *   SCK -> D13   SDI -> D11   A0 -> D9   CS -> D10   RST -> D8
 *
 * https://github.com/alixahedi/ucog
 */
#include <ucog.h>

static uc1701_lcd_t lcd;

void setup()
{
  uc1701_lcd_config_t cfg;

  uc1701_lcd_config_defaults(&cfg);
  uc1701_port_arduino(&cfg.port);

  /* Arduino pin numbers — port pointer unused */
  cfg.bus.sck.port = 0;  cfg.bus.sck.pin = 13;
  cfg.bus.sdi.port = 0;  cfg.bus.sdi.pin = 11;
  cfg.bus.a0.port  = 0;  cfg.bus.a0.pin  = 9;
  cfg.bus.cs.port  = 0;  cfg.bus.cs.pin  = 10;
  cfg.bus.rst.port = 0;  cfg.bus.rst.pin = 8;

  /* Tune for your glass (values for Varitronix COG-VLF1412-13 / UC1701) */
  cfg.display.column_offset = 4;
  cfg.display.seg_reverse   = 1;
  cfg.display.mirror_y      = 1;
  cfg.display.contrast      = 0x3F;

  if (uc1701_lcd_init(&lcd, &cfg) != UC1701_OK) {
    for (;;) { /* init failed */ }
  }

  uc1701_lcd_clear(&lcd, 0);
  uc1701_lcd_draw_string_2x(&lcd, 8, 8, "UCOG", 1);
  uc1701_lcd_draw_string(&lcd, 8, 32, "Hello World!", 1);
  uc1701_lcd_draw_string_fa(&lcd, 8, 48, u8"سلام");
  uc1701_lcd_update(&lcd);
}

void loop()
{
  /* idle */
}
