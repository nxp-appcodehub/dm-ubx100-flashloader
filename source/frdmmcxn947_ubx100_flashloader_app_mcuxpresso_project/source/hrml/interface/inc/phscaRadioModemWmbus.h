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

#ifndef PHSCA_RADIOMODEM_WMBUS_H_

#define PHSCA_RADIOMODEM_WMBUS_H_ 1

/* Included Files */

#include "phscaRadioModemTypes.h"

/* Macros definitions */

/* Types definitions */

/**
 * Wmbus Modes.
 * Used as input parameter to @ref phscaRadioModemWmbus_SetMode function.
 */
typedef enum phscaRadioModemWmbus_Mode_e
{
    /** Wmbus mode S for Meter, covering setting radio parameters for both transmit and receive */
    PHSCA_RADIOMODEM_WMBUS_MODE_METER_S,
    /** Wmbus mode T for Meter, covering setting radio parameters for both transmit and receive */
    PHSCA_RADIOMODEM_WMBUS_MODE_METER_T,
    /** Wmbus mode C for Meter, covering setting radio parameters for both transmit and receive */
    PHSCA_RADIOMODEM_WMBUS_MODE_METER_C,
    /** Wmbus mode S for Other Device, covering setting radio parameters for both transmit and receive */
    PHSCA_RADIOMODEM_WMBUS_MODE_OTHER_S,
    /** Wmbus mode T for Other Device, covering setting radio parameters for both transmit and receive */
    PHSCA_RADIOMODEM_WMBUS_MODE_OTHER_T,
    /** Wmbus mode C for Other Device, covering setting radio parameters for both transmit and receive  */
    PHSCA_RADIOMODEM_WMBUS_MODE_OTHER_C,
    /** Number of enumeration elements. No new element shall be added after this. */
    PHSCA_RADIOMODEM_WMBUS_MODE_COUNT,
    /** This value is intended to keep the 32 bit size of the enum. Shall never be changed. */
    PHSCA_RADIOMODEM_WMBUS_MODE_RESERVED = 0xFFFFFFFFu
} phscaRadioModemWmbus_Mode_t;

/**
 * Wireless M-Bus frame types.
 */
typedef enum phscaRadioModemWmbus_FrameType_e
{
    /** Wireless M-Bus Frame Type A. */
    PHSCA_RADIOMODEM_WMBUS_FRAME_TYPE_A     = 0x00u,
    /** Wireless M-Bus Frame Type B. */
    PHSCA_RADIOMODEM_WMBUS_FRAME_TYPE_B     = 0x01u,
    /** Number of enumeration elements. No new element shall be added after this. */
    PHSCA_RADIOMODEM_WMBUS_FRAME_TYPE_COUNT = 0x02u
} phscaRadioModemWmbus_FrameType_t;

/* Data declarations */

/* Functions declarations */

/**
 * Set radio module in selected mode type for Wireless M-Bus protocol.
 *
 * Mode Implicitly defines:
 *  - 2/4 (G)FSK,
 *  - modulation index
 *  - deviation
 *  - data/symbol rate.
 *  - symbol coding (Manchester, 3out6, NRZ)
 *
 * Note:
 * - As a precondition the Host must be previously initialized by successfully calling the
 * @ref phscaRadioModemCommon_Init function.
 * - Additionally a connection must be established previously with the Radio Modem by successfully calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - When this function is called the TX and RX frequency, power, TX payload, preamble and postamble symbols are all
 * reset to their preset values for that particular mode.
 * - Please consult the user manual for mode presets.
 *
 * @param[in] mode Set radio module in selected mode.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if value of @p mode has an invalid value.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to
 * version miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemWmbus_SetMode(phscaRadioModemWmbus_Mode_t const mode);

/**
 * Set Wireless M-Bus Tx frame format to Type A or Type B. Without calling this function, by default, the Tx frame type
 * in the Radio Modem is configured to Type A.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: The mode must be set by calling the @ref phscaRadioModemWmbus_SetMode function.
 *
 * @param[in] frameType The Wireless M-Bus Tx frame type.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_MODE_NOT_SELECTED if a specific Radio mode was not set previously.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if value of @p frameType has an invalid value.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemWmbus_SetTxFrameFormat(phscaRadioModemWmbus_FrameType_t const frameType);

/**
 * Sets the Wireless M-Bus threshold during Rx. The feature enables the detection and retrieval of a stronger Rx frame
 * while an existing (weaker) Rx frame is being received. The weaker frame is dropped and the stronger one is retrieved
 * instead. The threshold value represents the power point after which a frame would be considered a stronger one.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: The mode must be set by calling the @ref phscaRadioModemWmbus_SetMode function.
 *
 * @param[in] dbIncrease Represents the delta value between the weaker and stronger frame. If the current RSSI value of
 * the stronger frame is equal or greater than the weaker frame RSSI value plus the delta value then the stronger frame
 * is to be retrieved. The retrieval of the weaker frame is stopped and the frame is dropped.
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
phscaRadioModem_Status_t phscaRadioModemWmbus_SetRxFrameReSyncThreshold(uint8_t const dbIncrease);

#endif /* PHSCA_RADIOMODEM_WMBUS_H_ */
