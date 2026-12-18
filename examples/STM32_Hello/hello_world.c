/**
 * UCOG — STM32 HAL usage sketch
 * Author: Ali Xahedi — https://github.com/alixahedi
 * License: MIT
 */
#include "ucog.h"
#include "port/stm32_hal/uc1701_port_stm32.h"

void example_ucog_hello(void)
{
    static uc1701_lcd_t lcd;
    uc1701_lcd_config_t cfg;

    uc1701_lcd_config_defaults(&cfg);
    uc1701_port_stm32_hal(&cfg.port);

    cfg.bus.sck.port = GPIOB; cfg.bus.sck.pin = GPIO_PIN_12;
    cfg.bus.sdi.port = GPIOB; cfg.bus.sdi.pin = GPIO_PIN_13;
    cfg.bus.a0.port  = GPIOB; cfg.bus.a0.pin  = GPIO_PIN_3;
    cfg.bus.rst.port = GPIOD; cfg.bus.rst.pin = GPIO_PIN_2;
    cfg.bus.cs.port  = GPIOC; cfg.bus.cs.pin  = GPIO_PIN_12;

    cfg.display.column_offset = 4U;
    cfg.display.seg_reverse   = 1U;
    cfg.display.mirror_y      = 1U;

    if (uc1701_lcd_init(&lcd, &cfg) != UC1701_OK) {
        return;
    }

    uc1701_lcd_draw_hello_world(&lcd);
    (void)uc1701_lcd_update(&lcd);
}
