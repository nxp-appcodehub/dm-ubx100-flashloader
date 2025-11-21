/*
 * Copyright 2024-2025 NXP
 *
 * NXP Proprietary. This software is owned or controlled by NXP and may only
 * be used strictly in accordance with the applicable license terms. By
 * expressly accepting such terms or by downloading, installing, activating
 * and/or otherwise using the software, you are agreeing that you have read,
 * and that you agree to comply with and are bound by, such license terms.  If
 * you do not agree to be bound by the applicable license terms, then you may
 * not retain, install, activate or otherwise use the software.
 */

/**
 * @brief MCU module implementation.
 */

/* Included Files */

#include "phscaGpio.h"
#include "phscaMcu.h"
#include "phscaTimer.h"

/* Macros definitions */

#ifdef STATIC
    #undef STATIC
#endif

#ifdef UNIT_TEST
    #define STATIC
#else
    #define STATIC static
#endif

/** Time in milliseconds to keep RDY_N, CS_N and RST_N lines low. */
#define PHSCA_MCU_KEEP_LOW_STATE_TIME (1000u)
/** Time in milliseconds to wait until IRQ_N lines goes low. */
#define PHSCA_MCU_WAIT_FOR_IRQ_N_LOW  (250000u)
/** Time in milliseconds to wait until IRQ_N lines goes high. */
#define PHSCA_MCU_WAIT_FOR_IRQ_N_HIGH (1000u)

/* Types definitions */

/* Data declarations */

/* Functions definitions */

/**
 * Function is used to restore default GPIO pin configuration
 * for RDY_N, CS_N, RST_N pins.
 */
STATIC void phscaMcu_RestoreDefaultGpioConfig(void);

/**
 * Function is used to initiate handshake sequence by setting:
 * 1.) RST_N line to low, CS_N line to low, RDY_N line to low.
 * 2.) Keeping lines in that state for 1ms.
 */
STATIC void phscaMcu_InitiateHandShake(void);

/**
 * Function is used to verify if handshake is properly executed.
 * @param[in] confirmationLevel IRQ_N line to be checked in specific handshake phase.
 * @param[in] timeout Timeout in microseconds for which confirmation level should be expected.
 * @return #PHSCA_MCU_STATUS_SUCCESS if call is successful.\n
 * @return #PHSCA_MCU_STATUS_INVALID_PARAMETER if @p confirmationLevel is invalid or @p timeout is 0u.\n
 * #PHSCA_MCU_STATUS_ERROR if handshake failed.
 */
STATIC phscaMcu_Status_t
    phscaMcu_WaitForConfirmation(phscaGpio_Level_t const confirmationLevel, uint32_t const timeout);

/**
 * Function handles handshake failure.
 */
STATIC void phscaMcu_HandleHandshakeFailure(void);

STATIC void phscaMcu_RestoreDefaultGpioConfig(void)
{
    /* Roll back RDY_N pin configuration. */
    (void)phscaGpio_ConfigurePin(PHSCA_GPIO_RDY_N, PHSCA_GPIO_DIRECTION_INPUT, PHSCA_GPIO_LEVEL_LOW);
    /* Roll back CS_N pin level state. */
    (void)phscaGpio_SetLevel(PHSCA_GPIO_CS_N, PHSCA_GPIO_LEVEL_HIGH);
    /* Roll back CS_N pin level state. */
    (void)phscaGpio_SetLevel(PHSCA_GPIO_RST_N, PHSCA_GPIO_LEVEL_HIGH);
}

STATIC void phscaMcu_InitiateHandShake(void)
{
    /* Set RST_N line to low state. */
    (void)phscaGpio_SetLevel(PHSCA_GPIO_RST_N, PHSCA_GPIO_LEVEL_LOW);
    /* Set CS_N line to low state. */
    (void)phscaGpio_SetLevel(PHSCA_GPIO_CS_N, PHSCA_GPIO_LEVEL_LOW);
    /* Set RDY_N line to low state. */
    (void)phscaGpio_SetLevel(PHSCA_GPIO_RDY_N, PHSCA_GPIO_LEVEL_LOW);

    /* Delay for 1ms */
    (void)phscaTimer_Delay((uint32_t const)PHSCA_MCU_KEEP_LOW_STATE_TIME);
}

STATIC phscaMcu_Status_t phscaMcu_WaitForConfirmation(phscaGpio_Level_t const confirmationLevel, uint32_t const timeout)
{
    phscaTimer_Status_t timerStatus = PHSCA_TIMER_STATUS_ERROR;
    phscaGpio_Level_t   irqnState   = PHSCA_GPIO_LEVEL_COUNT;

    if ((PHSCA_GPIO_LEVEL_COUNT <= confirmationLevel) || (0u == timeout))
    {
        return PHSCA_MCU_STATUS_INVALID_PARAMETER;
    }

    /* Start timer to count. */
    (void)phscaTimer_Start(timeout);

    /* Loop for timeout number of milliseconds or till IRQ_N gets confirmationLevel. */
    do
    {
        irqnState   = phscaGpio_GetLevel(PHSCA_GPIO_IRQ_N);
        timerStatus = phscaTimer_GetStatus();
    } while ((confirmationLevel != irqnState) && (PHSCA_TIMER_STATUS_RUNNING == timerStatus));

    timerStatus = phscaTimer_Stop();

    if (PHSCA_TIMER_STATUS_SUCCESS != timerStatus)
    {
        /* Timer expired and IRQ_N remained high */
        return PHSCA_MCU_STATUS_ERROR;
    }
    else
    {
        /* IRQ_N line became low within 250ms. */
        return PHSCA_MCU_STATUS_SUCCESS;
    }
}

STATIC void phscaMcu_HandleHandshakeFailure(void)
{
    /* Set RST_N line to low state. */
    (void)phscaGpio_SetLevel(PHSCA_GPIO_RST_N, PHSCA_GPIO_LEVEL_LOW);

    /* Hold RST_N low 1ms. */
    (void)phscaTimer_Delay((uint32_t const)PHSCA_MCU_KEEP_LOW_STATE_TIME);

    /* Set RST_N line to high state. */
    (void)phscaGpio_SetLevel(PHSCA_GPIO_RST_N, PHSCA_GPIO_LEVEL_HIGH);
}

phscaMcu_Status_t phscaMcu_StartFlashLoaderRecovery(void)
{
    phscaMcu_Status_t mcuStatus = PHSCA_MCU_STATUS_ERROR;

    /* Reconfigure RDY_N pin. */
    (void)phscaGpio_ConfigurePin(PHSCA_GPIO_RDY_N, PHSCA_GPIO_DIRECTION_OUTPUT, PHSCA_GPIO_LEVEL_HIGH);

    phscaMcu_InitiateHandShake();

    /* Set RST_N line to high state. */
    (void)phscaGpio_SetLevel(PHSCA_GPIO_RST_N, PHSCA_GPIO_LEVEL_HIGH);

    /* Check if flash recovery sequence is established. */
    mcuStatus = phscaMcu_WaitForConfirmation(PHSCA_GPIO_LEVEL_LOW, PHSCA_MCU_WAIT_FOR_IRQ_N_LOW);

    if (PHSCA_MCU_STATUS_SUCCESS != mcuStatus)
    {
        phscaMcu_RestoreDefaultGpioConfig();

        phscaMcu_HandleHandshakeFailure();

        return mcuStatus;
    }

    /* Set CS_N line to high state. */
    (void)phscaGpio_SetLevel(PHSCA_GPIO_CS_N, PHSCA_GPIO_LEVEL_HIGH);
    /* Set RDY_N line to high state. */
    (void)phscaGpio_SetLevel(PHSCA_GPIO_RDY_N, PHSCA_GPIO_LEVEL_HIGH);

    /* Check if final part of sequence is recognized (CS_N and RDY_N lines set high)
     * by IRQ_N line getting high. */
    mcuStatus = phscaMcu_WaitForConfirmation(PHSCA_GPIO_LEVEL_HIGH, PHSCA_MCU_WAIT_FOR_IRQ_N_HIGH);

    if (PHSCA_MCU_STATUS_SUCCESS != mcuStatus)
    {
        phscaMcu_HandleHandshakeFailure();
    }

    phscaMcu_RestoreDefaultGpioConfig();

    return mcuStatus;
}
