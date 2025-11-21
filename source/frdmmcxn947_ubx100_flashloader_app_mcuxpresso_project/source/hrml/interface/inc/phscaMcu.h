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

#ifndef PHSCA_MCU_H_

#define PHSCA_MCU_H_ 1

/**
 * This file contains all MCU related functions.
 */

/* Included Files */

#include "phscaRadioModemTypes.h"

/* Macros definitions */

/* Types definitions */

/** MCU module status enumeration definition. */
typedef enum phscaMcu_Status_e
{
    /** Status Success */
    PHSCA_MCU_STATUS_SUCCESS           = PHSCA_RADIOMODEM_STATUS_SUCCESS,
    /** Status Invalid parameter */
    PHSCA_MCU_STATUS_INVALID_PARAMETER = PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER,
    /** Status Error */
    PHSCA_MCU_STATUS_ERROR             = PHSCA_RADIOMODEM_STATUS_ERROR,
    /** Status Reserved */
    PHSCA_MCU_STATUS_RESERVED          = PHSCA_RADIOMODEM_STATUS_RESERVED
} phscaMcu_Status_t;

/* Data declarations */

/* Functions declarations */

/**
 * Function is used to start flash loader recovery sequence.
 * @return #PHSCA_MCU_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_MCU_STATUS_ERROR if flash loader recovery sequence failed.
 */
phscaMcu_Status_t phscaMcu_StartFlashLoaderRecovery(void);

#endif /* PHSCA_MCU_H_ */
