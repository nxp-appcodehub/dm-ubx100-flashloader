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

#ifndef PHSCARADIOMODEM_COMMON_H_

#define PHSCARADIOMODEM_COMMON_H_ 1

/* Included Files */

#include "phscaRadioModemTypes.h"
#include "phscaRadioModemNotification.h"

/* Macros definitions */

/** Processing time in microseconds of @ref phscaRadioModemCommon_GetNotification confirmation communication. */
#define PROCESSING_TIME_US_GET_NOTIFICATION_CONFIRM 472u

/** Processing time in microseconds of @ref phscaRadioModemCommon_TriggerTx request communication. */
#define PROCESSING_TIME_US_TRIGGER_TX_REQUEST       915u

/* Types definitions */

/**
 * @brief Callback function triggered by falling edge on GPIO input line IRQ_N - P0_26 (pin F10) on MCXN947 host board.
 */
typedef void (*phscaRadioModem_Callback_t)(void);

/**
 * Radio Modem Preamble definition.
 */
typedef struct __PACKED phscaRadioModem_Preamble_s
{
    /** Radio Modem operating mode - receiver mode (Rx) or transmission mode (Tx). */
    phscaRadioModem_OperatingMode_t mode;
    /** Encoded run-in bit pattern. */
    uint32_t runinBitPattern;
    /** Number of bits encoded in @ref phscaRadioModem_Preamble_t.runinBitPattern. */
    uint8_t runinBitPatternCount;
    /** Number of times @ref phscaRadioModem_Preamble_t.runinBitPattern is repeated. */
    uint16_t runinBitPatternRepetitions;
    /** Encoded sync bit pattern. */
    uint32_t syncBitPattern;
    /** Number of bits encoded in @ref phscaRadioModem_Preamble_t.syncBitPattern. */
    uint8_t syncBitPatternCount;
} phscaRadioModem_Preamble_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaRadioModem_Preamble_t) == 13u, "sizeof(phscaRadioModem_Preamble_t) must be exactly 13 bytes.");

/**
 * Radio Modem Postamble definition.
 */
typedef struct __PACKED phscaRadioModem_Postamble_s
{
    /** Encoded bit pattern. */
    uint32_t bitPattern;
    /** Number of bits encoded in @ref phscaRadioModem_Postamble_t.bitPattern. */
    uint8_t bitPatternCount;
    /** Number of times @ref phscaRadioModem_Postamble_t.bitPattern is repeated. */
    uint16_t bitPatternRepetitions;
} phscaRadioModem_Postamble_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaRadioModem_Postamble_t) == 7u, "sizeof(phscaRadioModem_Postamble_t) must be exactly 7 bytes.");

/**
 * Timestamp configuration option.
 */
typedef enum phscaRadioModem_TimestampOption_e
{
    /** Timestamp not used (timer not statarted). */
    TIMESTAMP_DISABLED     = 0x00,
    /**  Start internal timer at end of sync word. */
    TIMESTAMP_SYNC_WORD    = 0x01,
    /**  Start internal timer at the last bit of the frame. */
    TIMESTAMP_END_OF_FRAME = 0x02,
    /** Number of enumeration elements. To not be used as input parameter. No new element shall be added after this. */
    TIMESTAMP_COUNT        = 0x03
} phscaRadioModem_TimestampOption_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaRadioModem_TimestampOption_t) == 1u,
    "sizeof(phscaRadioModem_TimestampOption_t) must be exactly 1 byte.");

/**
 * Defines a power range
 */
typedef struct __PACKED phscaRadioModem_PowerLimits_s
{
    /** Minimum power level */
    int8_t minPowerLevel;
    /** Maximum power level */
    int8_t maxPowerLevel;
} phscaRadioModem_PowerLimits_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaRadioModem_PowerLimits_t) == 2u, "sizeof(phscaRadioModem_PowerLimits_t) must be exactly 2 byte.");

/**
 * Configuration options for block mode in Tx stream.
 */
typedef enum phscaRadioModem_TxStreamBlockModeOption_e
{
    /** Sending next block in Tx stream. */
    TX_STREAM_NEXT_BLOCK  = 0x00,
    /**  Sending fist block in Tx stream. */
    TX_STREAM_FIRST_BLOCK = 0x01,
    /** Number of enumeration elements. To not be used as input parameter. No new element shall be added after this. */
    TX_STREAM_COUNT       = 0x02
} phscaRadioModem_TxStreamBlockModeOption_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaRadioModem_TxStreamBlockModeOption_t) == 1u,
    "sizeof(phscaRadioModem_TxStreamBlockModeOption_t) must be exactly 1 byte.");

/* Data declarations */

/* Functions declarations */

/**
 * Initialize the Host Radio Modem Library and underlying hardware.
 *
 * Note:
 * - After the Host is reset, this function must be successfully called once before any other function. The following
 * function is an exception to this rule: @ref phscaRadioModemCommon_RegisterNotificationCallback.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_Init(void);

/**
 * Connect with the Radio Modem.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - After the Radio Modem is reset, this function must be called once before any other function call. The following
 * functions are an exception to this rule: @ref phscaRadioModemUtils_Reset function, if the reset mode is set to
 * #PHSCA_RADIOMODEM_RESET_HARD_PHYSICAL; @ref phscaRadioModemCommon_RegisterNotificationCallback function;
 * @ref phscaRadioModemUtils_GetVersion function.
 * - Internally a software version check is done by the Radio Modem. For a successful call the major version number (X)
 * from the Host must match the major version number of the Radio Modem. If the major version numbers are matching, in
 * addition, the minor version number (Y) is checked. The minor version number of the Host must be equal or smaller than
 * the minor version number of the Radio Modem. For details regarding the version numbers see
 * @ref phscaRadioModemUtils_GetVersion.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_LIMITED_CLOCK if Radio Modem runs with a
 * limited clock. Radio operations may not run properly. See @ref
 * phscaRadioModemUtils_GetBoardCfg to check if an external connected
 * clock component is enabled and use @ref
 * phscaRadioModemUtils_SetBoardCfg to enable it.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_Connect(void);

/**
 * Set symbol pattern and length for preamble used for Rx or Tx.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: One of the Radio stack modes must be set by calling the SetMode function.
 * - For TX operations, the settings of this function only take effect if @ref phscaRadioModemCommon_SetTxPayload is
 * called after this function, otherwise the default SetMode pre-amble settings are used.
 * - It is a callers responsibility to set the protocol-compliant preamble. Although Radio Modem can transmit arbitrary
 * non-protocol-compliant preambles, Radio Modem can only receive protocol-compliant preambles.
 * - Please consult the user manual for any preamble parameter limitations.
 *
 * @param[in] pPreamble Preamble bit pattern definition.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if @p pPreamble is invalid.
 * - #PHSCA_RADIOMODEM_STATUS_MODE_NOT_SELECTED if a specific Radio mode was not set previously.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_SetPreamble(phscaRadioModem_Preamble_t const *const pPreamble);

/**
 * Set symbol pattern and length for postamble used for Rx and Tx.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: One of the Radio stack modes must be set by calling the SetMode function.
 * - For TX operations, the settings of this function only take effect if @ref phscaRadioModemCommon_SetTxPayload is
 * called after this function, otherwise the default SetMode post-amble settings are used.
 * - Please consult the user manual for any postamble parameter limitations.
 *
 * @param[in] pPostamble Postamble bit pattern definition.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if @p pPostamble is invalid.
 * - #PHSCA_RADIOMODEM_STATUS_MODE_NOT_SELECTED if a specific Radio mode was not set previously.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_SetPostamble(phscaRadioModem_Postamble_t const *const pPostamble);

/**
 * Sets the number of pre- and postamble symbols used for ramping.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: One of the Radio stack modes must be set by calling the SetMode function.
 * - Please consult the user manual for any preambleSymbols or postambleSymbols parameter limitations.
 *
 * @param[in] preambleSymbols The number of symbols used for ramp-up of the preamble.
 * @param[in] postambleSymbols The number of symbols used for ramp-down of the postamble.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER
 * -- if @p preambleSymbols or @p postambleSymbols is greater than the maximum system defined value.
 * -- if @p preambleSymbols is greater than the number of defined preamble symbols. The number of preamble symbols is
 * according to the standard when using a SetMode function or set to a user defined value when calling
 * @ref phscaRadioModemCommon_SetPreamble.
 * -- if @p postambleSymbols is greater than the number of defined postamble symbols. The number of postamble symbols is
 * according to the standard when using a SetMode function or set to a user defined value when calling
 * @ref phscaRadioModemCommon_SetPostamble.
 * - #PHSCA_RADIOMODEM_STATUS_MODE_NOT_SELECTED if a specific Radio mode was not set previously.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_SetPreAndPostambleRampingSymbols(
    uint8_t const preambleSymbols, uint8_t const postambleSymbols);

/**
 * Sets the receive (Rx) channel center radio frequency.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: One of the Radio stack modes must be set by calling the SetMode function.
 * - It is allowed to call this function while radio operation is ongoing. New frequency will be used for the next RX
 * operation.
 *
 * @param[in] frequency The receive frequency [in Hz]. The minimum frequency value is 860'000'000 Hz and the maximum
 * is 930'000'000 Hz.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if @p frequency is out of range.
 * - #PHSCA_RADIOMODEM_STATUS_MODE_NOT_SELECTED if a specific Radio mode was not set previously.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_SetRxFrequency(uint32_t const frequency);

/**
 * Sets the transmit (Tx) channel center radio frequency.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: One of the Radio stack modes must be set by calling the SetMode function.
 * - It is allowed to call this function while radio operation is ongoing. New frequency will be used for the next TX
 * operation.
 *
 * @param[in] frequency The transmit frequency [in Hz]. The minimum frequency value is 860'000'000 Hz and the maximum
 * is 930'000'000 Hz.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if @p frequency is out of range.
 * - #PHSCA_RADIOMODEM_STATUS_MODE_NOT_SELECTED if a specific Radio mode was not set previously.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_SetTxFrequency(uint32_t const frequency);

/**
 * Start receive (Rx) on previously set receive frequency.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: One of the Radio stack modes must be set by calling the SetMode function.
 * - During the execution of the command it is possible to stop it by executing the @ref phscaRadioModemCommon_Abort or
 * the @ref phscaRadioModemUtils_Reset function. Running any other command will return a
 * #PHSCA_RADIOMODEM_STATUS_BUSY status code.
 *
 * @param[in] timeout Time, specified in microseconds (us), after which the receiving will stop if no valid data was
 * received. A value of 0 means there is no timeout and that receiving is infinite. This represents the time until when
 * the sync must be detected. If the sync is detected, timeout is cancelled and the complete frame is received.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_MODE_NOT_SELECTED if a specific Radio mode was not set previously.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_TriggerRx(uint32_t const timeout);

/**
 * Starts reception (Rx) on previously set Rx frequency. The reception is implemented through streaming -
 * receiving data in multiple blocks of maximum 128 bytes.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: One of the Radio stack modes must be set by calling the SetMode function.
 * - During the execution of the command it is possible to stop it by executing the @ref phscaRadioModemCommon_Abort or
 * the @ref phscaRadioModemUtils_Reset function. Running any other command will return a
 * #PHSCA_RADIOMODEM_STATUS_BUSY status code.
 *
 * @param[in] timeout Time, specified in microseconds (us), after which the receiving will stop if no valid data was
 * received. A value of 0 means there is no timeout and that receiving is infinite. This represents the time until when
 * the sync must be detected. If the sync is detected, timeout is cancelled and the complete frame is received.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_MODE_NOT_SELECTED if a specific Radio mode was not set previously.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_TriggerRxStream(uint32_t const timeout);

/**
 * Start transmission on previously set Tx frequency.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: One of the Radio stack modes must be set by calling the SetMode function.
 * - It is possible to send a TX with no payload present (by not calling the @ref phscaRadioModemCommon_SetTxPayload).
 * The result on the RX side would be a successfully received frame with only the preamble and postamble (if any)
 * present and no payload.
 * - During the execution of the command it is possible to stop it by executing the @ref phscaRadioModemCommon_Abort or
 * the @ref phscaRadioModemUtils_Reset function. Running any other command will return a
 * #PHSCA_RADIOMODEM_STATUS_BUSY status code.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_MODE_NOT_SELECTED if a specific Radio mode was not set previously.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_TriggerTx(void);

/**
 * Starts transmission on previously set Tx frequency. Once the transmission is finished, the reception will be
 * triggered.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: One of the Radio stack modes must be set by calling the SetMode function.
 *
 * @param[in] timeout Time, specified in microseconds (us), after which the receiving will stop if no valid data was
 * received. Note: setting the value to 0 means there is no timeout and that receiving is indefinite.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_MODE_NOT_SELECTED if a specific Radio mode was not set previously.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_TriggerTxRx(uint32_t const timeout);

/**
 * Starts transmission on previously set Tx frequency. Once the transmission is finished, the reception will be
 * triggered. It is possible to configure 4 options:
 *  - Tx stream and Rx stream
 *  setTxPayloadStream(FIRST_BLOCK) ->
 *  triggerTxRxStream(true) ->
 *  setTxPayloadStream(NEXT_BLOCK) ->
 *  ... (until the last block) ->
 *  setTxPayloadStream(NEXT_BLOCK) ->
 *  getNotification (stream) ->
 *  ... (until the last block) ->
 *  getNotification(last)
 *
 *  - Tx without stream and Rx stream
 *  setTxPayload() ->
 *  triggerTxRxStream(true) ->
 *  getNotification(stream) ->
 *  ... (until the last block) ->
 *  getNotification(last)
 *
 *  - Tx stream and Rx without stream
 *  setTxPayloadStream(FIRST_BLOCK) ->
 *  triggerTxRxStream(false) ->
 *  setTxPayloadStream(NEXT_BLOCK) ->
 *  ... (until the last block) ->
 *  setTxPayloadStream(NEXT_BLOCK) ->
 *  getNotification() ->
 *  getRxPayload()
 *
 *  - Tx without stream and Rx without stream
 *  setTxPayload() ->
 *  triggerTxRxStream(false) ->
 *  getNotification() ->
 *  getRxPayload()
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: One of the Radio stack modes must be set by calling the SetMode function.
 *
 * @param[in] timeout Time, specified in microseconds (us), after which the receiving will stop if no valid data was
 * received. Note: setting the value to 0 means there is no timeout and that receiving is indefinite.
 * @param[in] enableRxStream Specifies if Rx stream is enabled (true) or not (false).
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_MODE_NOT_SELECTED if a specific Radio mode was not set previously.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_TriggerTxRxStream(uint32_t const timeout, bool enableRxStream);

/**
 * Return the last received PHY payload data.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - The last seen RSSI can be retrieved by calling the @ref phscaRadioModemCommon_GetNotification function.
 *
 * @param[out] pPayload Pointer to payload buffer.
 * @param[in,out] pLength Pointer to @p pPayload length:
 * - at entry, contains size of @p pPayload buffer in bytes. The minimum payload length is 1.
 * - at return, updated with number of actually received bytes in @p pPayload. The maximum received bytes are 1366 for
 * WMBUS-T-Other and 2049 for all other modes.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER
 * -- if @p pPayload is a null pointer,
 * -- if @p pLength is a null pointer,
 * -- if value of @p pLength is invalid (value was set to 0 or buffer smaller than received amount of bytes over radio).
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_GetRxPayload(uint8_t *const pPayload, uint32_t *const pLength);

/**
 * Set PHY payload and prepare for transmission.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: One of the Radio stack modes must be set by calling the SetMode function.
 *
 * @param[in] pPayload Pointer to payload buffer to be transmitted.
 * @param[in] length Size of @p pPayload buffer in bytes. The minimum payload length is 1 and maximum are 1366 bytes for
 * WMBUS-T-Meter and 2049 bytes for all other modes.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_MODE_NOT_SELECTED if a specific Radio mode was not set previously.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER
 * -- if @p pPayload is a null pointer,
 * -- if value of @p length is invalid.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_SetTxPayload(uint8_t const *const pPayload, uint32_t const length);

/**
 * Set PHY payload and start the transmission in blocks of 128 bytes when the first package has been transmitted to
 * UBX100.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: One of the Radio stack modes must be set by calling the SetMode function.
 *
 * @param[in] pPayload Pointer to payload buffer to be transmitted.
 * @param[in] length Size of @p pPayload buffer in bytes. For the first block (the @p mode is set to
 * #TX_STREAM_FIRST_BLOCK) it's the length of the complete frame. The minimum payload is 1 and maximum 2049 bytes for
 * all modes (except for WMBUS T-mode, where the maximum payload size is 1366). The maximum payload size for the next
 * block (the @p mode is set to #TX_STREAM_NEXT_BLOCK) is 128 bytes. If the overall size of the payload is bigger then
 * the maximum block size of 128 then the first block of @p pPayload needs to be exactly 128 bytes in size while the
 * @p length parameter is indicating the size of the full payload to be transmitted over the course of the session.
 * @param[in] mode Indicates if first block is being transmitted or some other block of payload.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_MODE_NOT_SELECTED if a specific Radio mode was not set previously.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER
 * -- if @p pPayload is a null pointer,
 * -- if value of @p length is invalid,
 * -- if value of @p mode is invalid.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_SetTxPayloadStream(
    uint8_t const *const pPayload, uint32_t const length, phscaRadioModem_TxStreamBlockModeOption_t const mode);

/**
 * Set level of transmission signal strength (power level).
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 *
 * @param[in] powerSteps The requested power level steps in range from 0 to 255. See
 * @ref phscaRadioModemCommon_GetTxPowerLimits to get the power limit range of the device. The value for the
 * @p powerSteps parameter have to be calculated: (desiredPower - (minPowerOfDevice)) / powerStepSize; where
 * powerStepSize is: (maxPowerOfDevice - (minPowerOfDevice)) / 256.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_SetTxPower(uint8_t const powerSteps);

/**
 * Returns the defined limits for the Tx operation.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 *
 * @param[out] pPowerLimits Returns pointer to the defined power limits.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if value of @p pPowerLimits is NULL.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_GetTxPowerLimits(phscaRadioModem_PowerLimits_t *const pPowerLimits);

/**
 * Sets the Tx power limits for the device. The limits are stored in non-volotile (NV) memory.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 *
 * @param[in] pPowerLimits The power limits to set.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if value of @p pPowerLimits is NULL.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_SetTxPowerLimits(
    phscaRadioModem_PowerLimits_t const *const pPowerLimits);

/**
 * Set the time-stamp option for the timer which is started when calling @ref phscaRadioModemCommon_TriggerRx.
 * The internal timer calculates the time between the desired start point and just before the return of the
 * @ref phscaRadioModemCommon_GetNotification function from Radio Modem to the Host. This timer value is returned as
 * part of the phscaRadioModemNotification_t in the triggerRxTimestamp parameter when the receive is successful
 * (phscaRadioModemNotificationRxDone_t). For processing the remaining time between the
 * @ref phscaRadioModemCommon_GetNotification and start of @ref phscaRadioModemCommon_TriggerTx the following two
 * additional macros are available, #PROCESSING_TIME_US_GET_NOTIFICATION_CONFIRM and
 * #PROCESSING_TIME_US_TRIGGER_TX_REQUEST.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - When calling any of the SetMode functions the timestamp option is set to the default disabled state. The returned
 * value of the triggerRxTimestamp parameter (see above description) will always be 0 in the disabled state.
 *
 * @param[in] timestampOption Timestamp option for when to start the timer or to disable it. Possible timestamping
 * options are:
 * - #TIMESTAMP_DISABLED if timestamp not used.
 * - #TIMESTAMP_SYNC_WORD to start internal timer at end of sync word (FSYNC event).
 * - #TIMESTAMP_END_OF_FRAME to start internal timer at the last bit of the frame.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if value of @p timestampOption has an invalid value.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem was not be established.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_SetTriggerRxTimestamp(
    phscaRadioModem_TimestampOption_t const timestampOption);

/**
 * Get Notification Status information about Radio Modem state and flags. It's possible to have two
 * notifications in buffer. Consecutive calls of this function will return notifications in order which
 * notifications were happening.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 *
 * @param[out] pNotification Return pointer to data for the Notification Status information.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if @p pNotification is a null pointer.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_GetNotification(phscaRadioModemNotification_t *const pNotification);

/**
 * Register user function to be called when the Radio Modem sets IRQ_N line low, indicating request for communication.
 * The callback can also be unregistered by calling this function with a NULL parameter.
 *
 * It can be only one of following reasons:
 * - TriggerRx complete,
 * - TriggerRx timeout,
 * - TriggerTx complete,
 * - TriggerTx timeout,
 * - HW related malfunction.
 *
 * After the registered callback has been executed, the user application shall call
 * @ref phscaRadioModemCommon_GetNotification to obtain detailed information about the reasons for notification.
 *
 * @param[in] callback Function pointer to be registered. Provide NULL value to unregister.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_RegisterNotificationCallback(phscaRadioModem_Callback_t callback);

/**
 * Starts continuous wave on a previously set central frequency. This is an infinite running command.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: One of the Radio stack modes must be set by calling the SetMode function.
 * - During the execution of the command it is possible to stop it by executing the @ref phscaRadioModemCommon_Abort or
 * the @ref phscaRadioModemUtils_Reset function. Running any other command will return a
 * #PHSCA_RADIOMODEM_STATUS_BUSY status code.
 * - Tx-power setting of a previous call to @ref phscaRadioModemCommon_SetTxPower will be preserved. By default the
 * maximum tx-power (255) will be used.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_MODE_NOT_SELECTED if a specific Radio mode was not set previously.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_StartContinuousWave(void);

/**
 * Abort earlier started @ref phscaRadioModemCommon_TriggerRx or @ref phscaRadioModemCommon_TriggerTx operations.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_Abort(void);

/**
 * Defines the radio transition to which the radio modem shall switch
 * to after a radio operation has been completed or aborted (Rx or Tx).
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: One of the Radio stack modes must be set by calling the SetMode function.
 * - To unconfigure this feature, second parameter into the function must be
 *  PHSCA_RADIOMODEM_RADIO_STATE_CONFIGURED.
 *
 * @param[in] radioMode the radio mode for which the transition shall
 * be performed if either the radio operation has been completed or
 * aborted.
 * @param[in] transitionState The state to transition after the radio
 * operation has been done or aborted.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if value of @p
 * radioMode or @p transitionState has an invalid value.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_MODE_NOT_SELECTED if a specific Radio mode was not set previously.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_IMPLEMENTED in case a mode is not implemented
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_ConfigureRadioTransition(
    phscaRadioModem_OperatingMode_t const radioMode, phscaRadioModem_RadioState_t const transitionState);

/**
 * Gets the radio status.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: One of the Radio stack modes must be set by calling the SetMode function.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if value of @p
 * radioMode or @p transitionState has an invalid value.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemCommon_GetRadioState(phscaRadioModem_CurrentState_t *const pRadioStatus);

#endif /* PHSCARADIOMODEM_COMMON_H_ */
