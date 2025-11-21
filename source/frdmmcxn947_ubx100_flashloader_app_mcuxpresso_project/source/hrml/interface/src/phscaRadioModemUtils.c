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
 * @brief This file contains Radio Modem Utilities function implementation.
 */

/* Included Files */
#include "phscaUtilsParseStatusCode.h"
#include "phscaUtilsMapErrorCode.h"
#include "phscaUtilsSafeMem.h"
#include "phscaRadioModemUtils.h"
#include "phscaFsci.h"
#include "phscaUtilsHostSoftwareVersion.h"
#include "phscaTransport.h"

/* Macros definitions */

#ifdef STATIC
    #undef STATIC
#endif

#ifdef UNIT_TEST
    #define STATIC
#else
    #define STATIC static
#endif

/** Operation Group Code for OL2385 Utilities. */
#define PHSCA_HRMI_UTILS_OPCODE                                   0xDEu

/** Message type request for Reset function. */
#define PHSCA_HRMI_RESET_REQUEST                                  0x01u
/** Message type request for GetVersion function. */
#define PHSCA_HRMI_GETVERSION_REQUEST                             0x02u
/** Message type request for GetHardwareID function. */
#define PHSCA_HRMI_GETHARDWAREID_REQUEST                          0x03u
/** Message type request for GetSupportedProtocols function. */
#define PHSCA_HRMI_GETSUPPORTEDPROTOCOLS_REQUEST                  0x04u
/** Message type request for GetTemperature function. */
#define PHSCA_HRMI_GET_TEMPERATURE_REQUEST                        0x05u
/** Message type request for GetBatteryVoltage function. */
#define PHSCA_HRMI_GETBATTERYVOLTAGE_REQUEST                      0x06u
/** Message type request for MeasureBatteryVoltageDuringTx function. */
#define PHSCA_HRMI_MEASUREBATTERYVOLTAGEDURINGTX_REQUEST          0x07u
/** Message type request for ActivateFlashLoader function. */
#define PHSCA_HRMI_ACTIVATEFLASHLOADER_REQUEST                    0x08u
/** Message type request for SetPower function. */
#define PHSCA_HRMI_SETPOWERMODE_REQUEST                           0x09u
/** Message type request for SetPort function. */
#define PHSCA_HRMI_SETPORT_REQUEST                                0x0Au
/** Message type request for ClearPort function. */
#define PHSCA_HRMI_CLEARPORT_REQUEST                              0x0Bu
/** Message type request for SetUnusedPorts function. */
#define PHSCA_HRMI_SETUNUSEDPORTS_REQUEST                         0x0Cu
/** Message type request for TogglePortDuringRFOperation function. */
#define PHSCA_HRMI_TOGGLEPORTDURINGRFOPERATION_REQUEST            0x0Du
/** Message type request for GetBoardCfg function. */
#define PHSCA_HRMI_GETBOARDCFG_REQUEST                            0x0Eu
/** Message type request for SetBoardCfg function. */
#define PHSCA_HRMI_SETBOARDCFG_REQUEST                            0x0Fu

/** SetPower Request payload size. */
#define PHSCA_HRMI_SETPOWER_PAYLOAD_SIZE                          0x04u
/** Reset Request payload size. */
#define PHSCA_HRMI_RESET_REQ_PAYLOAD_SIZE                         0x04u
/** GetTemperature Request payload size. */
#define PHSCA_HRMI_GET_TEMP_REQ_PAYLOAD_SIZE                      0x00u
/** MeasureBatteryVoltageDuringTx Request payload size. */
#define PHSCA_HRMI_MEASUREBATTERYVOLTAGEDURINGTX_REQ_PAYLOAD_SIZE 0x01u
/** Size of Request for GetBoardCfg payload. */
#define PHSCA_HRMI_GETBOARDCFG_REQUEST_PAYLOAD_SIZE               0x01u
/** Size of Confirm for GetBoardCfg payload. */
#define PHSCA_HRMI_GETBOARDCFG_CONFIRM_PAYLOAD_SIZE               0x09u
/** SetBoardCfg Request payload size. */
#define PHSCA_HRMI_SETBOARDCFG_PAYLOAD_SIZE                       0x06u
/** GetSupportedProtocols Request payload size */
#define PHSCA_HRMI_GETSUPPORTEDPROTOCOLS_REQUEST_PAYLOAD_SIZE     0x00u

/** Size of component parameter for SetBoardCfg payload. */
#define PHSCA_HRMI_SETBOARDCFG_COMPONENT_SIZE                     0x01u
/** Size of ComponentCfg parameter for SetBoardCfg payload. */
#define PHSCA_HRMI_SETBOARDCFG_COMPONENTCFG_SIZE                  0x05u

/** GetVersion minimum data buffer size. */
#define PHSCA_HRMI_VERSION_DATA_MIN_SIZE                          64u
/** Version Length size in bytes in GetVersion confirm frame. */
#define PHSCA_HRMI_VERSION_LENGTH_SIZE                            4u

/** GetHardwareID minimum data buffer size. */
#define PHSCA_HRMI_HARDWARE_ID_DATA_MIN_SIZE                      0u
/** GetHardwareID maximum data buffer size. */
#define PHSCA_HRMI_HARDWARE_ID_DATA_MAX_SIZE                      8u
/** Hardware ID length size. */
#define PHSCA_HRMI_HARDWARE_ID_LENGTH_SIZE                        4u

/** Time in microseconds (us) to hold RST_N low before setting it high again. */
#define PHSCA_HRMI_RESET_RESET_DURATION                           20u
/** Minimal number of supported protocols on Radio Modem. */
#define PHSCA_HRMI_PROTOCOL_COUNT_MIN                             1u
/** Maximal number of supported protocols on Radio Modem. */
#define PHSCA_HRMI_PROTOCOL_COUNT_MAX                             16u
/** Protocol Data size per protocol in GetSupportedProtocols Confirm frame. */
#define PHSCA_HRMI_PROTOCOL_DATA_BLOCK_SIZE                       16u
/** Protocol Count size in bytes in GetSupportedProtocols Confirm frame. */
#define PHSCA_HRMI_PROTOCOL_COUNT_SIZE                            1u

PHSCA_UTILS_ASSERT_STATIC(
    PHSCA_FSCI_MAX_PAYLOAD_LEN >= PHSCA_HRMI_SETPOWER_PAYLOAD_SIZE,
    "Set power request_payload size should not exceed max FSCI payload size!");

/* Types definitions */

/** Get temperature confirmation payload. */
typedef struct __PACKED
{
    /** Retrieved status code. */
    uint32_t status;
    /** Retrieved temperature value. */
    int16_t temperature;
} phscaRadioModemUtils_GetTempConfirm_t;

/** Get battery voltage confirmation payload. */
typedef struct __PACKED
{
    /** Retrieved status code. */
    uint32_t status;
    /** Retrieved temperature value. */
    uint16_t voltage;
} phscaRadioModemUtils_GetBatteryVoltageConfirm_t;

/* Functions declarations */

/**
 *
 * @brief Returns component configuration from the payload sent by the UBX100.
 *
 * @param[out] pComponentCfg pointer to component configuration information.
 * Precondition for the pointer is not to be NULL.
 * @pre pComponentCfg != NULL
 *
 */
STATIC phscaRadioModem_Status_t
    phscaRadioModemUtils_GetBoardCfgFromPayload(phscaRadioModem_ComponentCfg_t *const pComponentCfg);

phscaRadioModem_Status_t phscaRadioModemUtils_Reset(phscaRadioModem_Reset_t const mode)
{
    phscaFsci_Status_t       fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t      utilsStatus = PHSCA_UTILS_STATUS_ERROR;
    phscaRadioModem_Status_t radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;

    if (PHSCA_RADIOMODEM_RESET_COUNT <= mode)
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    if (PHSCA_RADIOMODEM_RESET_HARD_PHYSICAL == mode)
    {
        phscaTransport_Status_t transportStatus = phscaTransport_ResetDevice(PHSCA_HRMI_RESET_RESET_DURATION);
        return (phscaRadioModem_Status_t)transportStatus;
    }
    else
    {
        phscaFsci_ResetBuffer();
        phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

        utilsStatus =
            phscaUtilsSafeMem_Set(bufferInfo->bufferAddress, bufferInfo->bufferSize, (uint8_t)mode, sizeof(mode));

        if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
        {
            return PHSCA_RADIOMODEM_STATUS_ERROR;
        }

        fsciStatus = phscaFsci_AssembleFrame(
            PHSCA_HRMI_UTILS_OPCODE, PHSCA_HRMI_RESET_REQUEST, PHSCA_HRMI_RESET_REQ_PAYLOAD_SIZE);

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
    }

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemUtils_GetVersion(uint8_t *const pData, uint32_t *const pLength)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    if ((NULL == pData) || (NULL == pLength) || (PHSCA_HRMI_VERSION_DATA_MIN_SIZE > *pLength))
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    fsciStatus =
        phscaFsci_AssembleFrame(PHSCA_HRMI_UTILS_OPCODE, PHSCA_HRMI_GETVERSION_REQUEST, PHSCA_HRMI_NO_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    uint32_t offset                          = 0;

    // Extract status code from the payload of the confirmation frame
    phscaRadioModem_Status_t radioStatus     = phscaUtilsParseStatusCode();
    if (PHSCA_RADIOMODEM_STATUS_SUCCESS != radioStatus)
    {
        return radioStatus;
    }

    offset += (uint32_t)PHSCA_FSCI_STATUSCODE_SIZE;

    uint32_t applicationPayloadLength = phscaFsci_GetApplicationDataLength();
    if (applicationPayloadLength != PHSCA_HRMI_VERSION_DATA_MIN_SIZE - PHSCA_HRMI_HOST_SOFTWARE_VERSION_LENGTH +
                                        PHSCA_FSCI_STATUSCODE_SIZE + PHSCA_HRMI_VERSION_LENGTH_SIZE)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    // Extract version length from the payload of the confirmation frame
    uint32_t versionLength = *(uint32_t *)&bufferInfo->bufferAddress[offset];
    offset += sizeof(versionLength);

    if (versionLength != (PHSCA_HRMI_VERSION_DATA_MIN_SIZE - PHSCA_HRMI_HOST_SOFTWARE_VERSION_LENGTH) ||
        (bufferInfo->bufferSize < offset))
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    // Extract Radio Modem Software and Hardware version from the payload of the confirmation frame
    uint8_t versionDataRadioModem[versionLength];
    utilsStatus = phscaUtilsSafeMem_Copy(
        versionDataRadioModem,
        versionLength,
        &bufferInfo->bufferAddress[offset],
        bufferInfo->bufferSize - offset,
        versionLength);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    // Copy Host Software Version into pData
    utilsStatus = phscaUtilsSafeMem_Copy(
        pData,
        *pLength,
        (uint8_t *)hostSoftwareVersion,
        PHSCA_HRMI_HOST_SOFTWARE_VERSION_LENGTH,
        PHSCA_HRMI_HOST_SOFTWARE_VERSION_LENGTH);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    // Copy Radio Modem Software and Hardware Version into pData
    utilsStatus = phscaUtilsSafeMem_Copy(
        pData + PHSCA_HRMI_HOST_SOFTWARE_VERSION_LENGTH,
        *pLength - PHSCA_HRMI_HOST_SOFTWARE_VERSION_LENGTH,
        versionDataRadioModem,
        versionLength,
        versionLength);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    *pLength = (uint32_t)PHSCA_HRMI_HOST_SOFTWARE_VERSION_LENGTH + versionLength;

    return PHSCA_RADIOMODEM_STATUS_SUCCESS;
}

phscaRadioModem_Status_t phscaRadioModemUtils_GetHardwareID(uint8_t *const pData, uint8_t *const pLength)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    if ((NULL == pData) || (NULL == pLength) || (PHSCA_HRMI_HARDWARE_ID_DATA_MAX_SIZE > *pLength))
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    fsciStatus =
        phscaFsci_AssembleFrame(PHSCA_HRMI_UTILS_OPCODE, PHSCA_HRMI_GETHARDWAREID_REQUEST, PHSCA_HRMI_NO_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();
    uint32_t                      offset     = 0;

    // Parse status code from the confirm frame
    phscaRadioModem_Status_t radioStatus     = phscaUtilsParseStatusCode();
    if (PHSCA_RADIOMODEM_STATUS_SUCCESS != radioStatus)
    {
        return radioStatus;
    }

    offset += (uint32_t)PHSCA_FSCI_STATUSCODE_SIZE;

    uint32_t applicationPayloadLength = phscaFsci_GetApplicationDataLength();

    if (applicationPayloadLength <
            PHSCA_FSCI_STATUSCODE_SIZE + PHSCA_HRMI_HARDWARE_ID_LENGTH_SIZE + PHSCA_HRMI_HARDWARE_ID_DATA_MIN_SIZE ||
        applicationPayloadLength >
            PHSCA_FSCI_STATUSCODE_SIZE + PHSCA_HRMI_HARDWARE_ID_LENGTH_SIZE + PHSCA_HRMI_HARDWARE_ID_DATA_MAX_SIZE)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    // Parse Hardware ID Length from the confirm frame
    uint32_t hwIdLength = *(uint32_t *)&bufferInfo->bufferAddress[offset];
    offset += sizeof(hwIdLength);

    if (applicationPayloadLength - PHSCA_FSCI_STATUSCODE_SIZE - PHSCA_HRMI_HARDWARE_ID_LENGTH_SIZE != hwIdLength)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    // Parse Hardware ID Data from the confirm frame and copy it into pData
    if (0u < hwIdLength)
    {
        utilsStatus =
            phscaUtilsSafeMem_Copy(pData, *pLength, &bufferInfo->bufferAddress[offset], hwIdLength, hwIdLength);

        if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
        {
            return PHSCA_RADIOMODEM_STATUS_ERROR;
        }
    }

    *pLength = hwIdLength;

    return PHSCA_RADIOMODEM_STATUS_SUCCESS;
}

phscaRadioModem_Status_t phscaRadioModemUtils_GetSupportedProtocols(
    phscaRadioModem_SupportedProtocols_t *const pSupportedProtocols)
{
    phscaRadioModem_Status_t radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;
    phscaFsci_Status_t       fsciStatus  = PHSCA_FSCI_STATUS_ERROR;

    if (NULL == pSupportedProtocols)
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_UTILS_OPCODE,
        PHSCA_HRMI_GETSUPPORTEDPROTOCOLS_REQUEST,
        PHSCA_HRMI_GETSUPPORTEDPROTOCOLS_REQUEST_PAYLOAD_SIZE);

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_TransceiveFrame();

    if (PHSCA_FSCI_STATUS_SUCCESS != fsciStatus)
    {
        return phscaUtilsMapErrorCode(fsciStatus);
    }

    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    uint32_t offset                          = 0;

    // Parse status code from the payload of the confirmation frame
    radioStatus                              = phscaUtilsParseStatusCode();
    if (PHSCA_RADIOMODEM_STATUS_SUCCESS != radioStatus)
    {
        return radioStatus;
    }

    offset += (uint32_t)PHSCA_FSCI_STATUSCODE_SIZE;

    uint32_t applicationPayloadLength = phscaFsci_GetApplicationDataLength();
    if (applicationPayloadLength != PHSCA_FSCI_STATUSCODE_SIZE + PHSCA_HRMI_PROTOCOL_COUNT_SIZE +
                                        PHSCA_HRMI_PROTOCOL_DATA_BLOCK_SIZE * PHSCA_HRMI_PROTOCOL_COUNT_MAX)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    // Parse data
    *pSupportedProtocols = *(phscaRadioModem_SupportedProtocols_t *)&bufferInfo->bufferAddress[offset];

    return PHSCA_RADIOMODEM_STATUS_SUCCESS;
}

phscaRadioModem_Status_t phscaRadioModemUtils_GetTemperature(int16_t *const pTemperature)
{
    phscaRadioModem_Status_t radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;
    phscaFsci_Status_t       fsciStatus  = PHSCA_FSCI_STATUS_ERROR;

    if (NULL == pTemperature)
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    fsciStatus                               = phscaFsci_AssembleFrame(
        PHSCA_HRMI_UTILS_OPCODE, PHSCA_HRMI_GET_TEMPERATURE_REQUEST, PHSCA_HRMI_GET_TEMP_REQ_PAYLOAD_SIZE);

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

    if (PHSCA_RADIOMODEM_STATUS_SUCCESS == radioStatus)
    {
        phscaRadioModemUtils_GetTempConfirm_t *const gtc =
            (phscaRadioModemUtils_GetTempConfirm_t *const)(bufferInfo->bufferAddress);
        *pTemperature = gtc->temperature;
    }

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemUtils_GetBatteryVoltage(
    uint16_t *const pVoltage, phscaRadioModem_VoltageMeasurement_t const mode)
{
    phscaRadioModem_Status_t radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;
    phscaFsci_Status_t       fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t      utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    if (NULL == pVoltage || PHSCA_RADIOMODEM_VOLTAGE_MEASUREMENT_COUNT <= mode)
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress, bufferInfo->bufferSize, (uint8_t *)&mode, sizeof(mode), sizeof(mode));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_UTILS_OPCODE, PHSCA_HRMI_GETBATTERYVOLTAGE_REQUEST, sizeof(phscaRadioModem_VoltageMeasurement_t));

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

    if (PHSCA_RADIOMODEM_STATUS_SUCCESS == radioStatus)
    {
        phscaRadioModemUtils_GetBatteryVoltageConfirm_t *const response =
            (phscaRadioModemUtils_GetBatteryVoltageConfirm_t *const)(bufferInfo->bufferAddress);
        *pVoltage = response->voltage;
    }

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemUtils_MeasureBatteryVoltageDuringTx(bool const enable)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        (uint8_t *)&enable,
        PHSCA_HRMI_MEASUREBATTERYVOLTAGEDURINGTX_REQ_PAYLOAD_SIZE,
        PHSCA_HRMI_MEASUREBATTERYVOLTAGEDURINGTX_REQ_PAYLOAD_SIZE);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_UTILS_OPCODE,
        PHSCA_HRMI_MEASUREBATTERYVOLTAGEDURINGTX_REQUEST,
        PHSCA_HRMI_MEASUREBATTERYVOLTAGEDURINGTX_REQ_PAYLOAD_SIZE);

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

phscaRadioModem_Status_t phscaRadioModemUtils_ActivateFlashLoader(phscaRadioModem_ActivateFlash_t const activation)
{
    switch (activation)
    {
        case PHSCA_RADIOMODEM_ACTIVATE_FLASH_LOADER_DEFAULT:
            phscaFsci_Status_t fsciStatus = phscaFsci_AssembleFrame(
                PHSCA_HRMI_UTILS_OPCODE, PHSCA_HRMI_ACTIVATEFLASHLOADER_REQUEST, PHSCA_HRMI_NO_PAYLOAD_SIZE);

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
            break;
        case PHSCA_RADIOMODEM_ACTIVATE_FLASH_LOADER_RECOVERY:
            phscaTransport_Status_t const transportStatus = phscaTransport_ActivateFlashLoaderRecovery();

            if (PHSCA_TRANSPORT_STATUS_SUCCESS != transportStatus)
            {
                return PHSCA_RADIOMODEM_STATUS_ERROR;
            }
            else
            {
                return PHSCA_RADIOMODEM_STATUS_SUCCESS;
            }
            break;
        default:
            return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
            break;
    }
}

phscaRadioModem_Status_t phscaRadioModemUtils_SetPowerMode(phscaRadioModem_PowerMode_t mode)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    if (PHSCA_RADIOMODEM_POWERMODE_COUNT <= mode)
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus = phscaUtilsSafeMem_Set(bufferInfo->bufferAddress, bufferInfo->bufferSize, mode, sizeof(mode));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_UTILS_OPCODE, PHSCA_HRMI_SETPOWERMODE_REQUEST, PHSCA_HRMI_SETPOWER_PAYLOAD_SIZE);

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

phscaRadioModem_Status_t phscaRadioModemUtils_SetPort(phscaRadioModem_AuxGpio_t const auxGpio)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    if (PHSCA_RADIOMODEM_AUX_GPIO_MAX <= auxGpio)
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress, bufferInfo->bufferSize, (uint8_t *)&auxGpio, sizeof(auxGpio), sizeof(auxGpio));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus =
        phscaFsci_AssembleFrame(PHSCA_HRMI_UTILS_OPCODE, PHSCA_HRMI_SETPORT_REQUEST, sizeof(phscaRadioModem_AuxGpio_t));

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

phscaRadioModem_Status_t phscaRadioModemUtils_ClearPort(phscaRadioModem_AuxGpio_t const auxGpio)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    if (PHSCA_RADIOMODEM_AUX_GPIO_MAX <= auxGpio)
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress, bufferInfo->bufferSize, (uint8_t *)&auxGpio, sizeof(auxGpio), sizeof(auxGpio));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_UTILS_OPCODE, PHSCA_HRMI_CLEARPORT_REQUEST, sizeof(phscaRadioModem_AuxGpio_t));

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

phscaRadioModem_Status_t phscaRadioModemUtils_SetUnusedPorts(phscaRadioModem_PortState_t const portState)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    if (PHSCA_RADIOMODEM_PORT_STATE_COUNT <= portState)
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress, bufferInfo->bufferSize, (uint8_t *)&portState, sizeof(portState), sizeof(portState));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_UTILS_OPCODE, PHSCA_HRMI_SETUNUSEDPORTS_REQUEST, sizeof(phscaRadioModem_PortState_t));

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

phscaRadioModem_Status_t phscaRadioModemUtils_TogglePortDuringRFOperation(
    phscaRadioModem_AuxGpio_t const auxGpio, phscaRadioModem_OperatingMode_t const mode)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    if (PHSCA_RADIOMODEM_AUX_GPIO_MAX <= auxGpio || PHSCA_RADIOMODEM_OPERATING_MODE_COUNT <= mode)
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress, bufferInfo->bufferSize, (uint8_t *)&auxGpio, sizeof(auxGpio), sizeof(auxGpio));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    utilsStatus = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress + sizeof(auxGpio),
        bufferInfo->bufferSize - sizeof(auxGpio),
        (uint8_t *)&mode,
        sizeof(mode),
        sizeof(mode));

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_UTILS_OPCODE, PHSCA_HRMI_TOGGLEPORTDURINGRFOPERATION_REQUEST, sizeof(auxGpio) + sizeof(mode));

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

phscaRadioModem_Status_t phscaRadioModemUtils_GetBoardCfg(
    phscaRadioModem_Component_t const component, phscaRadioModem_ComponentCfg_t *const pComponentCfg)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    if ((PHSCA_RADIOMODEM_RF_COMPONENTS_MAX <= component) || (NULL == pComponentCfg))
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        (uint8_t *)&component,
        PHSCA_HRMI_GETBOARDCFG_REQUEST_PAYLOAD_SIZE,
        PHSCA_HRMI_GETBOARDCFG_REQUEST_PAYLOAD_SIZE);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_UTILS_OPCODE, PHSCA_HRMI_GETBOARDCFG_REQUEST, PHSCA_HRMI_GETBOARDCFG_REQUEST_PAYLOAD_SIZE);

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
        radioStatus = phscaRadioModemUtils_GetBoardCfgFromPayload(pComponentCfg);
    }

    return radioStatus;
}

phscaRadioModem_Status_t phscaRadioModemUtils_SetBoardCfg(
    phscaRadioModem_Component_t const component, phscaRadioModem_ComponentCfg_t const *const pComponentCfg)
{
    phscaFsci_Status_t       fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t      utilsStatus = PHSCA_UTILS_STATUS_ERROR;
    phscaRadioModem_Status_t radioStatus = PHSCA_RADIOMODEM_STATUS_ERROR;

    if ((NULL == pComponentCfg) || (PHSCA_RADIOMODEM_RF_COMPONENTS_MAX <= component))
    {
        return PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER;
    }

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    // Copy component parameter to the FSCI buffer.
    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        (uint8_t *)&component,
        PHSCA_HRMI_SETBOARDCFG_COMPONENT_SIZE,
        PHSCA_HRMI_SETBOARDCFG_COMPONENT_SIZE);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    // Copy ComponentCfg parameter to the FSCI buffer.
    utilsStatus = phscaUtilsSafeMem_Copy(
        &bufferInfo->bufferAddress[PHSCA_HRMI_SETBOARDCFG_COMPONENT_SIZE],
        bufferInfo->bufferSize - PHSCA_HRMI_SETBOARDCFG_COMPONENT_SIZE,
        (uint8_t *)pComponentCfg,
        PHSCA_HRMI_SETBOARDCFG_COMPONENTCFG_SIZE,
        PHSCA_HRMI_SETBOARDCFG_COMPONENTCFG_SIZE);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(
        PHSCA_HRMI_UTILS_OPCODE, PHSCA_HRMI_SETBOARDCFG_REQUEST, PHSCA_HRMI_SETBOARDCFG_PAYLOAD_SIZE);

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

STATIC phscaRadioModem_Status_t
    phscaRadioModemUtils_GetBoardCfgFromPayload(phscaRadioModem_ComponentCfg_t *const pComponentCfg)
{
    phscaRadioModem_Status_t radioStatus              = PHSCA_RADIOMODEM_STATUS_ERROR;
    uint32_t                 applicationPayloadLength = phscaFsci_GetApplicationDataLength();

    if (PHSCA_HRMI_GETBOARDCFG_CONFIRM_PAYLOAD_SIZE == applicationPayloadLength)
    {
        phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

        phscaUtils_Status_t utilsStatus          = phscaUtilsSafeMem_Copy(
            (uint8_t *)pComponentCfg,
            sizeof(phscaRadioModem_ComponentCfg_t),
            &bufferInfo->bufferAddress[sizeof(phscaRadioModem_Status_t)],
            sizeof(phscaRadioModem_ComponentCfg_t),
            sizeof(phscaRadioModem_ComponentCfg_t));

        if (PHSCA_UTILS_STATUS_SUCCESS == utilsStatus)
        {
            radioStatus = PHSCA_RADIOMODEM_STATUS_SUCCESS;
        }
    }

    return radioStatus;
}
