/**
 * @file    uc1701_port_arduino.cpp
 * @brief   Arduino digitalWrite / pinMode / delay adapter for UCOG.
 */
#if defined(ARDUINO)

#include "uc1701_port_arduino.h"
#include <Arduino.h>

extern "C" {

static void arduino_pin_write(void *port, uint16_t pin, int level)
{
    (void)port;
    digitalWrite((uint8_t)pin, level ? HIGH : LOW);
}

static void arduino_pin_init_output(void *port, uint16_t pin)
{
    (void)port;
    pinMode((uint8_t)pin, OUTPUT);
}

static void arduino_delay_ms(uint32_t ms)
{
    delay(ms);
}

void uc1701_port_arduino(uc1701_port_t *port)
{
    if (port == 0) {
        return;
    }
    port->pin_write = arduino_pin_write;
    port->pin_init_output = arduino_pin_init_output;
    port->delay_ms = arduino_delay_ms;
}

} /* extern "C" */

#endif /* ARDUINO */
