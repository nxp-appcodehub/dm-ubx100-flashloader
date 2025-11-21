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

#ifndef PHSCA_HAL_SPI_H_

#define PHSCA_HAL_SPI_H_ 1

/**
 * This file contains all SPI related functions.
 */

/* Included Files */
#include <stdint.h>

#include "phscaRadioModemTypes.h"

/* Macros definitions */

/* Types definitions */

/** SPI module status enumeration definition. */
typedef enum phscaSpi_Status_e
{
    /** Status Success */
    PHSCA_SPI_STATUS_SUCCESS           = PHSCA_RADIOMODEM_STATUS_SUCCESS,
    /** Status Invalid parameter */
    PHSCA_SPI_STATUS_INVALID_PARAMETER = PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER,
    /** Status Not Initialized */
    PHSCA_SPI_STATUS_NOT_INITIALIZED   = PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED,
    /** Status Error */
    PHSCA_SPI_STATUS_ERROR             = PHSCA_RADIOMODEM_STATUS_ERROR,
    /** Status Reserved */
    PHSCA_SPI_STATUS_RESERVED          = PHSCA_RADIOMODEM_STATUS_RESERVED
} phscaSpi_Status_t;

/* Data declarations */

/* Functions declarations */

/**
 * Initializes SPI module.
 *
 * @return #PHSCA_SPI_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_SPI_STATUS_ERROR if initialization fails.
 */
phscaSpi_Status_t phscaSpi_Init(void);

/**
 * Function is used to send data via SPI peripheral.
 * @param[in] srcBuffer Buffer which holds data to be send.
 * @param[out] srcBufferSize Size of @p srcBuffer.
 *
 * @return #PHSCA_SPI_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_SPI_STATUS_ERROR if sending action fails. \n
 * #PHSCA_SPI_STATUS_NOT_INITIALIZED if SPI module is not properly initialized. \n
 * #PHSCA_SPI_STATUS_INVALID_PARAMETER if @p srcBuffer is NULL or @p srcBufferSize is 0u.
 */
phscaSpi_Status_t phscaSpi_SendData(uint8_t const *const srcBuffer, uint32_t const srcBufferSize);

/**
 * Function is used to receive data via SPI peripheral.
 * @param[out] dstBuffer Buffer where received data will be stored.
 * @param[in] dstBufferSize Size of @p dstBuffer.
 *
 * @return #PHSCA_SPI_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_SPI_STATUS_ERROR if receiving action fails. \n
 * #PHSCA_SPI_STATUS_NOT_INITIALIZED if SPI module is not properly initialized. \n
 * #PHSCA_SPI_STATUS_INVALID_PARAMETER if @p dstBuffer is NULL or @p dstBufferSize is 0u.
 */
phscaSpi_Status_t phscaSpi_ReceiveData(uint8_t *const dstBuffer, uint32_t const dstBufferSize);

/**
 * Function is used to Send/Receive data via SPI peripheral.
 * @param[in] srcBuffer Buffer which holds data to be send.
 * @param[in] srcBufferSize Size of @p srcBuffer.
 * @param[out] dstBuffer Buffer to place received data.
 * @param[out] dstBufferSize size of @p dstBuffer.
 *
 * @return #PHSCA_SPI_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_SPI_STATUS_ERROR if transceive action fails. \n
 * #PHSCA_SPI_STATUS_NOT_INITIALIZED if SPI module is not properly initialized. \n
 * #PHSCA_SPI_STATUS_INVALID_PARAMETER if some of parameters are invalid.
 */
phscaSpi_Status_t phscaSpi_Transceive(
    uint8_t const *const srcBuffer,
    uint32_t const       srcBufferSize,
    uint8_t *const       dstBuffer,
    uint32_t const       dstBufferSize);

#endif /* PHSCA_HAL_SPI_H_ */
