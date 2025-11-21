/*
 * Copyright 2023-2024 NXP
 *
 * NXP Proprietary. This software is owned or controlled by NXP and may only
 * be used strictly in accordance with the applicable license terms. By
 * expressly accepting such terms or by downloading, installing, activating
 * and/or otherwise using the software, you are agreeing that you have read,
 * and that you agree to comply with and are bound by, such license terms.  If
 * you do not agree to be bound by the applicable license terms, then you may
 * not retain, install, activate or otherwise use the software.
 */

#ifndef PHSCA_GPIO_CONFIG_INT_H_

#define PHSCA_GPIO_CONFIG_INT_H_ 1

/* Included Files */

#include "phscaGpioConfig.h"
#include "phscaGpio.h"

#ifdef UNIT_TEST
    #include "fsl_clock_Fake.h"
    #include "fsl_gpio_Fake.h"
    #include "fsl_port_Fake.h"
    #include "phscaGpioConfig_Fakes.h"
#else
    #include <fsl_clock.h>
    #include <fsl_gpio.h>
    #include <fsl_port.h>
#endif

/* Macros definitions */

/* Types definitions */

#ifndef UNIT_TEST
/**
 * Data structure for storing all relevant GPIO hardware configuration
 */
typedef struct __PACKED phscaGpio_Config_s
{
    /** GPIO line name */
    phscaGpio_t name;
    /** GPIO pin direction (input/output) */
    phscaGpio_Direction_t direction;
    /** GPIO pin initial level (low/high) - valid for output pins only */
    phscaGpio_Level_t initLevel;
    /** GPIO peripheral base pointer */
    GPIO_Type *gpioBasePtr;
    /**PORT peripheral base pointer */
    PORT_Type *portBasePtr;
    /** GPIO pin number */
    uint32_t pin;
} phscaGpio_Config_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaGpio_Config_t) == (1u + 1u + 1u + 4u + 4u + 4u), "sizeof(phscaGpio_Config_t) must be exactly 15 bytes");

/* clang-format off */

/**
 * Initialization of data structure storing all relevant GPIO hardware configuration for Hexagon project implementation
 * on MCXN947 board.
 */
STATIC phscaGpio_Config_t const gpioConfigs[PHSCA_GPIO_COUNT] = {
    // IRQ_N
    {.name        = PHSCA_GPIO_IRQ_N,
     .direction   = PHSCA_GPIO_DIRECTION_INPUT,
     .initLevel   = PHSCA_GPIO_LEVEL_HIGH,
     .gpioBasePtr = PHSCA_GPIO_IRQ_N_GPIO_BASE,
     .portBasePtr = PHSCA_GPIO_IRQ_N_PORT_BASE,
     .pin         = PHSCA_GPIO_IRQ_N_PIN},
    // RDY_N
    {.name        = PHSCA_GPIO_RDY_N,
     .direction   = PHSCA_GPIO_DIRECTION_INPUT,
     .initLevel   = PHSCA_GPIO_LEVEL_HIGH,
     .gpioBasePtr = PHSCA_GPIO_RDY_N_GPIO_BASE,
     .portBasePtr = PHSCA_GPIO_RDY_N_PORT_BASE,
     .pin         = PHSCA_GPIO_RDY_N_PIN},
    // CS_N
    {.name        = PHSCA_GPIO_CS_N,
     .direction   = PHSCA_GPIO_DIRECTION_OUTPUT,
     .initLevel   = PHSCA_GPIO_LEVEL_HIGH,
     .gpioBasePtr = PHSCA_GPIO_CS_N_GPIO_BASE,
     .portBasePtr = PHSCA_GPIO_CS_N_PORT_BASE,
     .pin         = PHSCA_GPIO_CS_N_PIN},
    // RST_N
    {.name        = PHSCA_GPIO_RST_N,
     .direction   = PHSCA_GPIO_DIRECTION_OUTPUT,
     .initLevel   = PHSCA_GPIO_LEVEL_HIGH,
     .gpioBasePtr = PHSCA_GPIO_RST_N_GPIO_BASE,
     .portBasePtr = PHSCA_GPIO_RST_N_PORT_BASE,
     .pin         = PHSCA_GPIO_RST_N_PIN},
};

    /* clang-format on */

#endif

/* Data declarations */

/* Functions declarations */

#endif /* PHSCA_GPIO_CONFIG_INT_H_ */
