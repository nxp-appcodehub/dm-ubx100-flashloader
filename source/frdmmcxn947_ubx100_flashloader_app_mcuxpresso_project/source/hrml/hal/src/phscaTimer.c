/*
 * Copyright 2023 NXP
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

/* Included Files */
#include <stdbool.h>

#include "phscaTimerConfig_int.h"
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

/** Counter enabled bit filed (CEN) mask */
#define PHSCA_TIMER_CEN_MASK                          0x00000001u
#define PHSCA_TIMER_RST_MASK                          0x00000002u
/** CEN bit extraction macro to check if timer is enabled */
#define PHSCA_TIMER_ENABLED(CTIM)                     ((CTIM->TCR) & PHSCA_TIMER_CEN_MASK)
/** Default Timer match value */
#define PHSCA_TIMER_DEF_MATCH_VAL                     0u
/** Reads data from TC register */
#define PHSCA_TIMER_GET_TC_VAL(CTIM)                  (CTIM->TC)
/** Reads data from Match register */
#define PHSCA_TIMER_GET_MATCH_VAL(CTIM, TIM_REG)      (CTIM->MR[TIM_REG])
/** Writes data to Match register */
#define PHSCA_TIMER_SET_MATCH_VAL(CTIM, TIM_REG, VAL) (CTIM->MR[TIM_REG] = VAL)
/** Start timer counting */
#define PHSCA_TIMER_START(CTIM)                       (CTIM->TCR |= PHSCA_TIMER_CEN_MASK)
/** Stop timer */
#define PHSCA_TIMER_STOP(CTIM)                        (CTIM->TCR &= ~PHSCA_TIMER_CEN_MASK)
/** Reset timer */
#define PHSCA_TIMER_RST(CTIM)               \
    {                                       \
        CTIM->TCR |= PHSCA_TIMER_RST_MASK;  \
        CTIM->TCR &= ~PHSCA_TIMER_RST_MASK; \
    }

/* Types definitions */

/* Data declarations */

/** Shows if timer module have been initialized */
STATIC bool isTimerInitialized = false;

/* Functions definitions */

phscaTimer_Status_t phscaTimer_Init(void)
{
    phscaTimer_Status_t status = PHSCA_TIMER_STATUS_ERROR;

    if (false == isTimerInitialized)
    {
        CLOCK_AttachClk(PHSCA_TIMER_CLK);

        CLOCK_SetClkDiv(PHSCA_TIMER_CLK_DIV_NAME, PHSCA_TIMER_CLK_DIV);

        ctimer_config_t const config = {/* Run as a timer */
                                        .mode     = kCTIMER_TimerMode,
                                        /* This field is ignored when mode is timer */
                                        .input    = kCTIMER_Capture_0,
                                        /* Timer counter is incremented on every APB bus clock */
                                        .prescale = 0};

        CTIMER_Init(PHSCA_TIMER, &config);

        ctimer_match_config_t matchConfig;
        matchConfig.enableCounterReset = true;
        matchConfig.enableCounterStop  = true;
        matchConfig.matchValue         = PHSCA_TIMER_DEF_MATCH_VAL;
        matchConfig.outControl         = kCTIMER_Output_NoAction;
        matchConfig.outPinInitState    = false;
        matchConfig.enableInterrupt    = false;
        CTIMER_SetupMatch(PHSCA_TIMER, PHSCA_TIMER_MATCH, &matchConfig);

        isTimerInitialized = true;

        status             = PHSCA_TIMER_STATUS_SUCCESS;
    }

    return status;
}

phscaTimer_Status_t phscaTimer_Start(uint32_t const microSeconds)
{
    phscaTimer_Status_t status = PHSCA_TIMER_STATUS_NOT_INITIALIZED;

    if (0u == microSeconds)
    {
        return PHSCA_TIMER_STATUS_INVALID_PARAMETER;
    }

    if (true == isTimerInitialized)
    {
        if (0u == PHSCA_TIMER_ENABLED(PHSCA_TIMER))
        {
            PHSCA_TIMER_RST(PHSCA_TIMER);
            PHSCA_TIMER_SET_MATCH_VAL(PHSCA_TIMER, PHSCA_TIMER_MATCH, microSeconds);
            PHSCA_TIMER_START(PHSCA_TIMER);

            status = PHSCA_TIMER_STATUS_SUCCESS;
        }
        else
        {
            status = PHSCA_TIMER_STATUS_ERROR;
        }
    }

    return status;
}

phscaTimer_Status_t phscaTimer_Stop(void)
{
    phscaTimer_Status_t status = PHSCA_TIMER_STATUS_NOT_INITIALIZED;

    if (true == isTimerInitialized)
    {
        if (1u == PHSCA_TIMER_ENABLED(PHSCA_TIMER))
        {
            PHSCA_TIMER_STOP(PHSCA_TIMER);
            PHSCA_TIMER_RST(PHSCA_TIMER);

            status = PHSCA_TIMER_STATUS_SUCCESS;
        }
        else
        {
            status = PHSCA_TIMER_STATUS_ERROR;
        }
    }

    return status;
}

phscaTimer_Status_t phscaTimer_GetStatus(void)
{
    phscaTimer_Status_t status = PHSCA_TIMER_STATUS_NOT_INITIALIZED;

    if (true == isTimerInitialized)
    {
        if (1u == PHSCA_TIMER_ENABLED(PHSCA_TIMER))
        {
            status = PHSCA_TIMER_STATUS_RUNNING;
        }
        else
        {
            status = PHSCA_TIMER_STATUS_IDLE;
        }
    }

    return status;
}

phscaTimer_Status_t phscaTimer_Delay(uint32_t const microSeconds)
{
    phscaTimer_Status_t status = PHSCA_TIMER_STATUS_NOT_INITIALIZED;

    if (0u == microSeconds)
    {
        return PHSCA_TIMER_STATUS_INVALID_PARAMETER;
    }

    if (false == isTimerInitialized)
    {
        return status;
    }

    status = phscaTimer_Start(microSeconds);

    if (PHSCA_TIMER_STATUS_SUCCESS != status)
    {
        return PHSCA_TIMER_STATUS_ERROR;
    }

    do
    {
        status = phscaTimer_GetStatus();
    } while (PHSCA_TIMER_STATUS_RUNNING == status);

    return PHSCA_TIMER_STATUS_SUCCESS;
}
