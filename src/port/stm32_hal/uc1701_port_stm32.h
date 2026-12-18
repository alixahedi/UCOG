/**
 * @file    uc1701_port_stm32.h
 * @brief   STM32 HAL GPIO/delay hooks for UCOG.
 *
 * Pin mapping: cfg.bus.*.port = GPIOx, cfg.bus.*.pin = GPIO_PIN_n
 */
#ifndef UC1701_PORT_STM32_H
#define UC1701_PORT_STM32_H

#include "uc1701_lcd.h"

#ifdef __cplusplus
extern "C" {
#endif

void uc1701_port_stm32_hal(uc1701_port_t *port);

#ifdef __cplusplus
}
#endif

#endif /* UC1701_PORT_STM32_H */
