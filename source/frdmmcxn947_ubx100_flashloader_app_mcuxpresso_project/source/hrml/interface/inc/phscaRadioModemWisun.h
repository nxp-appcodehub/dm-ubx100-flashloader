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

#ifndef PHSCARADIOMODEM_WISUN_H_

#define PHSCARADIOMODEM_WISUN_H_ 1

/* Included Files */

#include "phscaRadioModemTypes.h"

/* Macros definitions */

/* Types definitions */

/**
 * WiSun Modes.
 */
typedef enum phscaRadioModemWisun_Mode_e
{
    /** WiSun mode 1A. */
    PHSCA_RADIOMODEM_WISUN_MODE_1A,
    /** WiSun mode 1B. */
    PHSCA_RADIOMODEM_WISUN_MODE_1B,
    /** WiSun Mode 2A. */
    PHSCA_RADIOMODEM_WISUN_MODE_2A,
    /** WiSun Mode 2B. */
    PHSCA_RADIOMODEM_WISUN_MODE_2B,
    /** WiSun Mode 3. */
    PHSCA_RADIOMODEM_WISUN_MODE_3,
    /** WiSun Mode 4A. */
    PHSCA_RADIOMODEM_WISUN_MODE_4A,
    /** WiSun Mode 4B. */
    PHSCA_RADIOMODEM_WISUN_MODE_4B,
    /** WiSun Mode 1B shaped. */
    PHSCA_RADIOMODEM_WISUN_MODE_1B_SHAPED,
    /** WiSun Mode 2B shaped. */
    PHSCA_RADIOMODEM_WISUN_MODE_2B_SHAPED,
    /** WiSun Mode 3 shaped. */
    PHSCA_RADIOMODEM_WISUN_MODE_3_SHAPED,
    /** WiSun Mode 4B shaped. */
    PHSCA_RADIOMODEM_WISUN_MODE_4B_SHAPED,
    /** Number of enumeration elements. No new element shall be added after this. */
    PHSCA_RADIOMODEM_WISUN_MODE_COUNT,
    /** This value is intended to keep the 32 bit size of the enum. Shall never be changed. */
    PHSCA_RADIOMODEM_WISUN_MODE_RESERVED = 0xFFFFFFFFu
} phscaRadioModemWisun_Mode_t;

/**
 * WiSun Cca Modes.
 */
typedef enum phscaRadioModemWisun_CcaMode_e
{
    /** WiSun Cca Energy mode. A channel will be reported as busy if
     * the energy is above a given threshold. */
    PHSCA_RADIOMODEM_WISUN_CCA_ENERGY,
    /** WiSun Cca Carrier mode. A channel will be reported as busy if
     * a modulated signal compliant to the used mode is detected. */
    PHSCA_RADIOMODEM_WISUN_CCA_CARRIER,
    /** WiSun Cca Carrier Energy mode. A channel will be reported as
     * busy if a modulated signal is detected AND the energy is above
     * a given threshold. */
    PHSCA_RADIOMODEM_WISUN_CCA_CARRIER_ENERGY,
    /** WiSun Cca Aloha mode. */
    PHSCA_RADIOMODEM_WISUN_CCA_ALOHA,
    /** Number of enumeration elements. No new element shall be added after this. */
    PHSCA_RADIOMODEM_WISUN_COUNT
} phscaRadioModemWisun_CcaMode_t;

/**
 * Pre-configures radio parameters to operate in selected WiSUN mode.
 *
 * Implicitly defines:
 *  - 2FSK,
 *  - modulation index
 *  - deviation
 *  - symbol rate.
 *  - Data Whitening (disabled by default)
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 *
 * @param[in] mode Mode as defined by WiSUN PHY Specification 1v7.
 * @param[in] fecEnabled When set to true, Forward Error Correction is enabled, otherwise disabled.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if value of @p mode has an invalid value.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemWisun_SetMode(phscaRadioModemWisun_Mode_t const mode, bool const fecEnabled);

/**
 * Configure clear channel assessment (CCA) which is performed before the start of a transmission.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: The mode must be set by calling the @ref phscaRadioModemWisun_SetMode function.
 * - During the execution of the command it is possible to stop it by executing the @ref phscaRadioModemCommon_Abort or
 * the @ref phscaRadioModemUtils_Reset function. Running any other command will return a
 * #PHSCA_RADIOMODEM_STATUS_BUSY status code.
 * - The results of the CCA can be obtained by calling @ref phscaRadioModemCommon_GetNotification after UBX100 generates
 * an interrupt after specified time @p duration. Interrupt also causes the registered callback to execute.
 *
 * @param[in] mode The mode which will be used for CCA.
 * @param[in] duration The time in microseconds (us) for how long the CCA measurement will be performed.
 * @param[in] threshold The threshold in dBm used for
 * PHSCA_RADIOMODEM_WISUN_CCA_ENERGY mode.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_MODE_NOT_SELECTED if a specific Radio mode was not set previously.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if @p mode is not valid.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemWisun_ConfigureCca(
    phscaRadioModemWisun_CcaMode_t const mode, uint32_t const duration, int8_t threshold);

/**
 * Enable or disable data whitening.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 *
 * @param[in] enable To enable or disable data whitening
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the
 *    Radio Modem could not be established due to version miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemWisun_ConfigureDataWhitening(bool const enable);

#endif /* PHSCARADIOMODEM_WISUN_H_ */
