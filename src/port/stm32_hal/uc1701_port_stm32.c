/**
 * @file    uc1701_port_stm32.c
 * @brief   STM32Cube HAL adapter for UCOG (compiled only on STM32 + HAL).
 */
#include "uc1701_port_stm32.h"

#if defined(USE_HAL_DRIVER) || defined(STM32F103xE) || defined(STM32F103xB) || \
    defined(STM32F103xC) || defined(STM32F1) || defined(STM32F4) || \
    defined(STM32L4) || defined(STM32G0)

#if defined(STM32F4) || defined(STM32F4xx)
#include "stm32f4xx_hal.h"
#elif defined(STM32L4) || defined(STM32L4xx)
#include "stm32l4xx_hal.h"
#elif defined(STM32G0) || defined(STM32G0xx)
#include "stm32g0xx_hal.h"
#else
#include "stm32f1xx_hal.h"
#endif

static void stm32_pin_write(void *port, uint16_t pin, int level)
{
    HAL_GPIO_WritePin((GPIO_TypeDef *)port, pin,
                      level ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

static void stm32_pin_init_output(void *port, uint16_t pin)
{
    GPIO_InitTypeDef cfg = {0};
    cfg.Pin = pin;
    cfg.Mode = GPIO_MODE_OUTPUT_PP;
    cfg.Pull = GPIO_NOPULL;
    cfg.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init((GPIO_TypeDef *)port, &cfg);
}

static void stm32_delay_ms(uint32_t ms)
{
    HAL_Delay(ms);
}

void uc1701_port_stm32_hal(uc1701_port_t *port)
{
    if (port == 0) {
        return;
    }
    port->pin_write = stm32_pin_write;
    port->pin_init_output = stm32_pin_init_output;
    port->delay_ms = stm32_delay_ms;
}

#else /* not STM32 HAL — keep translation unit non-empty for Arduino/AVR builds */

void uc1701_port_stm32_hal(uc1701_port_t *port)
{
    (void)port;
}

#endif
