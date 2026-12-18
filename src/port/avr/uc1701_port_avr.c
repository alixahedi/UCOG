/**
 * @file    uc1701_port_avr.c
 * @brief   Bare-metal AVR GPIO/delay for UCOG.
 */
#if defined(__AVR__)

#include "uc1701_port_avr.h"
#include <avr/io.h>
#include <util/delay.h>

static volatile uint8_t *avr_ddr_from_port(void *port)
{
    /* Classic AVR: PORTx at address N, DDRx at N-1 */
    return (volatile uint8_t *)((volatile uint8_t *)port - 1);
}

static void avr_pin_write(void *port, uint16_t pin, int level)
{
    volatile uint8_t *portr = (volatile uint8_t *)port;
    uint8_t mask = (uint8_t)(1U << (pin & 7U));
    if (level) {
        *portr |= mask;
    } else {
        *portr &= (uint8_t)~mask;
    }
}

static void avr_pin_init_output(void *port, uint16_t pin)
{
    volatile uint8_t *ddr = avr_ddr_from_port(port);
    uint8_t mask = (uint8_t)(1U << (pin & 7U));
    *ddr |= mask;
}

static void avr_delay_ms(uint32_t ms)
{
    while (ms--) {
        _delay_ms(1);
    }
}

void uc1701_port_avr(uc1701_port_t *port)
{
    if (port == 0) {
        return;
    }
    port->pin_write = avr_pin_write;
    port->pin_init_output = avr_pin_init_output;
    port->delay_ms = avr_delay_ms;
}

#else /* not AVR */

#include "uc1701_port_avr.h"

void uc1701_port_avr(uc1701_port_t *port)
{
    (void)port;
}

#endif /* __AVR__ */
