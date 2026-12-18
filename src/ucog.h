/**
 * @file    ucog.h
 * @brief   UCOG — Universal COG LCD library (UC1701 / ST7565 family)
 *
 * One include for sketches and apps:
 *   #include <ucog.h>
 *
 * Then pick a port:
 *   uc1701_port_arduino(&cfg.port);   // Arduino / AVR boards
 *   uc1701_port_avr(&cfg.port);       // bare-metal AVR
 *   uc1701_port_stm32_hal(&cfg.port); // STM32Cube HAL
 *
 * Author: Ali Xahedi — https://github.com/alixahedi
 * License: MIT
 */
#ifndef UCOG_H
#define UCOG_H

#include "uc1701_lcd.h"
#include "uc1701_font.h"
#include "uc1701_persian.h"
#include "uc1701_bitmap.h"

#if defined(ARDUINO)
#include "port/arduino/uc1701_port_arduino.h"
#elif defined(__AVR__) && !defined(ARDUINO)
#include "port/avr/uc1701_port_avr.h"
#elif defined(USE_HAL_DRIVER) || defined(STM32F1) || defined(STM32F4) || defined(STM32L4) || defined(STM32G0) || defined(STM32F103xE) || defined(STM32F103xB)
#include "port/stm32_hal/uc1701_port_stm32.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

/** Library brand / version (semantic). */
#define UCOG_NAME     "UCOG"
#define UCOG_VERSION  "1.0.0"

#ifdef __cplusplus
}
#endif

#endif /* UCOG_H */
