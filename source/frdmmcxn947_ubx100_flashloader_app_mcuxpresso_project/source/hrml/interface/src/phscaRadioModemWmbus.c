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
 * @brief This file contains Radio Modem WMBus function implementation.
 */

/* Included Files */
#include "phscaRadioModemWmbus.h"

#include "phscaFsci.h"
#include "phscaUtilsSafeMem.h"
#include "phscaUtilsParseStatusCode.h"
#include "phscaUtilsMapErrorCode.h"

/** Operation Group Code for WMBus protocol. */
#define PHSCA_HRMI_WMBUS_OPCODE                      0xD2u

/** Message type request for SetMode function. */
#define PHSCA_HRMI_SETMODE_REQUEST                   0x01u
/** Message type request for SetTxFrameFormat function. */
#define PHSCA_HRMI_SETTXFRAMEFORMAT_REQUEST          0x02u
/** Message type request for SetRxFrameReSyncThreshold function. */
#define PHSCA_HRMI_SETRXFRAMERESYNCTHRESHOLD_REQUEST 0x03u

/** Size of Request and Confirm payload for SetMode function. */
#define PHSCA_HRMI_SETMODE_PAYLOAD_SIZE              0x04u
/** Size of Request payload for SetTxFrameFormat function. */
#define PHSCA_HRMI_SETTX_FF_PAYLOAD_SIZE             0x01u
/** Size of Request payload for SetRxFrameReSyncThreshold function. */
#define PHSCA_HRMI_SETRX_FRST_PAYLOAD_SIZE           0x01u

PHSCA_UTILS_ASSERT_STATIC(
    PHSCA_FSCI_MAX_PAYLOAD_LEN >= PHSCA_HRMI_SETMODE_PAYLOAD_SIZE,
    "Set mode request_payload size should not exceed max FSCI payload size!");
PHSCA_UTILS_ASSERT_STATIC(
    PHSCA_FSCI_MAX_PAYLOAD_LEN >= PHSCA_HRMI_SETTX_FF_PAYLOAD_SIZE,
    "Set Tx frame format request_payload size should not exceed max FSCI payload size!");
PHSCA_UTILS_ASSERT_STATIC(
    PHSCA_FSCI_MAX_PAYLOAD_LEN >= PHSCA_HRMI_SETRX_FRST_PAYLOAD_SIZE,
    "Set Rx frame resync threshold request_payload size should not exceed max FSCI payload size!");

phscaRadioModem_Status_t phscaRadioModemWmbus_SetMode(phscaRadioModemWmbus_Mode_t const mode)
{
    phscaFsci_Status_t       fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t      utilsStatus = PHSCA_UTILS_STATUS_ERROR;
    phscaRadioModem_Status_t radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress, bufferInfo->bufferSize, (uint8_t *)&mode, sizeof(mode), sizeof(mode));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus =
        phscaFsci_AssembleFrame(PHSCA_HRMI_WMBUS_OPCODE, PHSCA_HRMI_SETMODE_REQUEST, PHSCA_HRMI_SETMODE_PAYLOAD_SIZE);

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

phscaRadioModem_Status_t phscaRadioModemWmbus_SetTxFrameFormat(phscaRadioModemWmbus_FrameType_t const frameType)
{
    phscaFsci_Status_t       fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t      utilsStatus = PHSCA_UTILS_STATUS_ERROR;
    phscaRadioModem_Status_t radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;

    if (PHSCA_RADIOMODEM_WMBUS_FRAME_TYPE_COUNT <= frameType)
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress, bufferInfo->bufferSize, (uint8_t *)&frameType, sizeof(frameType), sizeof(frameType));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_WMBUS_OPCODE, PHSCA_HRMI_SETTXFRAMEFORMAT_REQUEST, PHSCA_HRMI_SETTX_FF_PAYLOAD_SIZE);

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

phscaRadioModem_Status_t phscaRadioModemWmbus_SetRxFrameReSyncThreshold(uint8_t const dbIncrease)
{
    phscaFsci_Status_t       fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t      utilsStatus = PHSCA_UTILS_STATUS_ERROR;
    phscaRadioModem_Status_t radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        (uint8_t *)&dbIncrease,
        sizeof(dbIncrease),
        sizeof(dbIncrease));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_WMBUS_OPCODE, PHSCA_HRMI_SETRXFRAMERESYNCTHRESHOLD_REQUEST, PHSCA_HRMI_SETRX_FRST_PAYLOAD_SIZE);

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
