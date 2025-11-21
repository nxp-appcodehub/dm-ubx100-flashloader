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

#ifndef PHSCA_TIMER_H_

#define PHSCA_TIMER_H_ 1

/**
 * This file contains all Timer related functions.
 */

/* Included Files */
#include <stdint.h>

#include "phscaRadioModemTypes.h"

/* Macros definitions */

/* Types definitions */

/** Timer status enumeration definition. */
typedef enum phscaTimer_Status_e
{
    /** Status Success */
    PHSCA_TIMER_STATUS_SUCCESS           = PHSCA_RADIOMODEM_STATUS_SUCCESS,
    /** Status Invalid parameter */
    PHSCA_TIMER_STATUS_INVALID_PARAMETER = PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER,
    /** Status Not Initialized */
    PHSCA_TIMER_STATUS_NOT_INITIALIZED   = PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED,
    /** Status Error */
    PHSCA_TIMER_STATUS_ERROR             = PHSCA_RADIOMODEM_STATUS_ERROR,
    /** Status Idle */
    PHSCA_TIMER_STATUS_IDLE              = 32u,
    /** Status Running */
    PHSCA_TIMER_STATUS_RUNNING           = 33u,
    /** Status Reserved */
    PHSCA_TIMER_STATUS_RESERVED          = PHSCA_RADIOMODEM_STATUS_RESERVED
} phscaTimer_Status_t;

/* Data declarations */

/* Functions declarations */

/**
 * Initializes Timer module.
 *
 * @return #PHSCA_TIMER_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_TIMER_STATUS_ERROR if initialization fails.
 */
phscaTimer_Status_t phscaTimer_Init(void);

/**
 * Starts timer to count time. Timer is configured to work in one shot,
 * which means once timer reaches match value, it will automatically stop.
 *
 * @param[in] microSeconds Number of microseconds to count.
 *
 * @return #PHSCA_TIMER_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_TIMER_STATUS_INVALID_PARAMETER if @p microSeconds is 0ul.\n
 * #PHSCA_TIMER_STATUS_ERROR if timer is already running.\n
 * #PHSCA_TIMER_STATUS_NOT_INITIALIZED if timer is not initialized.\n
 */
phscaTimer_Status_t phscaTimer_Start(uint32_t const microSeconds);

/**
 * Stops timer.
 *
 * @return #PHSCA_TIMER_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_TIMER_STATUS_ERROR if timer is not running.\n
 * #PHSCA_TIMER_STATUS_NOT_INITIALIZED if timer is not initialized.\n
 */
phscaTimer_Status_t phscaTimer_Stop(void);

/**
 * Checks Timer status.
 *
 * @return #PHSCA_TIMER_STATUS_RUNNING if timer is running.\n
 * #PHSCA_TIMER_STATUS_IDLE if timer is not running.\n
 * #PHSCA_TIMER_STATUS_NOT_INITIALIZED if timer is not initialized.\n
 */
phscaTimer_Status_t phscaTimer_GetStatus(void);

/**
 * Delay execution for specified amount of time.
 *
 * @return #PHSCA_TIMER_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_TIMER_STATUS_INVALID_PARAMETER if @p microSeconds is 0ul.\n
 * #PHSCA_TIMER_STATUS_NOT_INITIALIZED if timer is not initialized.\n
 * #PHSCA_TIMER_STATUS_ERROR if error occurs.
 */
phscaTimer_Status_t phscaTimer_Delay(uint32_t const microSeconds);

#endif /* PHSCA_TIMER_H_ */
