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

#ifndef PHSCA_UTILS_HOST_SW_VERSION_H_

#define PHSCA_UTILS_HOST_SW_VERSION_H_ 1

/**
 * This file contains all Host Software Version writing to fixed non-volatile memory location
 * related functions.
 */

/* Included Files */

/* Macros definitions */

/* 27-byte Host Software Version string */
#ifndef SW_VERSION
    #define SW_VERSION "0005.0003.0000-rel-d8692e8"
#endif

/** Host Software version length */
#define PHSCA_HRMI_HOST_SOFTWARE_VERSION_LENGTH 27u

/* Types definitions */

/* Data declarations */

/* Global Host Software Version string variable */
extern char const hostSoftwareVersion[PHSCA_HRMI_HOST_SOFTWARE_VERSION_LENGTH];

/* Functions declarations */

#endif /* PHSCA_UTILS_HOST_SW_VERSION_H_ */
