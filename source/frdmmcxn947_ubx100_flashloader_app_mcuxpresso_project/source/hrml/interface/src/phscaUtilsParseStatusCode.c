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

/** @brief  phscaUtilsParseStatusCode.c */

/* Included Files */

#include <phscaUtilsParseStatusCode.h>

#include "phscaFsci.h"

/* Macros definitions */

/* Types definitions */

/* Data declarations */

/* Functions definitions */

phscaRadioModem_Status_t phscaUtilsParseStatusCode(void)
{
    phscaRadioModem_Status_t status   = PHSCA_RADIOMODEM_STATUS_ERROR;

    uint32_t applicationPayloadLength = phscaFsci_GetApplicationDataLength();

    if (applicationPayloadLength >= sizeof(phscaRadioModem_Status_t))
    {
        phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

        status                                   = *(phscaRadioModem_Status_t *)&bufferInfo->bufferAddress[0];

        if (PHSCA_RADIOMODEM_STATUS_ERROR <= status)
        {
            status = PHSCA_RADIOMODEM_STATUS_ERROR;
        }
    }

    return status;
}
