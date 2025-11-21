/*
 * Copyright 2023 NXP
 *
 * NXP Proprietary. This software is owned or controlled by NXP and may only
 * be used strictly in accordance with the applicable license terms. By
 * expressly accepting such terms or by downloading, installing, activating
 * and/or otherwise using the software, you are agreeing that you have read,
 * and that you agree to comply with and are bound by, such license terms.  If
 * you do not agree to be bound by the applicable license terms, then you may
 * not retain, install, activate or otherwise use the software.
 */

#ifndef PHSCA_GPIO_H_

#define PHSCA_GPIO_H_ 1

/**
 * This file contains all GPIO related functions.
 */

/* Included Files */
#include <stdint.h>
#include "phscaRadioModemTypes.h"

/* Macros definitions */

/* Types definitions */

/**
 * Status codes for the General Purpose Input Output (GPIO) APIs. The general status codes values 0-31 are reserved for
 * the GPIO module. Any underlying module status enums shall reuse the same nameing stucture and values. The modules
 * shall map per assignment the above mentioned codes.
 *
 * Value of #PHSCA_GPIO_STATUS_RESERVED is reserved to keep the 32 bit size of the enum and shall never be
 * changed.
 *
 * Enumerated values between 0x20 and 0xFFFFFFFE are free to be used by other underlying module status enums.
 */
typedef enum phscaGpio_Status_e
{
    /** Status Success */
    PHSCA_GPIO_STATUS_SUCCESS               = PHSCA_RADIOMODEM_STATUS_SUCCESS,
    /** Invalid Parameter Error */
    PHSCA_GPIO_STATUS_INVALID_PARAMETER     = PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER,
    /** Peripheral Not Initialized Error */
    PHSCA_GPIO_STATUS_NOT_INITIALIZED       = PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED,
    /** General System Error */
    PHSCA_GPIO_STATUS_ERROR                 = PHSCA_RADIOMODEM_STATUS_ERROR,
    /** Invalid Configuration Error */
    PHSCA_GPIO_STATUS_INVALID_CONFIGURATION = 32u,
    /** This value is intended to keep the 32 bit size of the enum. Shall never be changed. */
    PHSCA_GPIO_STATUS_RESERVED              = PHSCA_RADIOMODEM_STATUS_RESERVED
} phscaGpio_Status_t;

/**
 * General-purpose input/output (GPIO) lines in use.
 */
typedef enum phscaGpio_e
{
    /**
     * Serial Data In on Host side connected to Serial Data Out on Radio Modem side.
     * The signal itself has two phases of operation:
     *
     * 1) Control Phase - functions as interrupt (IRQ_N) - interrupt from Radio Modem to Host,
     * indicating that Radio Modem is requesting data exchange.
     * In this mode, the Radio Modem keeps the line high and when requesting data exchange with Host,
     * pulls the line low. Host, after initialization, has pin where SDI can be routed (multiplexed)
     * and configured as the GPIO input with option to enable interrupt on falling edge.
     *
     * 2) Data Phase - function as SDI - after a successful handshake using CS_N and RDY_N lines,
     * the serial data is transferred from Radio Modem to the Host. The SPI SDI alternative function
     * is selected and Radio Modem drives the line with SPI serial output data and the SPI of the Host
     * samples level of this line to receive serial data.
     */
    PHSCA_GPIO_IRQ_N,
    /**
     * A general-purpose input/output (GPIO) line indicating that the Radio Modem is ready to
     * accept commands from the Host. The Radio Modem signals to the Host that it is ready to
     * accept the clock when the ready line goes low.
     */
    PHSCA_GPIO_RDY_N,
    /**
     * Chip Select signal controlled by Host. Active when line is low. When it goes to low
     * the falling edge indicates to the Radio Modem that the Host wants to perform an
     * SPI exchange.
     */
    PHSCA_GPIO_CS_N,
    /**
     * A general-purpose input/output (GPIO) line controlling the RST_N of the Radio modem (UBX100).
     * This MCU can trigger per this GPIO at any point in time a RST of the UBX100 IC.
     */
    PHSCA_GPIO_RST_N,
    /** Number of enumeration elements. No new element shall be added after this. */
    PHSCA_GPIO_COUNT
} phscaGpio_t;

/**
 * Output level of a GPIO pin (logic 1 or 0).
 */
typedef enum phscaGpio_Level_e
{
    /** The pin is logic 0. */
    PHSCA_GPIO_LEVEL_LOW,
    /** The pin is logic 1. */
    PHSCA_GPIO_LEVEL_HIGH,
    /** Number of enumeration elements. No new element shall be added after this. */
    PHSCA_GPIO_LEVEL_COUNT
} phscaGpio_Level_t;

/**
 * Direction of GPIO pin: input or output
 */
typedef enum phscaGpio_Direction_e
{
    /** The pin is configured as digital input. */
    PHSCA_GPIO_DIRECTION_INPUT,
    /** The pin is configured as digital output. */
    PHSCA_GPIO_DIRECTION_OUTPUT,
    /** Number of enumeration elements. No new element shall be added after this. */
    PHSCA_GPIO_DIRECTION_COUNT
} phscaGpio_Direction_t;

/* Data declarations */

/* Functions declarations */

/**
 * @brief Initialize GPIO pins on MCXN947 host board for Hexagon.
 *
 * @return #PHSCA_GPIO_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_GPIO_STATUS_INVALID_CONFIGURATION if GPIO configuration is invalid.
 */
phscaGpio_Status_t phscaGpio_Init(void);

/**
 * @brief Configures pin direction and initial state.
 * @param[in] pin GPIO pin for which direction is configured.
 * @param[in] direction Direction to be configured.
 * @param[in] level Initial pin level to be configured.
 *
 * @return #PHSCA_GPIO_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_GPIO_STATUS_INVALID_PARAMETER if @p pin or @p direction or @p level are invalid.\n
 * #PHSCA_GPIO_STATUS_NOT_INITIALIZED if GPIO peripheral is not initialized, hence not running.
 */
phscaGpio_Status_t phscaGpio_ConfigurePin(
    phscaGpio_t const pin, phscaGpio_Direction_t const direction, phscaGpio_Level_t const level);

/**
 * @brief Sets high (logic 1) or low (logic 0) level on GPIO pin on MCXN947 host board.
 *
 * @param[in] pin GPIO pin to be driven to the desired level.
 * @param[in] level Desired level (high or low) to drive the @p pin to.
 *
 * @return #PHSCA_GPIO_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_GPIO_STATUS_INVALID_PARAMETER if @p pin has invalid value or @p level has an invalid value.\n
 * #PHSCA_GPIO_STATUS_NOT_INITIALIZED if GPIO peripheral is not initialized, hence not running.\n
 * #PHSCA_GPIO_STATUS_ERROR in case of internal failure.
 */
phscaGpio_Status_t phscaGpio_SetLevel(phscaGpio_t const pin, phscaGpio_Level_t const level);

/**
 * @brief Reads level of GPIO pin on MCXN947 host board.
 *
 * @param[in] pin GPIO pin to read the level from.
 *
 * @pre gpio block is initialized
 * @pre @p pin number is valid
 *
 * @return #PHSCA_GPIO_LEVEL_LOW if the level on @p pin is logic 0.\n
 * #PHSCA_GPIO_LEVEL_HIGH if the level on @p pin is logic 1.\n
 *
 */
phscaGpio_Level_t phscaGpio_GetLevel(phscaGpio_t const pin);

#endif /* PHSCA_GPIO_H_ */
