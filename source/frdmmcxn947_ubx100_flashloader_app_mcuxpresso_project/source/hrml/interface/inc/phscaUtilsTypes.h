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

#ifndef PHSCA_UTILS_TYPES_H_

#define PHSCA_UTILS_TYPES_H_ 1

/**
 * This file contains all Utility related functions.
 */

/* Included Files */

/* Macros definitions */

/* Types definitions */

/** Utils module return codes */
typedef enum phscaUtils_Status_e
{
    /** Utils Success */
    PHSCA_UTILS_STATUS_SUCCESS,
    /** Utils Invalid parameter */
    PHSCA_UTILS_STATUS_INVALID_PARAMETER,
    /** Utils Invalid operation */
    PHSCA_UTILS_STATUS_INVALID_OPERATION,
    /** Utils error, general purpose error */
    PHSCA_UTILS_STATUS_ERROR
} phscaUtils_Status_t;

/* Data declarations */

/* Functions declarations */

#endif /* PHSCA_UTILS_TYPES_H_ */
