/**
 * @file    uc1701_bus.h
 * @brief   Internal bit-bang SPI for uc1701_lcd (not part of public API).
 */
#ifndef UC1701_BUS_H
#define UC1701_BUS_H

#include "uc1701_lcd.h"

void uc1701_bus_init(uc1701_lcd_t *lcd);
void uc1701_bus_idle(uc1701_lcd_t *lcd);
void uc1701_bus_reset(uc1701_lcd_t *lcd);
void uc1701_bus_begin_burst(uc1701_lcd_t *lcd);
void uc1701_bus_end_burst(uc1701_lcd_t *lcd);
void uc1701_bus_cmd(uc1701_lcd_t *lcd, uint8_t cmd);
void uc1701_bus_burst_cmd(uc1701_lcd_t *lcd, uint8_t cmd);
void uc1701_bus_write_buffer(uc1701_lcd_t *lcd, const uint8_t *buf, uint16_t len);

#endif /* UC1701_BUS_H */
