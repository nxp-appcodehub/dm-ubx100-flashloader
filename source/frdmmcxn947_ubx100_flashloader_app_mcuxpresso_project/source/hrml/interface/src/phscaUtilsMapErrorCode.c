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

/** @brief  phscaUtilsMapErrorCode.c */

/* Included Files */

#include <phscaUtilsMapErrorCode.h>

#include "phscaFsci.h"

/* Macros definitions */

/* Types definitions */

/* Data declarations */

/* Functions definitions */

phscaRadioModem_Status_t phscaUtilsMapErrorCode(phscaFsci_Status_t fsciStatus)
{
    phscaRadioModem_Status_t status;

    switch (fsciStatus)
    {
        case PHSCA_FSCI_STATUS_SUCCESS:
            status = PHSCA_RADIOMODEM_STATUS_SUCCESS;
            break;
        case PHSCA_FSCI_STATUS_TIMEOUT:
            status = PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT;
            break;
        case PHSCA_FSCI_STATUS_NOT_INITIALIZED:
            status = PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED;
            break;
        default:
            status = PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    return status;
}
