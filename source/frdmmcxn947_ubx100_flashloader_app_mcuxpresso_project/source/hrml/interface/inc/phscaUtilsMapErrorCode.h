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

/** @file phscaUtilsMapErrorCode.h*/

#ifndef PHSCAUTILS_MAPERRORCODE_H_

#define PHSCAUTILS_MAPERRORCODE_H_ 1

#include "phscaRadioModemTypes.h"
#include "phscaFsci.h"

/* Types definitions */

/* Data declarations */

/* Functions declarations */

/**
 * Map FSCI status code into Radio Modem status code.
 *
 * @param[in] fsciStatus FSCI Status Code to be translated into Radio Modem Status Code.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if @p fsciStatus equals PHSCA_FSCI_STATUS_SUCCESS.
 * - #PHSCA_RADIOMODEM_STATUS_TIMEOUT if @p fsciStatus equals PHSCA_FSCI_STATUS_TIMEOUT.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if @p fsciStatus equals PHSCA_FSCI_STATUS_NOT_INITIALIZED.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR otherwise.
 * */
phscaRadioModem_Status_t phscaUtilsMapErrorCode(phscaFsci_Status_t fsciStatus);

#endif /* PHSCAUTILS_MAPERRORCODE_H_ */
