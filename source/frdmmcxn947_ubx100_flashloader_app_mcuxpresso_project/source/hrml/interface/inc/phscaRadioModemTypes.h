/*
 * Copyright 2023-2024 NXP
 *
 * NXP Proprietary. This software is owned or controlled by NXP and may only
 * be used strictly in accordance with the applicable license terms. By
 * expressly accepting such terms or by downloading, installing, activating
 * and/or otherwise using the software, you are agreeing that you have read,
 * and that you agree to comply with and are bound by, such license terms.  If
 * you do not agree to be bound by the applicable license terms, then you may
 * not retain, install, activate or otherwise use the software.
 */

#ifndef PHSCA_RADIO_MODEM_TYPES_H_

#define PHSCA_RADIO_MODEM_TYPES_H_ 1

/* Included Files */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "phscaUtilsAssert.h"

/* Macros definitions */

/** Maximum buffer length for all HRMI functions that have as input or output a buffer. */
#define PHSCA_HRMI_BUFFER_MAX_LEN   2056u
/** Maximum Tx Payload buffer size. */
#define PHSCA_HRMI_PAYLOAD_MAX_SIZE 2049u
/** No payload for HRMI functions. */
#define PHSCA_HRMI_NO_PAYLOAD_SIZE  0x00u

/* Types definitions */

/**
 * Status codes for the Host Radio Modem Interface APIs. The general status codes values 0-31 are reserved for the HRMI.
 * Any underlying module status enums shall reuse the same naming stucture and values. The modules shall map per
 * assignment the above mentioned codes.
 *
 * Value of #PHSCA_RADIOMODEM_STATUS_RESERVED is reserved to keep the 32 bit size of the enum and shall never be
 * changed.
 *
 * Enumerated values between 0x20 and 0xFFFFFFFE are free to be used by other underlying module status enums.
 */
typedef enum phscaRadioModem_Status_e
{
    /** Radio Modem Success */
    PHSCA_RADIOMODEM_STATUS_SUCCESS           = 0x00u,
    /** Radio Modem Timeout Error */
    PHSCA_RADIOMODEM_STATUS_TIMEOUT           = 0x01u,
    /** Radio Modem Host Timeout Error */
    PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT      = 0x02u,
    /** Radio Modem Invalid Parameter Error */
    PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER = 0x03u,
    /** Radio Modem Busy Error */
    PHSCA_RADIOMODEM_STATUS_BUSY              = 0x04u,
    /** Radio Modem Mode Not Selected Error */
    PHSCA_RADIOMODEM_STATUS_MODE_NOT_SELECTED = 0x05u,
    /** Radio Modem Invalid Operation Error */
    PHSCA_RADIOMODEM_STATUS_INVALID_OPERATION = 0x06u,
    /** Radio Modem Not Initialized Error */
    PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED   = 0x07u,
    /** Radio Modem Not Connected Error */
    PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED     = 0x08u,
    /** Radio Modem Invalid Response Error */
    PHSCA_RADIOMODEM_STATUS_INVALID_RESPONSE  = 0x09u,
    /** Radio Modem Running on Limited clock. No radio operations are working properly */
    PHSCA_RADIOMODEM_STATUS_LIMITED_CLOCK     = 0x0Au,
    /** Radio Modem Unknown Command Error */
    PHSCA_RADIOMODEM_STATUS_UNKNOWN_COMMAND   = 0x1Du,
    /** Radio Modem Not Implemented Error */
    PHSCA_RADIOMODEM_STATUS_NOT_IMPLEMENTED   = 0x1Eu,
    /** Radio Modem General System Error */
    PHSCA_RADIOMODEM_STATUS_ERROR             = 0x1Fu,
    /** This value is intended to keep the 32 bit size of the enum. Shall never be changed. */
    PHSCA_RADIOMODEM_STATUS_RESERVED          = 0xFFFFFFFFu
} phscaRadioModem_Status_t;

/**
 * The Radio Modem operating mode - receiver mode (Rx) or transmission mode (Tx).
 */
typedef enum phscaRadioModem_OperatingMode_e
{
    /** Radio Modem receive functionality */
    PHSCA_RADIOMODEM_OPERATING_MODE_RX,
    /** Radio modem transmit functionality */
    PHSCA_RADIOMODEM_OPERATING_MODE_TX,
    /** Number of enumeration elements. No new element shall be added after this. */
    PHSCA_RADIOMODEM_OPERATING_MODE_COUNT
} phscaRadioModem_OperatingMode_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaRadioModem_OperatingMode_t) == 1u, "sizeof(phscaRadioModem_OperatingMode_t) must be exactly 1 byte.");

/**
 * The radio states
 */
typedef enum phscaRadioModem_RadioState_e
{
    /** The radio state where all modules are disabled. */
    PHSCA_RADIOMODEM_RADIO_STATE_CONFIGURED,
    /** The radio state where all common blocks are enabled. */
    PHSCA_RADIOMODEM_RADIO_STATE_IDLE,
    /** The radio state where all Rx related blocks are enabled. Rx is not turned on. */
    PHSCA_RADIOMODEM_RADIO_STATE_RX_INITIALIZED,
    /** The radio state where all Tx related blocks are enabled. Tx is not turned on. */
    PHSCA_RADIOMODEM_RADIO_STATE_TX_INITIALIZED,
    /** The radio state where Rx is enabled and turned on for receiving. */
    PHSCA_RADIOMODEM_RADIO_STATE_RX_ACTIVE,
    /** The radio state where Rx is enabled and turned on for rx streaming. */
    PHSCA_RADIOMODEM_RADIO_STATE_RX_ACTIVE_STREAMING,
    /** Number of enumeration elements. No new element shall be added after this. */
    PHSCA_RADIOMODEM_RADIO_STATE_COUNT
} phscaRadioModem_RadioState_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaRadioModem_RadioState_t) == 1u, "sizeof(phscaRadioModem_RadioState_t) must be exactly 1 byte.");

/**
 * The radio status states
 */
typedef enum phscaRadioModem_CurrentState_e
{
    /** The radio status where Rx is enabled and turned on for receiving. */
    PHSCA_RADIOMODEM_CURRENT_STATE_RX_ACTIVE,
    /** The radio status where Rx received sync and started receiving. */
    PHSCA_RADIOMODEM_CURRENT_STATE_RX_IN_PROGRESS,
    /** The radio status where Tx is enabled and transmitting. */
    PHSCA_RADIOMODEM_CURRENT_STATE_TX_ACTIVE,
    /** The radio status where all common blocks are enabled. */
    PHSCA_RADIOMODEM_CURRENT_STATE_IDLE,
    /** Number of enumeration elements. No new element shall be added after this. */
    PHSCA_RADIOMODEM_CURRENT_STATE_COUNT
} phscaRadioModem_CurrentState_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaRadioModem_CurrentState_t) == 1u, "sizeof(phscaRadioModem_CurrentState_t) must be exactly 1 byte.");

#endif /* PHSCA_RADIO_MODEM_TYPES_H_ */
