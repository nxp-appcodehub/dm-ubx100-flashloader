/*
 * Copyright 2023-2025 NXP
 *
 * NXP Proprietary. This software is owned or controlled by NXP and may only
 * be used strictly in accordance with the applicable license terms. By
 * expressly accepting such terms or by downloading, installing, activating
 * and/or otherwise using the software, you are agreeing that you have read,
 * and that you agree to comply with and are bound by, such license terms.  If
 * you do not agree to be bound by the applicable license terms, then you may
 * not retain, install, activate or otherwise use the software.
 */

/** @brief Implementation of commonly used function accross Operation Groups. */

#ifdef STATIC
    #undef STATIC
#endif
#ifdef UNIT_TEST
    #define STATIC
#else
    #define STATIC static
#endif

/* Included Files */

#include <stdbool.h>

#include "phscaGpioConfig_int.h"

#include "phscaGpio.h"

/* Macros definitions */

/** Input Buffer Enable: Enables */
#define PHSCA_GPIO_PCR_IBE_ENABLE     0x00000001u
/** Max number of GPIO pins per port */
#define PHSCA_GPIO_MAX_NUMBER_OF_PINS 32u

/** Port Pin Control Input Buffer Enable mask for 12th bit (IBE) of the 32-bit PCR register */
#define PHSCA_GPIO_PORT_PCR_IBE_MASK  0x00001000u
/** Port Pin Control Input Buffer Enable shift */
#define PHSCA_GPIO_PORT_PCR_IBE_SHIFT 12u
/** Port Pin Control Input Buffer Enable
 *  b0 Disables digital input buffer
 *  b1 Enables digital input buffer
 */
#define PHSCA_GPIO_PORT_PCR_IBE(x)    ((x << PHSCA_GPIO_PORT_PCR_IBE_SHIFT) & PHSCA_GPIO_PORT_PCR_IBE_MASK)

/* Types definitions */

/* Data declarations */

/** Shows if gpio module has been initialized */
STATIC bool isGpioInitialized = false;

/* Functions definitions */

phscaGpio_Status_t phscaGpio_Init(void)
{
    phscaGpio_Status_t status = PHSCA_GPIO_STATUS_ERROR;

    if (false == isGpioInitialized)
    {
        CLOCK_EnableClock(kCLOCK_Gpio0);
        CLOCK_EnableClock(kCLOCK_Port0);
        CLOCK_EnableClock(kCLOCK_Gpio1);
        CLOCK_EnableClock(kCLOCK_Port1);
#if (defined(OM_UBX100_001_REV_A) && (OM_UBX100_001_REV_A == 1)) || \
    (defined(OM_UBX100_001_REV_B) && (OM_UBX100_001_REV_B == 1))
        CLOCK_EnableClock(kCLOCK_Gpio3);
        CLOCK_EnableClock(kCLOCK_Port3);
#endif
        CLOCK_EnableClock(kCLOCK_Gpio4);
        CLOCK_EnableClock(kCLOCK_Port4);

        for (uint32_t i = 0u; i < (uint32_t)PHSCA_GPIO_COUNT; ++i)
        {
            /* Fetch specific pin configuration. */
            phscaGpio_Config_t const *const gpioConfig = &gpioConfigs[i];

            /* Initialize local variables. */
            GPIO_Type *const            gpioHandle     = gpioConfig->gpioBasePtr;
            PORT_Type *const            portHandle     = gpioConfig->portBasePtr;
            uint32_t const              pin            = gpioConfig->pin;
            phscaGpio_Direction_t const direction      = gpioConfig->direction;
            phscaGpio_Level_t const     level          = gpioConfig->initLevel;

            if ((PHSCA_GPIO_COUNT <= (gpioConfig->name)) || (PHSCA_GPIO_DIRECTION_COUNT <= direction) ||
                (PHSCA_GPIO_LEVEL_COUNT <= level) || (PHSCA_GPIO_MAX_NUMBER_OF_PINS <= pin) || (NULL == gpioHandle) ||
                (NULL == portHandle))
            {
                return PHSCA_GPIO_STATUS_INVALID_CONFIGURATION;
            }

            gpio_pin_config_t config;
            port_pin_config_t portPinConfig;

            /* Configure common port pin settings. */
            portPinConfig.driveStrength       = kPORT_LowDriveStrength;
            portPinConfig.invertInput         = kPORT_InputNormal;
            portPinConfig.lockRegister        = kPORT_UnlockRegister;
            portPinConfig.mux                 = kPORT_MuxAlt0;
            portPinConfig.openDrainEnable     = kPORT_OpenDrainDisable;
            portPinConfig.passiveFilterEnable = kPORT_PassiveFilterDisable;
            portPinConfig.pullValueSelect     = kPORT_LowPullResistor;
            portPinConfig.slewRate            = kPORT_SlowSlewRate;

            if (PHSCA_GPIO_DIRECTION_OUTPUT == direction)
            {
                /* Configure direction */
                config.pinDirection       = kGPIO_DigitalOutput;
                /* Configure output level state. */
                config.outputLogic        = (uint8_t)level;

                /* Configure port pin settings for Output mode. */
                portPinConfig.inputBuffer = kPORT_InputBufferDisable;
                portPinConfig.pullSelect  = kPORT_PullDisable;
            }
            else
            {
                /* Configure direction */
                config.pinDirection       = kGPIO_DigitalInput;
                /* Configure level state, not relevant for input pin. */
                config.outputLogic        = 0u;

                /* Configure port pin settings for Input mode. */
                portPinConfig.inputBuffer = kPORT_InputBufferEnable;
                portPinConfig.pullSelect  = kPORT_PullUp;
            }

            GPIO_PinInit(gpioHandle, pin, &config);
            PORT_SetPinConfig(portHandle, pin, &portPinConfig);

            PORT_SetPinMux(portHandle, pin, kPORT_MuxAlt0);

            portHandle->PCR[pin] &= ~(PHSCA_GPIO_PORT_PCR_IBE_MASK);
            portHandle->PCR[pin] |= PHSCA_GPIO_PORT_PCR_IBE(PHSCA_GPIO_PCR_IBE_ENABLE);
        }

        isGpioInitialized = true;
        status            = PHSCA_GPIO_STATUS_SUCCESS;
    }

    return status;
}

phscaGpio_Status_t phscaGpio_ConfigurePin(
    phscaGpio_t const pin, phscaGpio_Direction_t const direction, phscaGpio_Level_t const level)
{
    port_pin_config_t portPinConfig;
    gpio_pin_config_t newPinConfig;

    if ((PHSCA_GPIO_COUNT <= pin) || (PHSCA_GPIO_LEVEL_COUNT <= level))
    {
        return PHSCA_GPIO_STATUS_INVALID_PARAMETER;
    }

    if (false == isGpioInitialized)
    {
        return PHSCA_GPIO_STATUS_NOT_INITIALIZED;
    }

    phscaGpio_Config_t const *const pinConfig = &gpioConfigs[pin];

    /* Configure common port pin settings. */
    portPinConfig.driveStrength               = kPORT_LowDriveStrength;
    portPinConfig.invertInput                 = kPORT_InputNormal;
    portPinConfig.lockRegister                = kPORT_UnlockRegister;
    portPinConfig.mux                         = kPORT_MuxAlt0;
    portPinConfig.openDrainEnable             = kPORT_OpenDrainDisable;
    portPinConfig.passiveFilterEnable         = kPORT_PassiveFilterDisable;
    portPinConfig.pullValueSelect             = kPORT_LowPullResistor;
    portPinConfig.slewRate                    = kPORT_SlowSlewRate;

    switch (direction)
    {
        case PHSCA_GPIO_DIRECTION_INPUT:
            if (PHSCA_GPIO_LEVEL_LOW != level)
            {
                /* Input level only low state allowed for configuration. */
                return PHSCA_GPIO_STATUS_INVALID_PARAMETER;
            }

            /* Configure direction */
            newPinConfig.pinDirection = kGPIO_DigitalInput;
            /* Configure Low level state, not relevant for input pin. */
            newPinConfig.outputLogic  = (uint8_t)level;
            /* Configure port pin settings for Input mode. */
            portPinConfig.inputBuffer = kPORT_InputBufferEnable;
            portPinConfig.pullSelect  = kPORT_PullUp;
            break;
        case PHSCA_GPIO_DIRECTION_OUTPUT:
            /* Configure direction. */
            newPinConfig.pinDirection = kGPIO_DigitalOutput;
            /* Configure output level state. */
            newPinConfig.outputLogic  = (uint8_t)level;
            /* Configure port pin settings for Output mode. */
            portPinConfig.inputBuffer = kPORT_InputBufferDisable;
            portPinConfig.pullSelect  = kPORT_PullDisable;
            break;
        default:
            return PHSCA_GPIO_STATUS_INVALID_PARAMETER;
            break;
    }

    GPIO_PinInit((pinConfig->gpioBasePtr), (pinConfig->pin), &newPinConfig);
    PORT_SetPinConfig((pinConfig->portBasePtr), (pinConfig->pin), &portPinConfig);

    return PHSCA_GPIO_STATUS_SUCCESS;
}

phscaGpio_Status_t phscaGpio_SetLevel(phscaGpio_t const pin, phscaGpio_Level_t const level)
{
    if (false == isGpioInitialized)
    {
        return PHSCA_GPIO_STATUS_NOT_INITIALIZED;
    }

    if (PHSCA_GPIO_COUNT <= pin || PHSCA_GPIO_LEVEL_COUNT <= level)
    {
        return PHSCA_GPIO_STATUS_INVALID_PARAMETER;
    }

    phscaGpio_Config_t const *const gpioConfig = &gpioConfigs[pin];

    /* Pin direction mask */
    uint32_t const pinDirectionMask            = ((uint32_t)1u) << (gpioConfig->pin);
    /* Fetch pin direction setting from PDDR register. */
    uint32_t const pinDirection                = ((gpioConfig->gpioBasePtr->PDDR) & pinDirectionMask);

    if (((uint32_t)PHSCA_GPIO_DIRECTION_INPUT) == pinDirection)
    {
        return PHSCA_GPIO_STATUS_ERROR;
    }

    GPIO_PinWrite(gpioConfig->gpioBasePtr, gpioConfig->pin, (uint8_t)level);

    return PHSCA_GPIO_STATUS_SUCCESS;
}

phscaGpio_Level_t phscaGpio_GetLevel(phscaGpio_t const pin)
{
    phscaGpio_Config_t const *const gpioConfig = &gpioConfigs[pin];

    return (phscaGpio_Level_t)GPIO_PinRead(gpioConfig->gpioBasePtr, gpioConfig->pin);
}
