/*
 * Copyright 2023-2025 NXP
 *
 * NXP Proprietary. This software is owned or controlled by NXP and may only
 * be used strictly in accordance with the applicable license terms. By
 * expressly accepting such terms or by downloading, installing, activating
 * and/or otherwise using the software, you are agreeing that you have read,
 * and that you agree to comply with and are bound by, such license terms.  If
 * you do not agree to be bound by the applicable license terms, then you may
 * not retain, install, activate or otherwise use the software.
 */

#ifndef PHSCARADIOMODEM_TEST_H_

#define PHSCARADIOMODEM_TEST_H_ 1

/* Included Files */

#include "phscaRadioModemTypes.h"

/* Macros definitions */

/* Types definitions */

/* Data declarations */

/* Functions declarations */

/**
 * Transmitting to the UBX100 an arbitrary payload and receiving the inverted payload.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - An empty payload can be sent by providing the pPayload buffer or setting it to NULL and setting the length to 0.
 *
 * @param[in] inBuff Pointer to payload buffer to be sent.
 * @param[out] outBuff Pointer to received payload buffer.
 * @param[in] buffLen length of @p inBuff and @p outBuff. Contains size of @p inBuff and @p outBuff buffer in bytes. The
 * minimum payload length is 0 and maximum is 2048 bytes.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER
 * -- if value of @p buffLen is invalid,
 * -- if either @p inBuff or @p outBuff are NULL when @p buffLen is greater than zero.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemTest_LoopBack(
    uint8_t const *const inBuff, uint8_t *const outBuff, uint32_t const buffLen);

/**
 * Initiate Offset frequency measurement unit on UBX100 side. This is an infinite running command.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Prerequisite for the OFMU calculations is to have RX enabled, i.e. @ref phscaRadioModemCommon_TriggerRx executed
 * prior to this function.
 * - During the execution of the command it is possible to stop it by executing the @ref phscaRadioModemCommon_Abort or
 * the @ref phscaRadioModemUtils_Reset function. Running any other command will return a
 * #PHSCA_RADIOMODEM_STATUS_BUSY status code.
 * - For limitations of the input parameters please consult the user manual.
 *
 * @param[out] offset - The returned calculated offset frequency (in Hertz [Hz]).
 * @param[in] alpha - Averaging parameter.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER
 * -- if value of @p offset is invalid,
 * -- if value of @p alpha is invalid.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_OPERATION if the device is not in active RX state.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemTest_Ofmu(int32_t *const offset, uint32_t const alpha);

/**
 * Trigger the continuous transmission of finite frames containing pseudo-random payload of length payloadSize on the
 * UBX100. Frames are transmitted continuously, one after another, with a small (<1ms) gap between them. Each frame is a
 * complete frame containing preamble, sync word and postamble as defined by set protocol and mode. Continuos frame
 * transmission stops when aborted using phscaRadioModemCommon_Abort().
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: One of the Radio stack modes must be set by calling the SetMode function.
 *
 * @param[in] seed  The seed value of the PN9 pseudo-random number generator to be used for payload data generation. The
 * value must be non-zero.
 * @param[in] payloadSize  Number of bytes to send in the Tx payload. The minimum payload size is 1 and maximum is 2048
 * bytes.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER
 * -- if value of @p seed is invalid,
 * -- if value of @p payloadSize is invalid.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_MODE_NOT_SELECTED if a specific Radio mode was not set previously.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemTest_TriggerContinuousPseudoRandomTx(
    uint16_t const seed, uint16_t const payloadSize);

/**
 * The command starts an infinite loop in the Radio Modem. The main purpose of the function is to measure
 * current-consumption while the CPU is in active state.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - During the execution of the command it is possible to stop it by executing the @ref phscaRadioModemUtils_Reset
 * function with the option #PHSCA_RADIOMODEM_RESET_HARD_PHYSICAL. Running any other command will return a
 * #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT status code.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemTest_StartBusyOperation(void);

/**
 * Starts the continuous pseudo random transmission of infinite frame on the UBX100. Transmitted frame contains
 * the preamble and sync word as set by protocol and mode, followed by pseudo-random payload of infinite length
 * generated by PN9 generator. Transmission can only be terminated by calling phscaRadioModemCommon_Abort().
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: One of the Radio stack modes must by set by calling the SetMode function.
 *
 * @param[in] seed  The seed value of the PN9 pseudo-random number generator to be used for payload data generation. The
 * value must be non-zero.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER
 * -- if value of @p seed is invalid,
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_MODE_NOT_SELECTED if a specific Radio mode was not set previously.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemTest_StartPseudoRandomModulatedData(uint16_t const seed);

#endif /* PHSCARADIOMODEM_TEST_H_ */
