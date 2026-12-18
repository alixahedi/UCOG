/**
 * @file    uc1701_port_avr.h
 * @brief   Bare-metal AVR port for UCOG (ATmega328P, ATmega32U4, …).
 *
 * Pin mapping:
 *   cfg.bus.sck.port = (void *)&PORTB;
 *   cfg.bus.sck.pin  = 5;   // bit index 0..7  (e.g. PB5)
 *
 * DDR is derived as (PORT - 1) which matches classic AVR I/O layout
 * (PORTx at N, DDRx at N-1).
 */
#ifndef UC1701_PORT_AVR_H
#define UC1701_PORT_AVR_H

#include "uc1701_lcd.h"

#ifdef __cplusplus
extern "C" {
#endif

void uc1701_port_avr(uc1701_port_t *port);

#ifdef __cplusplus
}
#endif

#endif /* UC1701_PORT_AVR_H */
