/*
 * Copyright 2024 NXP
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
 * @brief This file contains Radio Modem Flash Loader function implementation.
 */

/* Included Files */
#include "phscaUtilsParseStatusCode.h"
#include "phscaUtilsMapErrorCode.h"

#include "phscaRadioModemFlashLoader.h"

#include "phscaFsci.h"
#include "phscaUtilsSafeMem.h"

/* Macros definitions */

#ifdef STATIC
    #undef STATIC
#endif

#ifdef UNIT_TEST
    #define STATIC
#else
    #define STATIC static
#endif

/** Operation Group Code for Flash Loader functions group. */
#define PHSCA_HRMI_FLASH_LOADER_OPCODE            0xDDu

/** Message type request for CMD_START_DOWNLOAD. */
#define PHSCA_HRMI_CMD_START_DOWNLOAD_REQUEST     0x01u
/** Message type request for CMD_WRITE_PAGE. */
#define PHSCA_HRMI_CMD_WRITE_PAGE_REQUEST         0x02u
/** Message type request for CMD_FINISH_DOWNLOAD. */
#define PHSCA_HRMI_CMD_FINISH_DOWNLOAD_REQUEST    0x03u
/** Message type request for CMD_CALCULATE_CRC. */
#define PHSCA_HRMI_CMD_CALCULATE_CRC_REQUEST      0x04u
/** Message type request for CMD_HARD_RESET. */
#define PHSCA_HRMI_CMD_HARDRESET_REQUEST          0x05u
/** Message type request for CMD_ERASE. */
#define PHSCA_HRMI_CMD_ERASE_REQUEST              0x06u
/** Message type request for CMD_LOCK. */
#define PHSCA_HRMI_CMD_LOCK_REQUEST               0x07u
/** Message type request for CMD_INVALID. */
#define PHSCA_HRMI_CMD_INVALID_REQUEST            0xFFu

/** Size of Requests for CMD_WRITE_PAGE payload. */
#define PHSCA_HRMI_CMD_WRITE_PAGE_PAYLOAD_SIZE    0x44u
/** Size of Requests and Confirm for CMD_CALCULATE_CRC payload. */
#define PHSCA_HRMI_CMD_CALCULATE_CRC_PAYLOAD_SIZE 0x8u
/** Size of Requests for pass phrase payload. */
#define PHSCA_HRMI_PASS_PHRASE_PAYLOAD_SIZE       0x10u

/** Size of flash address. */
#define PHSCA_HRMI_FLASH_ADDRESS_SIZE             0x4u

/** Passphrase use for flash loader erase and lock commands */
STATIC phscaRadioModemFlash_PassPhraseArray_t passPhrase = {
    0xC8u, 0xFBu, 0x2Cu, 0x5Eu, 0x3Au, 0xA9u, 0xA7u, 0x25u, 0x74u, 0xEFu, 0xCEu, 0x40u, 0xA9u, 0xB8u, 0xFDu, 0x3Cu};

/**
 *
 * @brief Returns calcluated crc from the payload sent by the UBX100.
 *
 * @param[out] pCrc pointer to calculated CRC information. Precondition for the pointer is not to be NULL.
 * @pre pCrc != NULL
 *
 */
STATIC phscaRadioModem_Status_t phscaRadioModemFlashLoader_GetCrcFromPayload(uint32_t *const pCrc);

phscaRadioModem_Status_t phscaRadioModemFlashLoader_StartDownload(void)
{
    phscaFsci_Status_t fsciStatus = PHSCA_FSCI_STATUS_ERROR;

    fsciStatus                    = phscaFsci_AssembleFrame(
        PHSCA_HRMI_FLASH_LOADER_OPCODE, PHSCA_HRMI_CMD_START_DOWNLOAD_REQUEST, PHSCA_HRMI_NO_PAYLOAD_SIZE);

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

phscaRadioModem_Status_t phscaRadioModemFlashLoader_WritePage(
    uint32_t const address, phscaRadioModemFlash_DataArray_t const pData)
{
    phscaFsci_Status_t       fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t      utilsStatus = PHSCA_UTILS_STATUS_ERROR;
    phscaRadioModem_Status_t radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;

    if (NULL == pData)
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        (uint8_t *)&address,
        PHSCA_HRMI_FLASH_ADDRESS_SIZE,
        PHSCA_HRMI_FLASH_ADDRESS_SIZE);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    uint32_t payloadLength = PHSCA_HRMI_FLASH_ADDRESS_SIZE;

    utilsStatus            = phscaUtilsSafeMem_Copy(
        &bufferInfo->bufferAddress[payloadLength],
        bufferInfo->bufferSize - payloadLength,
        pData,
        PHSCA_RADIOMODEM_FLASH_PAGE_SIZE,
        PHSCA_RADIOMODEM_FLASH_PAGE_SIZE);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_FLASH_LOADER_OPCODE, PHSCA_HRMI_CMD_WRITE_PAGE_REQUEST, PHSCA_HRMI_CMD_WRITE_PAGE_PAYLOAD_SIZE);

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

phscaRadioModem_Status_t phscaRadioModemFlashLoader_FinishDownload(void)
{
    phscaFsci_Status_t fsciStatus = PHSCA_FSCI_STATUS_ERROR;

    fsciStatus                    = phscaFsci_AssembleFrame(
        PHSCA_HRMI_FLASH_LOADER_OPCODE, PHSCA_HRMI_CMD_FINISH_DOWNLOAD_REQUEST, PHSCA_HRMI_NO_PAYLOAD_SIZE);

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

phscaRadioModem_Status_t phscaRadioModemFlashLoader_CalculateCRC(
    uint32_t *const pCrc, uint32_t const startAddress, uint32_t const endAddress)
{
    phscaFsci_Status_t       fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t      utilsStatus = PHSCA_UTILS_STATUS_ERROR;
    phscaRadioModem_Status_t radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;

    if (NULL == pCrc)
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        (uint8_t *)&startAddress,
        PHSCA_HRMI_FLASH_ADDRESS_SIZE,
        PHSCA_HRMI_FLASH_ADDRESS_SIZE);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    uint32_t payloadLength = PHSCA_HRMI_FLASH_ADDRESS_SIZE;

    utilsStatus            = phscaUtilsSafeMem_Copy(
        &bufferInfo->bufferAddress[payloadLength],
        bufferInfo->bufferSize - payloadLength,
        (uint8_t *)&endAddress,
        PHSCA_HRMI_FLASH_ADDRESS_SIZE,
        PHSCA_HRMI_FLASH_ADDRESS_SIZE);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_FLASH_LOADER_OPCODE,
        PHSCA_HRMI_CMD_CALCULATE_CRC_REQUEST,
        PHSCA_HRMI_CMD_CALCULATE_CRC_PAYLOAD_SIZE);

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
    else
    {
        radioStatus = phscaRadioModemFlashLoader_GetCrcFromPayload(pCrc);
    }

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemFlashLoader_HardReset(void)
{
    phscaFsci_Status_t fsciStatus = PHSCA_FSCI_STATUS_ERROR;

    fsciStatus                    = phscaFsci_AssembleFrame(
        PHSCA_HRMI_FLASH_LOADER_OPCODE, PHSCA_HRMI_CMD_HARDRESET_REQUEST, PHSCA_HRMI_NO_PAYLOAD_SIZE);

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

phscaRadioModem_Status_t phscaRadioModemFlashLoader_Erase(void)
{
    phscaFsci_Status_t       fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t      utilsStatus = PHSCA_UTILS_STATUS_ERROR;
    phscaRadioModem_Status_t radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        passPhrase,
        sizeof(phscaRadioModemFlash_PassPhraseArray_t),
        sizeof(phscaRadioModemFlash_PassPhraseArray_t));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_FLASH_LOADER_OPCODE, PHSCA_HRMI_CMD_ERASE_REQUEST, PHSCA_HRMI_PASS_PHRASE_PAYLOAD_SIZE);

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

phscaRadioModem_Status_t phscaRadioModemFlashLoader_Lock(void)
{
    phscaFsci_Status_t       fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t      utilsStatus = PHSCA_UTILS_STATUS_ERROR;
    phscaRadioModem_Status_t radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        passPhrase,
        sizeof(phscaRadioModemFlash_PassPhraseArray_t),
        sizeof(phscaRadioModemFlash_PassPhraseArray_t));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_FLASH_LOADER_OPCODE, PHSCA_HRMI_CMD_LOCK_REQUEST, PHSCA_HRMI_PASS_PHRASE_PAYLOAD_SIZE);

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

STATIC phscaRadioModem_Status_t phscaRadioModemFlashLoader_GetCrcFromPayload(uint32_t *const pCrc)
{
    phscaRadioModem_Status_t radioStatus              = PHSCA_RADIOMODEM_STATUS_ERROR;
    uint32_t                 applicationPayloadLength = phscaFsci_GetApplicationDataLength();

    if (PHSCA_HRMI_CMD_CALCULATE_CRC_PAYLOAD_SIZE == applicationPayloadLength)
    {
        phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

        phscaUtils_Status_t utilsStatus          = phscaUtilsSafeMem_Copy(
            (uint8_t *)pCrc,
            sizeof(uint32_t),
            &bufferInfo->bufferAddress[sizeof(phscaRadioModem_Status_t)],
            sizeof(uint32_t),
            sizeof(uint32_t));

        if (PHSCA_UTILS_STATUS_SUCCESS == utilsStatus)
        {
            radioStatus = PHSCA_RADIOMODEM_STATUS_SUCCESS;
        }
    }

    return radioStatus;
}
