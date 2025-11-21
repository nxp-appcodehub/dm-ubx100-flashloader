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

/** @file phscaUtilsParseStatusCode.h*/

#ifndef PHSCAUTILS_PARSESTATUSCODE_H_

#define PHSCAUTILS_PARSESTATUSCODE_H_ 1

#include "phscaRadioModemTypes.h"

/* Types definitions */

/* Data declarations */

/* Functions declarations */
/**
 * Extract Radio Modem status information from received payload.
 *
 * @return PHSCA_RADIOMODEM_STATUS_ERROR in case FSCI payload contains unknown status code, otherwise
 * status from Radio Modem.
 * */
phscaRadioModem_Status_t phscaUtilsParseStatusCode(void);

#endif /* PHSCAUTILS_PARSESTATUSCODE_H_ */
