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

/**
 * @brief This file contains Radio Modem Common function implementation.
 */

/* Included Files */
#include <limits.h>
#include "phscaUtilsParseStatusCode.h"
#include "phscaUtilsMapErrorCode.h"

#include "phscaRadioModemCommon.h"

#include "phscaFsci.h"
#include "phscaUtilsSafeMem.h"
#include "phscaUtilsHostSoftwareVersion.h"
#include "phscaRadioModemNotification.h"
#include "phscaRadioModemWmbus.h"
#include "phscaRadioModemWisun.h"

/* Macros definitions */

#ifdef STATIC
    #undef STATIC
#endif

#ifdef UNIT_TEST
    #define STATIC
#else
    #define STATIC static
#endif

/** Operation Group Code for Common functions group. */
#define PHSCA_HRMI_COMMON_OPCODE                                 0xD0u

/** Message type request for Connect function. */
#define PHSCA_HRMI_CONNECT_REQUEST                               0x01u
/** Message type request for SetPreamble function. */
#define PHSCA_HRMI_SETPREABMLE_REQUEST                           0x02u
/** Message type request for SetPostamble function. */
#define PHSCA_HRMI_SETPOSTABMLE_REQUEST                          0x03u
/** Message type request for SetPreAndPostambleRampingSymbols function. */
#define PHSCA_HRMI_SETRAMPINGSYMBOLS_REQUEST                     0x04u
/** Message type request for SetRxFrequency function. */
#define PHSCA_HRMI_SETRXFREQUENCY_REQUEST                        0x05u
/** Message type request for SetRxFrequency function. */
#define PHSCA_HRMI_SETTXFREQUENCY_REQUEST                        0x06u
/** Message type request for TriggerRx function. */
#define PHSCA_HRMI_TRIGGERRX_REQUEST                             0x07u
/** Message type request for TriggerRxStream function. */
#define PHSCA_HRMI_TRIGGERRXSTREAM_REQUEST                       0x08u
/** Message type request for TriggerRx function. */
#define PHSCA_HRMI_TRIGGERTX_REQUEST                             0x09u
/** Message type request for TriggerTxRx function. */
#define PHSCA_HRMI_TRIGGERTXRX_REQUEST                           0x0Au
/** Message type request for TriggerTxRxStream function. */
#define PHSCA_HRMI_TRIGGERTXRX_STREAM_REQUEST                    0x0Bu
/** Message type request for GetRxPayload function. */
#define PHSCA_HRMI_GETRXPAYLOAD_REQUEST                          0x0Cu
/** Message type request for SetTxPayload function. */
#define PHSCA_HRMI_SETTXPAYLOAD_REQUEST                          0x0Du
/** Message type request for SetTxPayloadStream function. */
#define PHSCA_HRMI_SETTXPAYLOADSTREAM_REQUEST                    0x0Eu
/** Message type request for SetTxPower function. */
#define PHSCA_HRMI_SETTXPOWER_REQUEST                            0x0Fu
/** Message type request for GetTxPowerLimits function. */
#define PHSCA_HRMI_GETTXPOWERLIMITS_REQUEST                      0x10u
/** Message type request for SetTxPowerLimits function. */
#define PHSCA_HRMI_SETTXPOWERLIMITS_REQUEST                      0x11u
/** Message type request for SetTriggerRxTimestamp function. */
#define PHSCA_HRMI_SETTRIGGERRXTIMESTAMP_REQUEST                 0x12u
/** Message type request for GetNotification function. */
#define PHSCA_HRMI_GETNOTIFICATION_REQUEST                       0x13u
/** Message type request for StartContinuousWave function. */
#define PHSCA_HRMI_STARTCONTINUOUSWAVE_REQUEST                   0x14u
/** Message type request for Configure radio transition function. */
#define PHSCA_HRMI_CONFIGURERADIOTRANSITION_REQUEST              0x15u
/** Message type request for Abort function. */
#define PHSCA_HRMI_ABORT_REQUEST                                 0x16u
/** Message type request for GetRadioState function. */
#define PHSCA_HRMI_GETSTATE_REQUEST                              0x17u

/** Size of Requests for SetRxFrequency, SetTxFrequency and Continuous wave. */
#define PHSCA_HRMI_SETFREQUENCY_PAYLOAD_SIZE                     0x04u
/** Size of Requests for TriggerRx, TriggerTxRx and TriggerRxStream payload. */
#define PHSCA_HRMI_TRIGGERRX_PAYLOAD_SIZE                        0x04u
/** Size of Requests for SetTxPower payload. */
#define PHSCA_HRMI_SETTXPOWER_PAYLOAD_SIZE                       0x01u
/** Size of Requests for SetAutoAck payload. */
#define PHSCA_HRMI_SETAUTOACK_PAYLOAD_SIZE                       0x0Fu
/** Size of Requests for SetPreamble payload (13 bytes). */
#define PHSCA_HRMI_SETPREAMBLE_PAYLOAD_SIZE                      sizeof(phscaRadioModem_Preamble_t)
/** Size of Requests for SetPostamble payload (7 bytes). */
#define PHSCA_HRMI_SETPOSTAMBLE_PAYLOAD_SIZE                     sizeof(phscaRadioModem_Postamble_t)
/** Size of Requests for SetPreAndPostambleRampingSymbols payload. */
#define PHSCA_HRMI_SETRAMPINGSYMBOLS_PAYLOAD_SIZE                2u
/** Size of Requests for SetTxPowerLimits payload. */
#define PHSCA_HRMI_SETTXPOWERLIMITS_PAYLOAD_SIZE                 2u
/** Size of Confirm for GetTxPowerLimits payload. */
#define PHSCA_HRMI_GETTXPOWERLIMITS_CONFIRM_PAYLOAD_SIZE         6u
/** Size of request for SetTxRxStream payload */
#define PHSCA_HRMI_SETTXRXSTREAM_REQUEST_PAYLOAD_SIZE            5u
/** Size of Confirm for GetRadioState payload. */
#define PHSCA_HRMI_GETRADIOSTATE_CONFIRM_PAYLOAD_SIZE            5u

/** Size of Preamble/Postamble symbolCount parameter. */
#define PHSCA_HRMI_SET_PREAMBLE_POSTABMLE_SYMBOL_COUNT_PARAM_LEN 4u
/** Size of preambleSymbols parameter for SetPreAndPostambleRampingSymbols payload. */
#define PHSCA_HRMI_SETPREAMBLE_RAMPINGSYMBOLS_SIZE               0X01u
/** Size of postambleSymbols parameter for SetPreAndPostambleRampingSymbols payload. */
#define PHSCA_HRMI_SETPOSTAMBLE_RAMPINGSYMBOLS_SIZE              0X01u

/** Preamble/Postamble bit count max size in bits. */
#define PHSCA_HRMI_POSTAMBLE_BITCOUNT_MAX                        32u
/** Maximum value of pre and postamble ramping symbols. */
#define PHSCA_HRMI_RAMPING_SYMBOLS_MAX                           16u
/** TX Payload stream request next block chunk maximal length value */
#define PHSCA_HRMI_PAYLOAD_STREAM_CHUNK_LENGTH_MAX               128u

PHSCA_UTILS_ASSERT_STATIC(
    PHSCA_FSCI_MAX_PAYLOAD_LEN >= PHSCA_HRMI_SETFREQUENCY_PAYLOAD_SIZE,
    "Set frequency request_payload size should not exceed max FSCI payload size!");
PHSCA_UTILS_ASSERT_STATIC(
    PHSCA_FSCI_MAX_PAYLOAD_LEN >= PHSCA_HRMI_TRIGGERRX_PAYLOAD_SIZE,
    "Trigger RX request_payload size should not exceed max FSCI payload size!");
PHSCA_UTILS_ASSERT_STATIC(
    PHSCA_FSCI_MAX_PAYLOAD_LEN >= PHSCA_HRMI_SETTXPOWER_PAYLOAD_SIZE,
    "Set TX power request_payload size should not exceed max FSCI payload size!");
PHSCA_UTILS_ASSERT_STATIC(
    PHSCA_FSCI_MAX_PAYLOAD_LEN >= PHSCA_HRMI_SETAUTOACK_PAYLOAD_SIZE,
    "Set auto ACK request_payload size should not exceed max FSCI payload size!");

/** Set TX payload stream request (mode and stream size) */
typedef struct __PACKED phscaRadioModem_Common_SetTxPayloadStreamReq_s
{
    /** Request mode */
    uint8_t mode;
    /** Stream data size. */
    uint32_t streamSize;
} phscaRadioModem_Common_SetTxPayloadStreamReq_s;

/** Trigger TxRx stream request */
typedef struct __PACKED phscaRadioModem_Common_TriggerTxRxStreamReq_s
{
    /** Timeout */
    uint32_t timeout;
    /** Enable Rx stream */
    bool enableRxStream;
} phscaRadioModem_Common_TriggerTxRxStreamReq_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaRadioModem_Common_TriggerTxRxStreamReq_t) == 5u,
    "sizeof(phscaRadioModem_Common_TriggerTxRxStreamReq_t) must be exactly 5 byte.");

/**
 *
 * @param[in] pPayload pointer to destination where to copy received Radio Frame payload.
 * @param[in,out] pLength pointer to lengths information. At entry contains max size of available buffer indicated by
 * pPaylaod. At exit updated with number of bytes copied to the buffer.
 *
 * @return #PHSCA_RADIOMODEM_STATUS_SUCCESS if the call was successful.
 * #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if @p pLength points to a value smaller than the actual payload in the
 * frame. #PHSCA_RADIOMODEM_STATUS_ERROR otherwise.
 */
STATIC phscaRadioModem_Status_t phscaRadioModemCommon_CopyRxFrame(uint8_t *const pPayload, uint32_t *const pLength);

/**
 *
 * @brief Returns tx power level value from the payload sent by the UBX100.
 *
 * @param[out] pPowerLimits pointer to destination where to copy received tx power level value.
 * Precondition for the pointer is not to be NULL.
 * @pre pComponentCfg != NULL
 *
 * @return #PHSCA_RADIOMODEM_STATUS_SUCCESS if the call was successful.
 * #PHSCA_RADIOMODEM_STATUS_ERROR otherwise.
 */
STATIC phscaRadioModem_Status_t
    phscaRadioModemCommon_GetTxPowerLimitsFromPayload(phscaRadioModem_PowerLimits_t *const pPowerLimits);

/**
 *
 * @brief Checks if mode of the protocol is valid.
 *
 * @param[in] protocol protocol
 * @param[in] mode mode whose validity is checked in scope of @p protocol
 *
 * @return #PHSCA_RADIOMODEM_STATUS_SUCCESS if @p mode is valid for the @p protocol,
 * #PHSCA_RADIOMODEM_STATUS_ERROR otherwise.
 */
STATIC phscaRadioModem_Status_t
    phscaRadioModem_CheckModeValidityForProtocol(phscaRadioModemProtocol_t const protocol, uint32_t const mode);

/**
 *
 * @brief Returns radio state from the payload sent by the UBX100.
 *
 * @param[out] pRadioStatus pointer to destination where to copy received radio state.
 * Precondition for the pointer is not to be NULL.
 * @pre pRadioStatus != NULL
 *
 * @return #PHSCA_RADIOMODEM_STATUS_SUCCESS if the call was successful.
 * #PHSCA_RADIOMODEM_STATUS_ERROR otherwise.
 */
STATIC phscaRadioModem_Status_t
    phscaRadioModemCommon_GetRadioStateFromPayload(phscaRadioModem_CurrentState_t *const pRadioStatus);

phscaRadioModem_Status_t phscaRadioModemCommon_Init(void)
{
    phscaFsci_Status_t fsciStatus = PHSCA_RADIOMODEM_STATUS_ERROR;

    fsciStatus                    = phscaFsci_Init();
    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    return PHSCA_RADIOMODEM_STATUS_SUCCESS;
}

phscaRadioModem_Status_t phscaRadioModemCommon_Connect(void)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        (uint8_t *)hostSoftwareVersion,
        PHSCA_HRMI_HOST_SOFTWARE_VERSION_LENGTH,
        PHSCA_HRMI_HOST_SOFTWARE_VERSION_LENGTH);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_CONNECT_REQUEST, PHSCA_HRMI_HOST_SOFTWARE_VERSION_LENGTH);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaRadioModem_Status_t radioStatus = phscaUtilsParseStatusCode();

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_SetPreamble(phscaRadioModem_Preamble_t const *const pPreamble)
{
    phscaFsci_Status_t       fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t      utilsStatus = PHSCA_UTILS_STATUS_ERROR;
    phscaRadioModem_Status_t radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;
    if ((NULL == pPreamble) || (PHSCA_RADIOMODEM_OPERATING_MODE_COUNT <= pPreamble->mode))
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        (uint8_t *)pPreamble,
        PHSCA_HRMI_SETPREAMBLE_PAYLOAD_SIZE,
        PHSCA_HRMI_SETPREAMBLE_PAYLOAD_SIZE);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }
    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_SETPREABMLE_REQUEST, PHSCA_HRMI_SETPREAMBLE_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    // Parse status code from the payload of the confirmation frame
    radioStatus = phscaUtilsParseStatusCode();
    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_SetPostamble(phscaRadioModem_Postamble_t const *const pPostamble)
{
    phscaFsci_Status_t       fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t      utilsStatus = PHSCA_UTILS_STATUS_ERROR;
    phscaRadioModem_Status_t radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;

    if ((NULL == pPostamble) || (PHSCA_HRMI_POSTAMBLE_BITCOUNT_MAX < pPostamble->bitPatternCount))
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        (uint8_t *)pPostamble,
        PHSCA_HRMI_SETPOSTAMBLE_PAYLOAD_SIZE,
        PHSCA_HRMI_SETPOSTAMBLE_PAYLOAD_SIZE);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }
    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_SETPOSTABMLE_REQUEST, PHSCA_HRMI_SETPOSTAMBLE_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    // Parse status code from the payload of the confirmation frame
    radioStatus = phscaUtilsParseStatusCode();
    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_SetPreAndPostambleRampingSymbols(
    uint8_t const preambleSymbols, uint8_t const postambleSymbols)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    if ((PHSCA_HRMI_RAMPING_SYMBOLS_MAX < preambleSymbols) || (PHSCA_HRMI_RAMPING_SYMBOLS_MAX < postambleSymbols))
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        (uint8_t *)&preambleSymbols,
        PHSCA_HRMI_SETPREAMBLE_RAMPINGSYMBOLS_SIZE,
        PHSCA_HRMI_SETPREAMBLE_RAMPINGSYMBOLS_SIZE);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    uint8_t payloadLength = PHSCA_HRMI_SETPREAMBLE_RAMPINGSYMBOLS_SIZE;

    utilsStatus           = phscaUtilsSafeMem_Copy(
        &bufferInfo->bufferAddress[payloadLength],
        bufferInfo->bufferSize - payloadLength,
        (uint8_t *)&postambleSymbols,
        PHSCA_HRMI_SETPOSTAMBLE_RAMPINGSYMBOLS_SIZE,
        PHSCA_HRMI_SETPOSTAMBLE_RAMPINGSYMBOLS_SIZE);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_SETRAMPINGSYMBOLS_REQUEST, PHSCA_HRMI_SETRAMPINGSYMBOLS_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaRadioModem_Status_t radioStatus = phscaUtilsParseStatusCode();

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_SetRxFrequency(uint32_t const frequency)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        (uint8_t *)&frequency,
        PHSCA_HRMI_SETFREQUENCY_PAYLOAD_SIZE,
        PHSCA_HRMI_SETFREQUENCY_PAYLOAD_SIZE);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_SETRXFREQUENCY_REQUEST, PHSCA_HRMI_SETFREQUENCY_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaRadioModem_Status_t radioStatus = phscaUtilsParseStatusCode();

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_SetTxFrequency(uint32_t const frequency)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        (uint8_t *)&frequency,
        PHSCA_HRMI_SETFREQUENCY_PAYLOAD_SIZE,
        PHSCA_HRMI_SETFREQUENCY_PAYLOAD_SIZE);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_SETTXFREQUENCY_REQUEST, PHSCA_HRMI_SETFREQUENCY_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaRadioModem_Status_t radioStatus = phscaUtilsParseStatusCode();

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_TriggerRx(uint32_t const timeout)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress, bufferInfo->bufferSize, (uint8_t *)&timeout, sizeof(timeout), sizeof(timeout));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_TRIGGERRX_REQUEST, PHSCA_HRMI_TRIGGERRX_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaRadioModem_Status_t radioStatus = phscaUtilsParseStatusCode();

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_TriggerRxStream(uint32_t const timeout)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress, bufferInfo->bufferSize, (uint8_t *)&timeout, sizeof(timeout), sizeof(timeout));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_TRIGGERRXSTREAM_REQUEST, PHSCA_HRMI_TRIGGERRX_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaRadioModem_Status_t radioStatus = phscaUtilsParseStatusCode();

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_TriggerTx(void)
{
    phscaFsci_Status_t fsciStatus = PHSCA_FSCI_STATUS_ERROR;

    fsciStatus =
        phscaFsci_AssembleFrame(PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_TRIGGERTX_REQUEST, PHSCA_HRMI_NO_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaRadioModem_Status_t radioStatus = phscaUtilsParseStatusCode();

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_TriggerTxRx(uint32_t const timeout)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress, bufferInfo->bufferSize, (uint8_t *)&timeout, sizeof(timeout), sizeof(timeout));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_TRIGGERTXRX_REQUEST, PHSCA_HRMI_TRIGGERRX_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaRadioModem_Status_t radioStatus = phscaUtilsParseStatusCode();

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_TriggerTxRxStream(uint32_t const timeout, bool enableRxStream)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo                           = phscaFsci_GetBufferInfo();

    phscaRadioModem_Common_TriggerTxRxStreamReq_t triggerTxRxStreamReq = {
        .timeout = timeout, .enableRxStream = enableRxStream};

    utilsStatus = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        (uint8_t *)&triggerTxRxStreamReq,
        sizeof(phscaRadioModem_Common_TriggerTxRxStreamReq_t),
        sizeof(phscaRadioModem_Common_TriggerTxRxStreamReq_t));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_TRIGGERTXRX_STREAM_REQUEST, PHSCA_HRMI_SETTXRXSTREAM_REQUEST_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaRadioModem_Status_t radioStatus = phscaUtilsParseStatusCode();

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_GetRxPayload(uint8_t *const pPayload, uint32_t *const pLength)
{
    phscaFsci_Status_t       fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaRadioModem_Status_t radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;

    if ((NULL == pPayload) || (NULL == pLength) || (0u == *pLength))
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    fsciStatus =
        phscaFsci_AssembleFrame(PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_GETRXPAYLOAD_REQUEST, PHSCA_HRMI_NO_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return radioStatus;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    radioStatus = phscaUtilsParseStatusCode();

    if (PHSCA_RADIOMODEM_STATUS_SUCCESS != radioStatus)
    {
        return radioStatus;
    }
    else
    {
        radioStatus = phscaRadioModemCommon_CopyRxFrame(pPayload, pLength);
    }
    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_SetTxPayload(uint8_t const *const pPayload, uint32_t const length)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    if ((NULL == pPayload) || (0u == length))
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus =
        phscaUtilsSafeMem_Copy(bufferInfo->bufferAddress, bufferInfo->bufferSize, (uint8_t *)pPayload, length, length);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_SETTXPAYLOAD_REQUEST, length);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaRadioModem_Status_t radioStatus = phscaUtilsParseStatusCode();

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_SetTxPayloadStream(
    uint8_t const *const pPayload, uint32_t const length, phscaRadioModem_TxStreamBlockModeOption_t const mode)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    if ((NULL == pPayload) || (0u == length) || (TX_STREAM_COUNT <= mode))
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    phscaRadioModem_Common_SetTxPayloadStreamReq_s data;

    data.mode               = (uint8_t)mode;
    data.streamSize         = length;
    uint16_t const dataSize = sizeof(data);

    utilsStatus             = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress, bufferInfo->bufferSize, (uint8_t *)&data, (uint32_t)dataSize, (uint32_t)dataSize);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    uint32_t const streamDataChunkSize =
        (length > PHSCA_HRMI_PAYLOAD_STREAM_CHUNK_LENGTH_MAX) ? PHSCA_HRMI_PAYLOAD_STREAM_CHUNK_LENGTH_MAX : length;
    uint8_t *const streamDataBuffer = &((bufferInfo->bufferAddress)[dataSize]);

    utilsStatus                     = phscaUtilsSafeMem_Copy(
        streamDataBuffer,
        ((bufferInfo->bufferSize) - (uint32_t)dataSize),
        pPayload,
        streamDataChunkSize,
        streamDataChunkSize);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    uint16_t const payloadSize = dataSize + streamDataChunkSize;
    fsciStatus = phscaFsci_AssembleFrame(PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_SETTXPAYLOADSTREAM_REQUEST, payloadSize);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaRadioModem_Status_t radioStatus = phscaUtilsParseStatusCode();

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_SetTxPower(uint8_t powerSteps)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        (uint8_t *)&powerSteps,
        sizeof(powerSteps),
        sizeof(powerSteps));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_SETTXPOWER_REQUEST, PHSCA_HRMI_SETTXPOWER_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaRadioModem_Status_t radioStatus = phscaUtilsParseStatusCode();

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_GetTxPowerLimits(phscaRadioModem_PowerLimits_t *const pPowerLimits)
{
    phscaFsci_Status_t fsciStatus = PHSCA_FSCI_STATUS_ERROR;

    if (NULL == pPowerLimits)
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_GETTXPOWERLIMITS_REQUEST, PHSCA_HRMI_NO_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaRadioModem_Status_t radioStatus = phscaUtilsParseStatusCode();

    if (PHSCA_RADIOMODEM_STATUS_SUCCESS != radioStatus)
    {
        return radioStatus;
    }
    else
    {
        radioStatus = phscaRadioModemCommon_GetTxPowerLimitsFromPayload(pPowerLimits);
    }

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_SetTxPowerLimits(phscaRadioModem_PowerLimits_t const *const pPowerLimits)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    if (NULL == pPowerLimits)
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        (uint8_t *)pPowerLimits,
        sizeof(phscaRadioModem_PowerLimits_t),
        sizeof(phscaRadioModem_PowerLimits_t));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_SETTXPOWERLIMITS_REQUEST, PHSCA_HRMI_SETTXPOWERLIMITS_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaRadioModem_Status_t radioStatus = phscaUtilsParseStatusCode();

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_SetTriggerRxTimestamp(
    phscaRadioModem_TimestampOption_t const timestampOption)
{
    phscaFsci_Status_t       fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t      utilsStatus = PHSCA_UTILS_STATUS_ERROR;
    phscaRadioModem_Status_t radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;

    if (TIMESTAMP_COUNT <= timestampOption)
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        (uint8_t *)&timestampOption,
        sizeof(timestampOption),
        sizeof(timestampOption));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_SETTRIGGERRXTIMESTAMP_REQUEST, sizeof(phscaRadioModem_TimestampOption_t));

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    radioStatus = phscaUtilsParseStatusCode();

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_GetNotification(phscaRadioModemNotification_t *const pNotification)
{
    phscaFsci_Status_t       fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaRadioModem_Status_t radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;

    if (NULL == pNotification)
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_GETNOTIFICATION_REQUEST, PHSCA_HRMI_NO_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    radioStatus = phscaUtilsParseStatusCode();
    if (PHSCA_RADIOMODEM_STATUS_SUCCESS != radioStatus)
    {
        return radioStatus;
    }

    uint32_t offset = 0;
    offset += (uint32_t)PHSCA_FSCI_STATUSCODE_SIZE;

    uint32_t applicationPayloadLength = phscaFsci_GetApplicationDataLength();

    if (applicationPayloadLength < sizeof(phscaRadioModemNotificationType_t) + PHSCA_FSCI_STATUSCODE_SIZE)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    pNotification->type                      = *(phscaRadioModemNotificationType_t *)&bufferInfo->bufferAddress[offset];
    offset += sizeof(phscaRadioModemNotificationType_t);

    uint32_t notificationDataSize = applicationPayloadLength - offset;

    switch (pNotification->type)
    {
        case PHSCA_RADIOMODEM_NOTIFICATION_NONE:
            if (0u != notificationDataSize)
            {
                return PHSCA_RADIOMODEM_STATUS_ERROR;
            }

            radioStatus = PHSCA_RADIOMODEM_STATUS_SUCCESS;
            break;

        case PHSCA_RADIOMODEM_NOTIFICATION_RXDONE:
            if (notificationDataSize != sizeof(phscaRadioModemNotificationRxDone_t))
            {
                return PHSCA_RADIOMODEM_STATUS_ERROR;
            }

            pNotification->notificationData.dataRx.protocol =
                *(phscaRadioModemProtocol_t *)&bufferInfo->bufferAddress[offset];
            offset += sizeof(phscaRadioModemProtocol_t);

            pNotification->notificationData.dataRx.mode = *(uint32_t *)&bufferInfo->bufferAddress[offset];
            radioStatus                                 = phscaRadioModem_CheckModeValidityForProtocol(
                pNotification->notificationData.dataRx.protocol, pNotification->notificationData.dataRx.mode);
            if (PHSCA_RADIOMODEM_STATUS_SUCCESS != radioStatus)
            {
                return radioStatus;
            }
            offset += sizeof(uint32_t);

            pNotification->notificationData.dataRx.rssi = *(int32_t *)&bufferInfo->bufferAddress[offset];
            offset += sizeof(uint32_t);

            pNotification->notificationData.dataRx.payloadLength = *(uint32_t *)&bufferInfo->bufferAddress[offset];
            if (PHSCA_FSCI_MAX_PAYLOAD_LEN <= pNotification->notificationData.dataRx.payloadLength)
            {
                return PHSCA_RADIOMODEM_STATUS_ERROR;
            }
            offset += sizeof(uint32_t);

            pNotification->notificationData.dataRx.extendedInfo = *(uint32_t *)&bufferInfo->bufferAddress[offset];
            offset += sizeof(uint32_t);

            pNotification->notificationData.dataRx.triggerRxTimestamp = *(uint32_t *)&bufferInfo->bufferAddress[offset];
            offset += sizeof(uint32_t);

            radioStatus = PHSCA_RADIOMODEM_STATUS_SUCCESS;
            break;

        case PHSCA_RADIOMODEM_NOTIFICATION_TXDONE:
            if (notificationDataSize != sizeof(phscaRadioModemNotificationTxDone_t))
            {
                return PHSCA_RADIOMODEM_STATUS_ERROR;
            }

            pNotification->notificationData.dataTx =
                *(phscaRadioModemNotificationTxDone_t *)&bufferInfo->bufferAddress[offset];
            radioStatus = PHSCA_RADIOMODEM_STATUS_SUCCESS;
            break;

        case PHSCA_RADIOMODEM_NOTIFICATION_RXFAIL:
            if (notificationDataSize != sizeof(phscaRadioModemNotificationRxFail_t))
            {
                return PHSCA_RADIOMODEM_STATUS_ERROR;
            }

            pNotification->notificationData.dataRxFail.rxFailureStatus =
                *(phscaRadioModemRxFailStatus_t *)&bufferInfo->bufferAddress[offset];
            offset += sizeof(phscaRadioModemRxFailStatus_t);

            radioStatus = PHSCA_RADIOMODEM_STATUS_SUCCESS;
            break;

        case PHSCA_RADIOMODEM_NOTIFICATION_TXFAIL:
            if (notificationDataSize != sizeof(phscaRadioModemNotificationTxFail_t))
            {
                return PHSCA_RADIOMODEM_STATUS_ERROR;
            }

            pNotification->notificationData.dataTxFail.txFailureStatus =
                *(phscaRadioModemTxFailStatus_t *)&bufferInfo->bufferAddress[offset];

            radioStatus = PHSCA_RADIOMODEM_STATUS_SUCCESS;
            break;

        case PHSCA_RADIOMODEM_NOTIFICATION_HWERROR:
            if (notificationDataSize != sizeof(phscaRadioModemNotificationHwError_t))
            {
                return PHSCA_RADIOMODEM_STATUS_ERROR;
            }

            pNotification->notificationData.dataHW =
                *(phscaRadioModemNotificationHwError_t *)&bufferInfo->bufferAddress[offset];
            radioStatus = PHSCA_RADIOMODEM_STATUS_SUCCESS;
            break;
        case PHSCA_RADIOMODEM_NOTIFICATION_RX_STREAM:
        case PHSCA_RADIOMODEM_NOTIFICATION_RX_STREAM_FINAL:
            if (notificationDataSize > sizeof(phscaRadioModemNotificationRxBlock_t))
            {
                return PHSCA_RADIOMODEM_STATUS_ERROR;
            }
            pNotification->notificationData.dataRxStream.protocol =
                *(phscaRadioModemProtocol_t *)&bufferInfo->bufferAddress[offset];
            offset += sizeof(phscaRadioModemProtocol_t);

            pNotification->notificationData.dataRxStream.mode = *(uint32_t *)&bufferInfo->bufferAddress[offset];
            radioStatus                                       = phscaRadioModem_CheckModeValidityForProtocol(
                pNotification->notificationData.dataRxStream.protocol,
                pNotification->notificationData.dataRxStream.mode);
            if (PHSCA_RADIOMODEM_STATUS_SUCCESS != radioStatus)
            {
                return radioStatus;
            }
            offset += sizeof(uint32_t);

            pNotification->notificationData.dataRxStream.rssi = *(int32_t *)&bufferInfo->bufferAddress[offset];
            offset += sizeof(int32_t);

            pNotification->notificationData.dataRxStream.blockLength = *(uint32_t *)&bufferInfo->bufferAddress[offset];
            if (PHSCA_HRMI_PAYLOAD_STREAM_CHUNK_LENGTH_MAX < pNotification->notificationData.dataRxStream.blockLength)
            {
                return PHSCA_RADIOMODEM_STATUS_ERROR;
            }
            offset += sizeof(uint32_t);

            pNotification->notificationData.dataRxStream.extendedInfo = *(uint32_t *)&bufferInfo->bufferAddress[offset];
            offset += sizeof(uint32_t);

            pNotification->notificationData.dataRxStream.triggerRxTimestamp =
                *(uint32_t *)&bufferInfo->bufferAddress[offset];
            offset += sizeof(uint32_t);

            if (pNotification->notificationData.dataRxStream.blockLength > 0)
            {
                if ((bufferInfo->bufferSize) <= offset)
                {
                    return PHSCA_RADIOMODEM_STATUS_ERROR;
                }

                phscaUtils_Status_t utilsStatus = phscaUtilsSafeMem_Copy(
                    &pNotification->notificationData.dataRxStream.blockBuffer[0],
                    PHSCA_HRMI_PAYLOAD_STREAM_CHUNK_LENGTH_MAX,
                    &bufferInfo->bufferAddress[offset],
                    bufferInfo->bufferSize - offset,
                    pNotification->notificationData.dataRxStream.blockLength);

                if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
                {
                    return PHSCA_RADIOMODEM_STATUS_ERROR;
                }
            }

            offset += pNotification->notificationData.dataRxStream.blockLength;

            radioStatus = PHSCA_RADIOMODEM_STATUS_SUCCESS;
            break;

        case PHSCA_RADIOMODEM_NOTIFICATION_CCA:
            if (notificationDataSize != sizeof(phscaRadioModemNotificationCCA_t))
            {
                return PHSCA_RADIOMODEM_STATUS_ERROR;
            }

            pNotification->notificationData.dataCCA =
                *(phscaRadioModemNotificationCCA_t *)&bufferInfo->bufferAddress[offset];
            radioStatus = PHSCA_RADIOMODEM_STATUS_SUCCESS;
            break;

        default:
            radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_RegisterNotificationCallback(phscaRadioModem_Callback_t callback)
{
    phscaFsci_Status_t fsciStatus = PHSCA_FSCI_STATUS_ERROR;

    fsciStatus                    = phscaFsci_RegisterCallback(callback);
    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    return PHSCA_RADIOMODEM_STATUS_SUCCESS;
}

phscaRadioModem_Status_t phscaRadioModemCommon_StartContinuousWave(void)
{
    phscaFsci_Status_t fsciStatus = PHSCA_FSCI_STATUS_ERROR;

    phscaFsci_ResetBuffer();

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_STARTCONTINUOUSWAVE_REQUEST, PHSCA_HRMI_NO_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaRadioModem_Status_t radioStatus = phscaUtilsParseStatusCode();

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_Abort(void)
{
    phscaFsci_Status_t fsciStatus = PHSCA_FSCI_STATUS_ERROR;

    fsciStatus =
        phscaFsci_AssembleFrame(PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_ABORT_REQUEST, PHSCA_HRMI_NO_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaRadioModem_Status_t radioStatus = phscaUtilsParseStatusCode();

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_ConfigureRadioTransition(
    phscaRadioModem_OperatingMode_t const radioMode, phscaRadioModem_RadioState_t const transitionState)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    if (PHSCA_RADIOMODEM_OPERATING_MODE_COUNT <= radioMode)
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    if (PHSCA_RADIOMODEM_RADIO_STATE_COUNT <= transitionState)
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress, bufferInfo->bufferSize, (uint8_t *)&radioMode, sizeof(radioMode), sizeof(radioMode));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    utilsStatus = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress + sizeof(radioMode),
        bufferInfo->bufferSize - sizeof(radioMode),
        (uint8_t *)&transitionState,
        sizeof(transitionState),
        sizeof(transitionState));
    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_COMMON_OPCODE,
        PHSCA_HRMI_CONFIGURERADIOTRANSITION_REQUEST,
        sizeof(radioMode) + sizeof(transitionState));

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaRadioModem_Status_t radioStatus = phscaUtilsParseStatusCode();

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemCommon_GetRadioState(phscaRadioModem_CurrentState_t *const pRadioStatus)
{
    phscaFsci_Status_t fsciStatus = PHSCA_FSCI_STATUS_ERROR;

    if (NULL == pRadioStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    fsciStatus =
        phscaFsci_AssembleFrame(PHSCA_HRMI_COMMON_OPCODE, PHSCA_HRMI_GETSTATE_REQUEST, PHSCA_HRMI_NO_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaRadioModem_Status_t radioStatus = phscaUtilsParseStatusCode();

    if (PHSCA_RADIOMODEM_STATUS_SUCCESS != radioStatus)
    {
        return radioStatus;
    }
    else
    {
        radioStatus = phscaRadioModemCommon_GetRadioStateFromPayload(pRadioStatus);
    }

    return radioStatus;
}

STATIC phscaRadioModem_Status_t phscaRadioModemCommon_CopyRxFrame(uint8_t *const pPayload, uint32_t *const pLength)
{
    phscaRadioModem_Status_t radioStatus     = PHSCA_RADIOMODEM_STATUS_ERROR;

    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();
    uint8_t *pRadioPayload                   = (uint8_t *)bufferInfo->bufferAddress + sizeof(phscaRadioModem_Status_t);
    uint32_t appDataLength                   = *(uint32_t *)pRadioPayload;
    pRadioPayload += sizeof appDataLength;
    uint32_t availableBuffer = *pLength;

    if (availableBuffer >= appDataLength)
    {
        if (0 < appDataLength)
        {
            phscaUtils_Status_t utilsStatus =
                phscaUtilsSafeMem_Copy(pPayload, availableBuffer, pRadioPayload, appDataLength, appDataLength);

            if (PHSCA_UTILS_STATUS_SUCCESS == utilsStatus)
            {
                *pLength    = appDataLength;
                radioStatus = PHSCA_RADIOMODEM_STATUS_SUCCESS;
            }
            else
            {
                return radioStatus;
            }
        }
        else
        {
            *pLength    = appDataLength;
            radioStatus = PHSCA_RADIOMODEM_STATUS_SUCCESS;
        }
    }
    else
    {
        *pLength    = 0;
        radioStatus = PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    return radioStatus;
}

STATIC phscaRadioModem_Status_t
    phscaRadioModemCommon_GetTxPowerLimitsFromPayload(phscaRadioModem_PowerLimits_t *const pPowerLimits)
{
    phscaRadioModem_Status_t radioStatus              = PHSCA_RADIOMODEM_STATUS_ERROR;
    uint32_t                 applicationPayloadLength = phscaFsci_GetApplicationDataLength();

    if (PHSCA_HRMI_GETTXPOWERLIMITS_CONFIRM_PAYLOAD_SIZE == applicationPayloadLength)
    {
        phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

        phscaUtils_Status_t utilsStatus          = phscaUtilsSafeMem_Copy(
            (uint8_t *)pPowerLimits,
            sizeof(phscaRadioModem_PowerLimits_t),
            &bufferInfo->bufferAddress[sizeof(phscaRadioModem_Status_t)],
            sizeof(phscaRadioModem_PowerLimits_t),
            sizeof(phscaRadioModem_PowerLimits_t));

        if (PHSCA_UTILS_STATUS_SUCCESS == utilsStatus)
        {
            radioStatus = PHSCA_RADIOMODEM_STATUS_SUCCESS;
        }
    }

    return radioStatus;
}

STATIC phscaRadioModem_Status_t
    phscaRadioModem_CheckModeValidityForProtocol(phscaRadioModemProtocol_t const protocol, uint32_t const mode)
{
    phscaRadioModem_Status_t radioStatus = PHSCA_RADIOMODEM_STATUS_SUCCESS;

    switch (protocol)
    {
        case PHSCA_RADIOMODEM_PROTOCOL_WMBUS:
            if (PHSCA_RADIOMODEM_WMBUS_MODE_COUNT <= mode)
            {
                radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;
            }
            break;

        case PHSCA_RADIOMODEM_PROTOCOL_WISUN:
            if (PHSCA_RADIOMODEM_WISUN_MODE_COUNT <= mode)
            {
                radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;
            }
            break;

        default:
            radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    return radioStatus;
}

STATIC phscaRadioModem_Status_t
    phscaRadioModemCommon_GetRadioStateFromPayload(phscaRadioModem_CurrentState_t *const pRadioStatus)
{
    phscaRadioModem_Status_t radioStatus              = PHSCA_RADIOMODEM_STATUS_ERROR;
    uint32_t                 applicationPayloadLength = phscaFsci_GetApplicationDataLength();

    if (PHSCA_HRMI_GETRADIOSTATE_CONFIRM_PAYLOAD_SIZE == applicationPayloadLength)
    {
        phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

        phscaUtils_Status_t utilsStatus          = phscaUtilsSafeMem_Copy(
            (uint8_t *)pRadioStatus,
            sizeof(phscaRadioModem_CurrentState_t),
            &bufferInfo->bufferAddress[sizeof(phscaRadioModem_Status_t)],
            sizeof(phscaRadioModem_CurrentState_t),
            sizeof(phscaRadioModem_CurrentState_t));

        if (PHSCA_UTILS_STATUS_SUCCESS == utilsStatus)
        {
            radioStatus = PHSCA_RADIOMODEM_STATUS_SUCCESS;
        }
    }

    return radioStatus;
}
