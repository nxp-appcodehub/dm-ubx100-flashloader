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

/** @brief Implementation of WiSun protocol used function across
 *        Operation Groups. */

/* Included Files */

#include "phscaRadioModemWisun.h"

#include "phscaFsci.h"

#include "phscaUtilsSafeMem.h"
#include "phscaUtilsParseStatusCode.h"
#include "phscaUtilsMapErrorCode.h"

/* Macros definitions */

/** WiSUN operation group code */
#define PHSCA_HRMI_OP_CODE                     0xD3u

/**
 * WiSUN request message types
 */
/** Message type request for SetMode function. */
#define PHSCA_HRMI_SETMODE_REQUEST             0x01u
/** Message type request for ConfigureCca function. */
#define PHSCA_HRMI_CONFIGCCA_REQUEST           0x02u
/** Message type request for ConfigureDataWhitening function. */
#define PHSCA_HRMI_CONFIGDATAWHITENING_REQUEST 0x03u

/**
 * WiSUN request message payload sizes
 */
/** Set  mode request payload size */
#define PHSCA_HRMI_SMR_PL_SIZE                 5u
/** Set  preamble request max payload size */
#define PHSCA_HRMI_SPR_PL_SIZE_MAX             133u
/** Configure CCA request payload size */
#define PHSCA_HRMI_CON_CCAR_PL_SIZE            9u
/** Configure time stamp request payload size */
#define PHSCA_HRMI_CON_TSR_PL_SIZE             4u
/** Configure DataWhitening request payload size. */
#define PHSCA_HRMI_CON_DWR_PL_SIZE             0x01u

/**
 * Payload field size definition
 */
/** Mode field size in set mode request */
#define PHSCA_HRMI_SMR_MODE_PL_SIZE            4u
/** Symbol count field size in set preamble request */
#define PHSCA_HRMI_SPR_SC_PL_SIZE              4u
/** Symbol count min size  */
#define PHSCA_HRMI_SYM_CNT_MIN                 1u

/** Symbol count max size */
#define PHSCA_HRMI_SYM_CNT_MAX                 1024u

PHSCA_UTILS_ASSERT_STATIC(
    PHSCA_FSCI_MAX_PAYLOAD_LEN >= PHSCA_HRMI_SMR_PL_SIZE,
    "Set mode request_payload size should not exceed max FSCI payload size!");
PHSCA_UTILS_ASSERT_STATIC(
    PHSCA_FSCI_MAX_PAYLOAD_LEN >= PHSCA_HRMI_SPR_PL_SIZE_MAX,
    "Set preamble request_payload size should not exceed max FSCI payload size!");
PHSCA_UTILS_ASSERT_STATIC(
    PHSCA_FSCI_MAX_PAYLOAD_LEN >= PHSCA_HRMI_CON_CCAR_PL_SIZE,
    "Configure CCA request_payload size should not exceed max FSCI payload size!");
PHSCA_UTILS_ASSERT_STATIC(
    PHSCA_FSCI_MAX_PAYLOAD_LEN >= PHSCA_HRMI_CON_TSR_PL_SIZE,
    "Configure time stamp request_payload size should not exceed max FSCI payload size!");

/* Types definitions */

/** Set mode request payload definition */
typedef struct __PACKED phscaRadioModemWisun_SetModeReq_s
{
    /** WiSun mode */
    uint32_t mode;
    /** FEC enabled (0x01 - True FEC enabled, 0x00 False FEC disabled) */
    uint8_t fecEnabled;
} phscaRadioModemWisun_SetModeReq_t;

PHSCA_UTILS_ASSERT_STATIC(
    PHSCA_HRMI_SMR_PL_SIZE == sizeof(phscaRadioModemWisun_SetModeReq_t),
    "Set mode request_payload size should be 5 bytes.");

/** Configure CCA request payload definition */
typedef struct __PACKED phscaRadioModem_WiSun_ConfCcaReq_s
{
    /** The mode used for CCA */
    uint32_t mode;
    /** The duration of CCA measurement */
    uint32_t duration;
    /** The threshold in dBm  */
    int8_t threshold;
} phscaRadioModem_WiSun_ConfCcaReq_t;

PHSCA_UTILS_ASSERT_STATIC(
    PHSCA_HRMI_CON_CCAR_PL_SIZE == sizeof(phscaRadioModem_WiSun_ConfCcaReq_t),
    "Configure CCA request_payload size should be 9 bytes.");

/* Data declarations */

/* Functions definitions */

phscaRadioModem_Status_t phscaRadioModemWisun_SetMode(phscaRadioModemWisun_Mode_t const mode, bool const fecEnabled)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    phscaRadioModemWisun_SetModeReq_t smr;

    smr.mode = (uint32_t)mode;

    if (true == fecEnabled)
    {
        smr.fecEnabled = 0x01u;
    }
    else
    {
        smr.fecEnabled = 0x00u;
    }

    utilsStatus = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        (uint8_t *)&smr,
        PHSCA_HRMI_SMR_PL_SIZE,
        PHSCA_HRMI_SMR_PL_SIZE);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(PHSCA_HRMI_OP_CODE, PHSCA_HRMI_SETMODE_REQUEST, PHSCA_HRMI_SMR_PL_SIZE);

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

phscaRadioModem_Status_t phscaRadioModemWisun_ConfigureCca(
    phscaRadioModemWisun_CcaMode_t const mode, uint32_t const duration, int8_t threshold)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo      = phscaFsci_GetBufferInfo();

    phscaRadioModem_WiSun_ConfCcaReq_t confCcaReq = {
        .mode = (uint32_t)mode, .duration = duration, .threshold = threshold};

    utilsStatus = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        (uint8_t *)&confCcaReq,
        PHSCA_HRMI_CON_CCAR_PL_SIZE,
        PHSCA_HRMI_CON_CCAR_PL_SIZE);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus = phscaFsci_AssembleFrame(PHSCA_HRMI_OP_CODE, PHSCA_HRMI_CONFIGCCA_REQUEST, PHSCA_HRMI_CON_CCAR_PL_SIZE);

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

phscaRadioModem_Status_t phscaRadioModemWisun_ConfigureDataWhitening(bool const enable)
{
    phscaFsci_Status_t  fsciStatus  = PHSCA_FSCI_STATUS_ERROR;
    phscaUtils_Status_t utilsStatus = PHSCA_UTILS_STATUS_ERROR;

    phscaFsci_ResetBuffer();
    phscaFsci_BufferInfo_t *const bufferInfo = phscaFsci_GetBufferInfo();

    // Copy enable parameter to the FSCI buffer.
    utilsStatus                              = phscaUtilsSafeMem_Copy(
        bufferInfo->bufferAddress,
        bufferInfo->bufferSize,
        (uint8_t *)&enable,
        PHSCA_HRMI_CON_DWR_PL_SIZE,
        PHSCA_HRMI_CON_DWR_PL_SIZE);

    if (PHSCA_UTILS_STATUS_SUCCESS != utilsStatus)
    {
        return PHSCA_RADIOMODEM_STATUS_ERROR;
    }

    fsciStatus =
        phscaFsci_AssembleFrame(PHSCA_HRMI_OP_CODE, PHSCA_HRMI_CONFIGDATAWHITENING_REQUEST, PHSCA_HRMI_CON_DWR_PL_SIZE);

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
