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
 * @brief This file contains Radio Modem Test function implementation.
 */

/* Included Files */
#include "phscaRadioModemTest.h"

#include "phscaFsci.h"
#include "phscaUtilsSafeMem.h"
#include "phscaUtilsParseStatusCode.h"
#include "phscaUtilsMapErrorCode.h"

/** Operation Group Code for Test functions group. */
#define PHSCA_HRMI_TEST_OPCODE                                  0xDFu

/** Message type request for LoopBack function. */
#define PHSCA_HRMI_LOOPBACK_REQUEST                             0x01u
/** Message type request for OFMU function. */
#define PHSCA_HRMI_OFMU_REQUEST                                 0x02u
/** Message type request for TriggerContinuousPseudoRandomTx function. */
#define PHSCA_HRMI_TRIGGERCONTINUOUSPSEUDORANDOMTX_REQUEST      0x03u
/** Message type request for StartBusyOperation function. */
#define PHSCA_HRMI_STARTBUSYOPERATION_REQUEST                   0x04u
/** Message type request for StartPseudoRandomModulatedData function. */
#define PHSCA_HRMI_STARTPSEUDORANDOMMODULATEDDATA_REQUEST       0x05u

/** OFMU request payload size. */
#define PHSCA_HRMI_OFMU_REQ_PAYLOAD_SIZE                        0x04u

/** Size of Request payload for TriggerContinuousPseudoRandomTx function. */
#define PHSCA_HRMI_TRIGGERCONTINUOUSPSEUDORANDOMTX_PAYLOAD_SIZE 0x04u

/** Size of Request payload for StartPseudoRandomModulatedData function. */
#define PHSCA_HRMI_STARTPSEUDORANDOMMODULATEDDATA_PAYLOAD_SIZE  0x02u

/** Maximum allowed value for Alpha parameter. */
#define PHSCA_HRMI_OFMU_ALPHA_MAX                               15u

phscaRadioModem_Status_t phscaRadioModemTest_LoopBack(
    uint8_t const *const inBuff, uint8_t *const outBuff, uint32_t const buffLen)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    if (PHSCA_HRMI_BUFFER_MAX_LEN < buffLen || (0 != buffLen && (NULL == inBuff || NULL == outBuff)))
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    if (0 != buffLen)
    {
        utilsStatus =
            phscaUtilsSafeMem_Copy(bufferInfo->bufferAddress, bufferInfo->bufferSize, inBuff, buffLen, buffLen);
        if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
        {
            return PHSCA_RADIOMODEM_STATUS_ERROR;
        }
    }

    fsciStatus = phscaFsci_AssembleFrame(PHSCA_HRMI_TEST_OPCODE, PHSCA_HRMI_LOOPBACK_REQUEST, buffLen);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    uint32_t applicationPayloadLength = phscaFsci_GetApplicationDataLength();

    if (applicationPayloadLength != buffLen)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    if (0 != applicationPayloadLength)
    {
        utilsStatus = phscaUtilsSafeMem_Copy(outBuff, buffLen, bufferInfo->bufferAddress, buffLen, buffLen);

        if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
        {
            return PHSCA_RADIOMODEM_STATUS_ERROR;
        }
    }

    return PHSCA_RADIOMODEM_STATUS_SUCCESS;
}

phscaRadioModem_Status_t phscaRadioModemTest_Ofmu(int32_t *const offset, uint32_t const alpha)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    if ((NULL == offset) || (PHSCA_HRMI_OFMU_ALPHA_MAX < alpha))
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress, bufferInfo->bufferSize, (uint8_t *)&alpha, sizeof(alpha), sizeof(alpha));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus =
        phscaFsci_AssembleFrame(PHSCA_HRMI_TEST_OPCODE, PHSCA_HRMI_OFMU_REQUEST, PHSCA_HRMI_OFMU_REQ_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    /* Extract status code from the payload of the confirmation frame */
    phscaRadioModem_Status_t const radioStatus = phscaUtilsParseStatusCode();

    if (PHSCA_RADIOMODEM_STATUS_SUCCESS != radioStatus)
    {
        return radioStatus;
    }

    /* Retrieve confirmation frame payload size */
    uint32_t const rcvDataSize = phscaFsci_GetApplicationDataLength();

    if (rcvDataSize != (sizeof(phscaRadioModem_Status_t) + sizeof(*offset)))
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    *offset = *((int32_t *const)&(bufferInfo->bufferAddress[sizeof(phscaRadioModem_Status_t)]));

    return PHSCA_RADIOMODEM_STATUS_SUCCESS;
}

phscaRadioModem_Status_t phscaRadioModemTest_TriggerContinuousPseudoRandomTx(
    uint16_t const seed, uint16_t const payloadSize)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    if ((0 == seed) || (0u == payloadSize) || (PHSCA_HRMI_PAYLOAD_MAX_SIZE < payloadSize))
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress, bufferInfo->bufferSize, (uint8_t *)&seed, sizeof(seed), sizeof(seed));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    utilsStatus = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress + sizeof(seed),
        bufferInfo->bufferSize - sizeof(seed),
        (uint8_t *)&payloadSize,
        sizeof(payloadSize),
        sizeof(payloadSize));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_TEST_OPCODE,
        PHSCA_HRMI_TRIGGERCONTINUOUSPSEUDORANDOMTX_REQUEST,
        PHSCA_HRMI_TRIGGERCONTINUOUSPSEUDORANDOMTX_PAYLOAD_SIZE);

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

phscaRadioModem_Status_t phscaRadioModemTest_StartBusyOperation(void)
{
    phscaFsci_Status_t fsciStatus = PHSCA_FSCI_STATUS_ERROR;

    fsciStatus                    = phscaFsci_AssembleFrame(
        PHSCA_HRMI_TEST_OPCODE, PHSCA_HRMI_STARTBUSYOPERATION_REQUEST, PHSCA_HRMI_NO_PAYLOAD_SIZE);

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

phscaRadioModem_Status_t phscaRadioModemTest_StartPseudoRandomModulatedData(uint16_t const seed)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    if (0 == seed)
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress, bufferInfo->bufferSize, (uint8_t *)&seed, sizeof(seed), sizeof(seed));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_TEST_OPCODE,
        PHSCA_HRMI_STARTPSEUDORANDOMMODULATEDDATA_REQUEST,
        PHSCA_HRMI_STARTPSEUDORANDOMMODULATEDDATA_PAYLOAD_SIZE);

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
