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

#ifndef PHSCAFSCI_H_

#define PHSCAFSCI_H_ 1

/**
 * This file contains all FSCI related functions.
 */

/* Included Files */
#include <stdint.h>
#include "phscaRadioModemTypes.h"

/* Macros definitions */

/** Size of status code returned by Radio Modem */
#define PHSCA_FSCI_STATUSCODE_SIZE   4u

/** Size */
#define PHSCA_FSCI_LENGTH_FIELD_SIZE 4u

/** FSCI frame max payload size definition. */
#define PHSCA_FSCI_MAX_PAYLOAD_LEN \
    (PHSCA_HRMI_BUFFER_MAX_LEN + PHSCA_FSCI_STATUSCODE_SIZE + PHSCA_FSCI_LENGTH_FIELD_SIZE)

/** FSCI frame checksum length. */
#define PHSCA_FSCI_CHECKSUM_LEN              1u

/* FSCI frame payload and checksum length. */
#define PHSCA_FSCI_PAYLOAD_WITH_CHECKSUM_LEN (PHSCA_FSCI_MAX_PAYLOAD_LEN + PHSCA_FSCI_CHECKSUM_LEN)

/* Types definitions */

/** FSCI module return codes. */
typedef enum phscaFsci_Status_e
{
    /** Status Success */
    PHSCA_FSCI_STATUS_SUCCESS           = PHSCA_RADIOMODEM_STATUS_SUCCESS,
    /** Timeout Error */
    PHSCA_FSCI_STATUS_TIMEOUT           = PHSCA_RADIOMODEM_STATUS_TIMEOUT,
    /** Invalid Parameter Error. */
    PHSCA_FSCI_STATUS_INVALID_PARAMETER = PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER,
    /** Not Initialized Error */
    PHSCA_FSCI_STATUS_NOT_INITIALIZED   = PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED,
    /** General System Error */
    PHSCA_FSCI_STATUS_ERROR             = PHSCA_RADIOMODEM_STATUS_ERROR,
    /** Protocol Error */
    PHSCA_FSCI_STATUS_PROTOCOL_ERROR    = 33u,
    /** This value is intended to keep the 32 bit size of the enum. Shall never be changed. */
    PHSCA_FSCI_STATUS_RESERVED          = PHSCA_RADIOMODEM_STATUS_RESERVED,
} phscaFsci_Status_t;

/** FSCI module buffer info structure definition. */
typedef struct __PACKED phscaFsci_BufferInfo_s
{
    /** Pointer to the FSCI buffer start address. */
    uint8_t *bufferAddress;
    /** Size of bufferAddress in bytes. */
    uint32_t bufferSize;
} phscaFsci_BufferInfo_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaFsci_BufferInfo_t) == (4u + 4u), "sizeof(phscaFsci_BufferInfo_t) must be exactly 8 bytes");

/**
 * @brief Callback function triggered by falling edge on GPIO input line IRQ_N - P0_26 (pin F10) on MCXN947 host board.
 */
typedef void (*phscaFsci_Callback_t)(void);

/* Data declarations */

/* Functions declarations */

/**
 * @brief Initialize FSCI module.
 *
 * @return #PHSCA_FSCI_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_FSCI_STATUS_ERROR if initialization fails.
 */
phscaFsci_Status_t phscaFsci_Init(void);

/**
 * Resets the full FSCI buffer to value 0x00u.
 */
void phscaFsci_ResetBuffer(void);

/**
 * Gets FSCI buffer info.
 *
 * @return pointer to FSCI buffer info structure.
 */
phscaFsci_BufferInfo_t *const phscaFsci_GetBufferInfo(void);

/**
 * Return number of application specific bytes available in buffer returned by @ref phscaFsci_GetBufferInfo.
 * @return number of application specific data bytes available.
 */
uint32_t phscaFsci_GetApplicationDataLength(void);

/**
 * Assemble the FSCI frame.
 *
 * @param[in] opcodeGroup Operation Group Code: operational code for
 * functions belonging to the same group.
 * @param[in] messageType Specifies the exact function (message type) that
 * is contained in the packet.
 * @param[in] length Payload length in bytes. Maximum value is #PHSCA_FSCI_MAX_PAYLOAD_LEN.
 *
 * @return #PHSCA_FSCI_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_FSCI_STATUS_INVALID_PARAMETER if @p length is bigger than the maximum allowed value as defined in
 * #PHSCA_FSCI_MAX_PAYLOAD_LEN.
 *
 * @note Call @ref phscaFsci_GetBufferInfo() before to get the buffer info (which includes
 * the payload buffer stat index pointer and the size of the payload buffer). Copy data to the payload buffer which will
 * be part of the FSCI frame.
 */
phscaFsci_Status_t phscaFsci_AssembleFrame(uint8_t const opcodeGroup, uint8_t const messageType, uint16_t const length);

/**
 * Send/Receive the FSCI frame.
 *
 * @return #PHSCA_FSCI_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_FSCI_STATUS_NOT_INITIALIZED if FSCI is not initialized.\n
 * #PHSCA_FSCI_STATUS_TIMEOUT if time to receive data expired.\n
 * #PHSCA_FSCI_STATUS_PROTOCOL_ERROR if received frame is invalid.\n
 * #PHSCA_FSCI_STATUS_ERROR in case of internal failure.
 */
phscaFsci_Status_t phscaFsci_TransceiveFrame(void);

/**
 * Register and enable callback.
 *
 * @return #PHSCA_FSCI_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_FSCI_STATUS_INVALID_PARAMETER if @p callback is null.\n
 * #PHSCA_FSCI_STATUS_ERROR in case of internal failure.
 */
phscaFsci_Status_t phscaFsci_RegisterCallback(phscaFsci_Callback_t callback);

#endif /* PHSCAFSCI_H_ */
