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

#ifndef PHSCA_RADIOMODEM_UTILS_H_

#define PHSCA_RADIOMODEM_UTILS_H_ 1

/* Included Files */
#include "phscaRadioModemTypes.h"

/* Macros definitions */

/** Maximum number of supported protocols that can be reported back by the @ref
 * phscaRadioModemUtils_GetSupportedProtocols function.
 */
#define PHSCA_RADIOMODEM_MAX_NUM_OF_SUPPORTED_PROTOCOLS 16u
/** The description data size in bytes for a single radio protocol retrieved back by the @ref
 * phscaRadioModemUtils_GetSupportedProtocols function.
 */
#define PHSCA_RADIOMODEM_PROTOCOL_DESCRIPTION_DATA_SIZE 16u

/* Types definitions */

/**
 * Reset modes for Radio Modem.
 */
typedef enum phscaRadioModem_Reset_e
{
    /** Hard reset of Radio Modem by hardware reset line from Host. */
    PHSCA_RADIOMODEM_RESET_HARD_PHYSICAL = 0x00u,
    /** Hard reset of Radio Modem by internal software call. Reset behaves the same as the
     *  #PHSCA_RADIOMODEM_RESET_HARD_PHYSICAL reset. */
    PHSCA_RADIOMODEM_RESET_HARD          = 0x01u,
    /** Soft reset of Radio Modem by internal software call. Some memory contents are preserved after the reset. */
    PHSCA_RADIOMODEM_RESET_SOFT          = 0x02u,
    /** Number of enumeration elements. No new element shall be added after this. */
    PHSCA_RADIOMODEM_RESET_COUNT         = 0x03u
} phscaRadioModem_Reset_t;

typedef enum phscaRadioModem_ActivateFlash_e
{
    /* Initiate default flash loader activation over FSCI request. */
    PHSCA_RADIOMODEM_ACTIVATE_FLASH_LOADER_DEFAULT,
    /* Initiate flash loader recovery sequence, FSCI commands not used. */
    PHSCA_RADIOMODEM_ACTIVATE_FLASH_LOADER_RECOVERY,
    /* Flash loader activation option count. */
    PHSCA_RADIOMODEM_ACTIVATE_FLASH_LOADER_COUNT
} phscaRadioModem_ActivateFlash_t;

/**
 * Modes for voltage measurement. Defines the time for which the
 * measurement result should be returned.
 */
typedef enum phscaRadioModem_VoltageMeasurement_e
{
    /** Do voltage measurement immediately */
    PHSCA_RADIOMODEM_VOLTAGE_MEASUREMENT_IMMEDIATE = 0x00u,
    /** Return the voltage measurement from the last tx operation */
    PHSCA_RADIOMODEM_VOLTAGE_MEASUREMENT_DURING_TX = 0x01u,
    /** Number of enumeration elements. No new element shall be added after this. */
    PHSCA_RADIOMODEM_VOLTAGE_MEASUREMENT_COUNT     = 0x02u
} phscaRadioModem_VoltageMeasurement_t;

/**
 * Contains the number of and data for each supported protocol in ASCII format.
 */
typedef struct __PACKED phscaRadioModem_SupportedProtocols_s
{
    /** Number of supported protocols. Value between 1 and 16. */
    uint8_t numberOfSupportedProtocols;
    /** Data for each supported protocol encoded as ASCII string. Maximum is 16 protocols and 16 bytes of data for each
     * protocol. */
    uint8_t protocolData[PHSCA_RADIOMODEM_MAX_NUM_OF_SUPPORTED_PROTOCOLS]
                        [PHSCA_RADIOMODEM_PROTOCOL_DESCRIPTION_DATA_SIZE];
} phscaRadioModem_SupportedProtocols_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaRadioModem_SupportedProtocols_t) == 257u,
    "sizeof(phscaRadioModem_SupportedProtocols_t) must be exactly 257 bytes.");

/**
 * Radio Modem power modes.
 */
typedef enum phscaRadioModem_PowerMode_e
{
    /** CPU halted, selected peripherals operational */
    PHSCA_RADIOMODEM_POWERMODE_STANDBY,
    /** CPU halted, peripherals disabled. wake-up equals power-on reset */
    PHSCA_RADIOMODEM_POWERMODE_POWER_OFF,
    /** Number of enumeration elements. No new element shall be added after this. */
    PHSCA_RADIOMODEM_POWERMODE_COUNT
} phscaRadioModem_PowerMode_t;

/**
 * The components which are controlled by a pin.
 */
typedef enum phscaRadioModem_Component_e
{
    /** The Rx-Active switch. */
    PHSCA_RADIOMODEM_RF_RX_ACTIVE_SWITCH = 0u,
    /** The Tx-Active switch. */
    PHSCA_RADIOMODEM_RF_TX_ACTIVE_SWITCH,
    /** The external power amplifier. */
    PHSCA_RADIOMODEM_RF_EXTERNAL_PA,
    /** The Rx LNA. */
    PHSCA_RADIOMODEM_RF_LNA,
    /** The temperature compensated XO. */
    PHSCA_RADIOMODEM_RF_TCXO,
    /** Number of enumeration elements. No new element shall be added after this. */
    PHSCA_RADIOMODEM_RF_COMPONENTS_MAX
} phscaRadioModem_Component_t;

/**
 * Defines possible states for a port.
 */
typedef enum phscaRadioModem_PortState_e
{
    /** Low value for driven output. */
    PHSCA_RADIOMODEM_PORT_STATE_LOW,
    /** High value for driven output. */
    PHSCA_RADIOMODEM_PORT_STATE_HIGH,
    /** Pull down input. */
    PHSCA_RADIOMODEM_PORT_STATE_PULL_DOWN,
    /** Pull up input. */
    PHSCA_RADIOMODEM_PORT_STATE_PULL_UP,
    /** Number of enumeration elements. No new element shall be added after this. */
    PHSCA_RADIOMODEM_PORT_STATE_COUNT
} phscaRadioModem_PortState_t;

/**
 * External GPIO pins.
 */
typedef enum phscaRadioModem_AuxGpio_e
{
    PHSCA_RADIOMODEM_AUX_GPIO0,
    PHSCA_RADIOMODEM_AUX_GPIO1,
    PHSCA_RADIOMODEM_AUX_GPIO2,
    PHSCA_RADIOMODEM_AUX_GPIO3,
    PHSCA_RADIOMODEM_AUX_GPIO4,
    PHSCA_RADIOMODEM_AUX_GPIO5,
    PHSCA_RADIOMODEM_AUX_GPIO6,
    PHSCA_RADIOMODEM_AUX_GPIO7,
    PHSCA_RADIOMODEM_AUX_GPIO8,
    PHSCA_RADIOMODEM_AUX_GPIO9,
    PHSCA_RADIOMODEM_AUX_GPIO10,
    PHSCA_RADIOMODEM_AUX_GPIO11,
    PHSCA_RADIOMODEM_AUX_GPIO12,
    PHSCA_RADIOMODEM_AUX_GPIO13,
    PHSCA_RADIOMODEM_AUX_GPIO14,
    PHSCA_RADIOMODEM_AUX_GPIO15,
    PHSCA_RADIOMODEM_AUX_GPIO16,
    PHSCA_RADIOMODEM_AUX_GPIO17,
    PHSCA_RADIOMODEM_AUX_GPIO18,
    PHSCA_RADIOMODEM_AUX_GPIO19,
    PHSCA_RADIOMODEM_AUX_GPIO20,
    PHSCA_RADIOMODEM_AUX_GPIO21,
    PHSCA_RADIOMODEM_AUX_GPIO22,
    PHSCA_RADIOMODEM_AUX_GPIO23,
    PHSCA_RADIOMODEM_AUX_GPIO24,
    PHSCA_RADIOMODEM_AUX_GPIO25,
    PHSCA_RADIOMODEM_AUX_GPIO26,
    PHSCA_RADIOMODEM_AUX_GPIO27,
    PHSCA_RADIOMODEM_AUX_GPIO28,
    PHSCA_RADIOMODEM_AUX_GPIO29,
    PHSCA_RADIOMODEM_AUX_GPIO30,
    PHSCA_RADIOMODEM_AUX_GPIO31,
    PHSCA_RADIOMODEM_AUX_GPIO_MAX
} phscaRadioModem_AuxGpio_t;

/**
 * Defines a component configuration
 */
typedef struct __PACKED phscaRadioModem_ComponentCfg_e
{
    /** If component is enabled. */
    uint8_t enable;
    /** Time to wait in us after switching on the component until is fully functional. */
    uint16_t t_on;
    /** Time to wait in us after switching off the component until it's fully closed. */
    uint16_t t_off;
} phscaRadioModem_ComponentCfg_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaRadioModem_ComponentCfg_t) == 5u, "sizeof(phscaRadioModem_ComponentCfg_t) must be exactly 5 bytes.");

/* Functions declarations */

/**
 * Initiate a reset of the Radio Modem. Depending on the selected mode, performs a hard (physical), hard or soft
 * software reset.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function. The only exception where the connection is not required is, if the
 * function is called with reset mode set to #PHSCA_RADIOMODEM_RESET_HARD_PHYSICAL option as this is going directly over
 * the physical reset line.
 *
 * @param[in] mode The type of the reset mode to be performed.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if @p mode has an invalid value.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemUtils_Reset(phscaRadioModem_Reset_t const mode);

/**
 * Get the software version information of the Host Radio Modem Library and Radio Modem firmware.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 *
 * @param[out] pData Pointer to buffer where the version information will be stored. The version format is in ASCII and
 * is returned in the following order:
 * - xxxx.yyyy.zzzz-[dev/rel/drt]-[Git short Commit ID - 7] null terminated \0 for Host Radio Modem Library software
 *   version information
 * - xxxx.yyyy.zzzz-[dev/rel/drt]-[Git short Commit ID - 7] null terminated \0 for Radio Modem firmware version
 *   information
 * - xxxx.yyyy null terminated \0 for Radio Modem hardware version information.
 * @param[in,out] pLength The pointer to the length of @p pData buffer:
 * - at entry this value represents the size of the @p pData buffer. The minimum size of the buffer must be 64 bytes,
 *   as this is the size of the combined version informations.
 * - at return the pointer is updated to the number of bytes that were written to the buffer as version information.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER
 * -- if @p pLength or @p pData are a null pointer,
 * -- if value of @p pLength is invalid.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemUtils_GetVersion(uint8_t *const pData, uint32_t *const pLength);

/**
 * Get the Radio Modem Hardware ID.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 *
 * @param[out] pData Pointer to buffer where the hardware ID data will be stored. The version format is in ASCII.
 * @param[in,out] pLength The pointer to the length of @p pData buffer:
 * - at entry this value represents the size of the @p pData buffer. The minimum size of the buffer must be 8 bytes.
 * - at return the pointer is updated to the number of bytes that were written to the buffer as hardware ID data.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER
 * -- if @p pLength or @p pData are a null pointer,
 * -- if value of @p pLength is invalid.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemUtils_GetHardwareID(uint8_t *const pData, uint8_t *const pLength);

/**
 * Get the supported Radio Protocol stacks.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 *
 * @param[out] pSupportedProtocols Contains the number of supported protocol (minimum 1 up to 16) and for each protocol
 * associated data is encoded in ASCII string format (up to 16 bytes).
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if @p pSupportedProtocols is a null pointer.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemUtils_GetSupportedProtocols(
    phscaRadioModem_SupportedProtocols_t *const pSupportedProtocols);

/**
 * Get the internal temperature of the Radio Modem integrated circuit.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - The temperature value is returned as a multiple of 10. For example, if the function returns the value 325 that
 * needs to be divided by 10 to get an actual degrees Celsius value of 32,5.
 *
 * @param[out] pTemperature Pointer which at return contains temperature information in Celsius. The value needs to be
 * divided by 10 in a float or double type to get the actual value.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if @p pTemperature is a NULL pointer.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemUtils_GetTemperature(int16_t *const pTemperature);

/**
 * Get the battery voltage information.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - Precondition: One of the Radio stack modes must be set by calling the SetMode function.
 *
 * @param[out] pVoltage Returns the battery voltage. This value is 0 in the following cases:
 *  - @p mode is @ref PHSCA_RADIOMODEM_VOLTAGE_MEASUREMENT_DURING_TX but measurement during Tx is not enabled. See
 * @ref phscaRadioModemUtils_MeasureBatteryVoltageDuringTx.
 *  - @p mode is @ref PHSCA_RADIOMODEM_VOLTAGE_MEASUREMENT_DURING_TX but there was no Tx operation was triggered.
 * @param[in] mode Defines the time for which the voltage measurement will be returned.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if @p pVoltage is a null pointer.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemUtils_GetBatteryVoltage(
    uint16_t *const pVoltage, phscaRadioModem_VoltageMeasurement_t const mode);

/**
 * Enable or disable the battery voltage measurement during TX operation. See
 * @ref phscaRadioModemUtils_GetBatteryVoltage to get the measurement result.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 *
 * @param[in] enable True to enable measurement during Tx, false to disable. Disabled by default.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 * miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemUtils_MeasureBatteryVoltageDuringTx(bool const enable);

/**
 * Activate the flash loader. The current application is NOT erased, a reset is triggered and the Radio Modem device
 * will unconditionally enter the flash loader mode and wait for a new application to be downloaded.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 *
 * @param[in] activation Tells if default flash loader should be initiated or
 * flash loader recovery sequence.
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if @p activation is invalid.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemUtils_ActivateFlashLoader(phscaRadioModem_ActivateFlash_t const activation);

/**
 * Set the system to a selected power mode.
 *
 * Note:
 * - Precondition: Host must be initialized by calling the @ref phscaRadioModemCommon_Init function.
 * - Precondition: A connection must be established with the Radio Modem by calling the
 * @ref phscaRadioModemCommon_Connect function.
 * - To wake up the device from #PHSCA_RADIOMODEM_POWERMODE_STANDBY any function can be used.
 * - To wake the device from #PHSCA_RADIOMODEM_POWERMODE_POWER_OFF use the @ref phscaRadioModemCommon_Connect function.
 * The appropriate SetMode function must be called after this mode before resuming any radio communication.
 *
 * @param[in] mode The type of the power mode.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if @p mode has an invalid value.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemUtils_SetPowerMode(phscaRadioModem_PowerMode_t const mode);

/**
 * Sets an external port.
 *
 * Note:
 * - As a precondition the Host must be previously initialized by successfully calling the
 * @ref phscaRadioModemCommon_Init function.
 * - Additionally a connection must be established previously with the Radio Modem by successfully calling the
 * @ref phscaRadioModemCommon_Connect function.
 *
 * @param[in] auxGpio The GPIO to set.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_OPERATION If @p auxGpio refers to a pin for a component which is in use. See
 * @ref phscaRadioModemUtils_GetBoardCfg for details.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if @p auxGpio has an invalid value.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemUtils_SetPort(phscaRadioModem_AuxGpio_t const auxGpio);

/**
 * Clears an external port.
 *
 * Note:
 * - As a precondition the Host must be previously initialized by successfully calling the
 * @ref phscaRadioModemCommon_Init function.
 * - Additionally a connection must be established previously with the Radio Modem by successfully calling the
 * @ref phscaRadioModemCommon_Connect function.
 *
 * @param[in] auxGpio The GPIO to clear.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_OPERATION if @p auxGpio refers to a pin for a component which is in use. See
 * @ref phscaRadioModemUtils_GetBoardCfg for details.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if @p auxGpio has an invalid value.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemUtils_ClearPort(phscaRadioModem_AuxGpio_t const auxGpio);

/**
 * Sets the unused ports to the given state.
 *
 * Note: As a precondition the Host must be previously initialized by successfully calling the
 * @ref phscaRadioModemCommon_Init function. Additionally a connection must be established previously with the Radio
 * Modem by successfully calling the @ref phscaRadioModemCommon_Connect function.
 *
 * @param[in] portState The state to be used for all unused ports.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if @p portState has an invalid value.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemUtils_SetUnusedPorts(phscaRadioModem_PortState_t const portState);

/**
 * Toggles a gpio pin for the given radio operation. For TX operation
 * the pin will be set when transmissions starts and will be cleared
 * when transmission is completed. The same applies for RX operation
 * where the pin is set when the receiver is ready to receive and will
 * be cleared when reception is completed or aborted. Only one GPIO pin
 * can be associated with TX, and one with RX operation (multiple pins
 * cannot be toggled on the same RF operation).
 * @note The @p auxGpio is cleared when the function is called.
 *
 * Note: As a precondition the Host must be previously initialized by successfully calling the
 * @ref phscaRadioModemCommon_Init function. Additionally a connection must be established previously with the Radio
 * Modem by successfully calling the @ref phscaRadioModemCommon_Connect function.
 *
 * @param[in] auxGpio The GPIO which should be toggled. GPIO is set to high during Radio operation and reset to low
 * after operation is finished.
 * @param[in] mode The RF mode when the @p auxGpio should be toggled.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_OPERATION if @p auxGpio refers to a pin for a component which is in use. See
 * @ref phscaRadioModemUtils_GetBoardCfg for details.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER if @p auxGpio or @p
 * mode has an invalid value.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemUtils_TogglePortDuringRFOperation(
    phscaRadioModem_AuxGpio_t const auxGpio, phscaRadioModem_OperatingMode_t const mode);

/**
 * Returns the board configuration.
 *
 * Note:
 * - As a precondition the Host must be previously initialized by successfully calling the
 * @ref phscaRadioModemCommon_Init function.
 * - Additionally a connection must be established previously with the Radio Modem by successfully calling the
 * @ref phscaRadioModemCommon_Connect function.
 *
 * @param[in] component The component for which the board configuration should be returned.
 * @param[out] pComponentCfg The memory to store the component's configuration for the desired @p component.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER
 * -- if @p pComponentCfg == NULL,
 * -- if @p component >= PHSCA_RADIOMODEM_RF_COMPONENTS_MAX.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemUtils_GetBoardCfg(
    phscaRadioModem_Component_t const component, phscaRadioModem_ComponentCfg_t *const pComponentCfg);

/**
 * Sets the board configuration. The configuration is stored in NV memory.
 *
 * Note:
 * - As a precondition the Host must be previously initialized by successfully calling the
 * @ref phscaRadioModemCommon_Init function.
 * - Additionally a connection must be established previously with the Radio Modem by successfully calling the
 * @ref phscaRadioModemCommon_Connect function.
 *
 * @param[in] component The component for which the board configuration should be set.
 * @param[in] pComponentCfg Buffer containing component configuration which should be set.
 * Maximum value that can be set for parameters t_on and t_off is 32768 for each component.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER
 * -- if @p pComponentCfg == NULL,
 * -- if @p component >= PHSCA_RADIOMODEM_RF_COMPONENTS_MAX.
 * -- if @p pComponentCfg contains setting for t_on or t_off parameters greater then maximum allowed (32768).
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED if a connection with the Radio Modem could not be established due to version
 *   miss-match.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR in case of internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemUtils_SetBoardCfg(
    phscaRadioModem_Component_t const component, phscaRadioModem_ComponentCfg_t const *const pComponentCfg);

#endif /* PHSCA_RADIOMODEM_UTILS_H_ */
