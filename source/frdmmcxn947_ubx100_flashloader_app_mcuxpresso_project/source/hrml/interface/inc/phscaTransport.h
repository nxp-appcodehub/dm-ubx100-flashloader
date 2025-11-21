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

#ifndef PHSCATRANSPORT_H_

#define PHSCATRANSPORT_H_ 1

/**
 * This file contains all Transport module related functions.
 */

/* Included Files */
#include "phscaRadioModemTypes.h"

/* Macros definitions */

/* Types definitions */

/** Transport module return codes. */
typedef enum phscaTransport_Status_e
{
    /** Status Success */
    PHSCA_TRANSPORT_STATUS_SUCCESS           = PHSCA_RADIOMODEM_STATUS_SUCCESS,
    /** Timeout Error */
    PHSCA_TRANSPORT_STATUS_TIMEOUT           = PHSCA_RADIOMODEM_STATUS_TIMEOUT,
    /** Invalid Parameter Error */
    PHSCA_TRANSPORT_STATUS_INVALID_PARAMETER = PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER,
    /** Not Initialized Error */
    PHSCA_TRANSPORT_STATUS_NOT_INITIALIZED   = PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED,
    /** General System Error */
    PHSCA_TRANSPORT_STATUS_ERROR             = PHSCA_RADIOMODEM_STATUS_ERROR,
    /** This value is intended to keep the 32 bit size of the enum. Shall never be changed. */
    PHSCA_TRANSPORT_STATUS_RESERVED          = PHSCA_RADIOMODEM_STATUS_RESERVED
} phscaTransport_Status_t;

/* Data declarations */

/* Functions declarations */

/**
 * Function is used to initialize Transport module.
 *
 * @return #PHSCA_TRANSPORT_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_TRANSPORT_STATUS_ERROR if initialization fails.
 */
phscaTransport_Status_t phscaTransport_Init(void);

/**
 * Function is used to select interface for communication.
 *
 * @param[in] timeout - Timeout value in microseconds.
 *
 * @return #PHSCA_TRANSPORT_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_TRANSPORT_STATUS_INVALID_PARAMETER if @p timeout is 0u.\n
 * #PHSCA_TRANSPORT_STATUS_TIMEOUT if timeout to select interface expired.\n
 */
phscaTransport_Status_t phscaTransport_SelectInterface(uint32_t const timeout);

/**
 * Function is used to deselect interface for communication.
 *
 * @param[in] timeout - Timeout value in microseconds.
 *
 * @return #PHSCA_TRANSPORT_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_TRANSPORT_STATUS_INVALID_PARAMETER if @p timeout is 0u.\n
 * #PHSCA_TRANSPORT_STATUS_TIMEOUT if timeout to deselect interface expired.\n
 */
phscaTransport_Status_t phscaTransport_DeSelectInterface(uint32_t const timeout);

/**
 * Function is used to send data.
 *
 * @param[in] buffer - Buffer which contains data to be send.
 * @param[in] bufferSize - Size of data to be send.
 *
 * @return #PHSCA_TRANSPORT_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_TRANSPORT_STATUS_INVALID_PARAMETER if @p buffer is NULL or @p timeout is 0u.\n
 * #PHSCA_TRANSPORT_STATUS_ERROR if call fails.
 */
phscaTransport_Status_t phscaTransport_Send(uint8_t const *const buffer, uint32_t const bufferSize);

/**
 * Function is used to block execution and wait for
 * reply for @p timeout number of microseconds.
 *
 * @param[in] timeout - Timeout value in microseconds.
 *
 * @return #PHSCA_TRANSPORT_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_TRANSPORT_STATUS_INVALID_PARAMETER if @p timeout is 0u.\n
 * #PHSCA_TRANSPORT_STATUS_ERROR if call fails.\n
 * #PHSCA_TRANSPORT_STATUS_TIMEOUT if time to reply expires.
 */
phscaTransport_Status_t phscaTransport_WaitForConfirmation(uint32_t const timeout);

/**
 * Function is used to disable interrupt detection.
 *
 * @return #PHSCA_TRANSPORT_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_TRANSPORT_STATUS_ERROR if call fails.\n
 */
phscaTransport_Status_t phscaTransport_DisableInterrupt(void);

/**
 * Function is used to receive data.
 *
 * @param[in] buffer - Buffer to place received data.
 * @param[in] bufferSize - Size of data to be received.
 *
 * @return #PHSCA_TRANSPORT_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_TRANSPORT_STATUS_INVALID_PARAMETER if @p buffer is NULL or @p timeout is 0u.\n
 * #PHSCA_TRANSPORT_STATUS_ERROR if call fails.
 */
phscaTransport_Status_t phscaTransport_Receive(uint8_t *const buffer, uint32_t const bufferSize);

/**
 * Function is used to reset Radio Modem device via GPIO RST line.
 *
 * @param[in] resetDurationUs Time in microseconds (us) to keep RST GPIO line low.
 *
 * @return #PHSCA_TRANSPORT_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_TRANSPORT_STATUS_NOT_INITIALIZED if GPIO or Timer peripherals were not initialized. \n
 * #PHSCA_TRANSPORT_STATUS_ERROR if call fails.
 */
phscaTransport_Status_t phscaTransport_ResetDevice(uint32_t resetDurationUs);

/**
 * Function is used to activate flash loader recovery sequence.
 *
 * @return #PHSCA_TRANSPORT_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_TRANSPORT_STATUS_ERROR if flash loader recovery sequence is not executed successfully..
 */
phscaTransport_Status_t phscaTransport_ActivateFlashLoaderRecovery(void);

#endif /* PHSCATRANSPORT_H_ */
