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

#ifndef PHSCA_FSCI_CONFIG_INT_H_

#define PHSCA_FSCI_CONFIG_INT_H_          1

/**
 * This file contains FSCI module internal configuration.
 */

/* Included Files */

/* Macros definitions */

/** FSCI Select Interface timeout in microseconds */
#define PHSCA_FSCI_SELECT_IFACE_TIMEOUT   5000u

/** FSCI Deselect Interface timeout in microseconds */
#define PHSCA_FSCI_DESELECT_IFACE_TIMEOUT 5000u

/** FSCI Wait for reply timeout in microseconds */
#define PHSCA_FSCI_REPLY_TIMEOUT          2500000u

/** STX field of FSCI frame used for synchronization of the serial interface. Value is always 0x02u */
#define PHSCA_FSCI_STX                    0x02u

/** Error message Operation Group Code value */
#define PHSCA_FSCI_REPLY_ERROR_OPCODE     0xD0u

/** Error message Message Type value */
#define PHSCA_FSCI_REPLY_ERROR_MSG_TYPE   0xFFu

/** Error message Length value   */
#define PHSCA_FSCI_REPLY_ERROR_LEN        4u

/*
 * Difference in Message Type field between FSCI frame request and confirmation frames
 * FSCI_CONF_MSG_TYPE = FSCI_REQ_MSG_TYPE + 0x80u
 */
#define PHSCA_FSCI_MSG_TYPE_CONFIRM_FLAG  0x80u

/* Types definitions */

/* Data declarations */

/* Functions declarations */

#endif /* PHSCA_FSCI_CONFIG_INT_H_ */
