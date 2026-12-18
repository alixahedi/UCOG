/**
 * @file    uc1701_port_arduino.h
 * @brief   Arduino GPIO/delay hooks for UCOG (works on AVR, SAMD, ESP, …).
 *
 * Pin mapping: set cfg.bus.*.port = 0 (unused), cfg.bus.*.pin = Arduino pin number.
 */
#ifndef UC1701_PORT_ARDUINO_H
#define UC1701_PORT_ARDUINO_H

#include "uc1701_lcd.h"

#ifdef __cplusplus
extern "C" {
#endif

void uc1701_port_arduino(uc1701_port_t *port);

#ifdef __cplusplus
}
#endif

#endif /* UC1701_PORT_ARDUINO_H */
