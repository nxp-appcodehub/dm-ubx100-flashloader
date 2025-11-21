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

/** @brief Implementation of commonly used function accross Operation Groups. */

/* Included Files */
#include <stdbool.h>

#include "phscaGpio.h"
#include "phscaSpiConfig_int.h"
#include "phscaSpi.h"

/* Macros definitions */

#ifdef STATIC
    #undef STATIC
#endif

#ifdef UNIT_TEST
    #define STATIC
#else
    #define STATIC static
#endif

/** Input Buffer Enable: Enables */
#define PHSCA_SPI_IBE_1 0x01u

/** Input buffer enable */
#define PHSCA_SPI_INPUT_BUFFER_ENABLE(PORT, PIN_NUM)         \
    {                                                        \
        /* Mask bits to zero which are setting */            \
        PORT->PCR[PIN_NUM] &= (~(PORT_PCR_IBE_MASK));        \
                                                             \
        /* Input Buffer Enable: Enables. */                  \
        PORT->PCR[PIN_NUM] |= PORT_PCR_IBE(PHSCA_SPI_IBE_1); \
    }

/* Types definitions */

/* Data declarations */

/** Shows if SPI module has been initialized */
STATIC bool isSpiInitialized = false;

/* Functions definitions */

/**
 * Initializes GPIOs used by SPI peripheral.
 */
STATIC void phscaSpi_InitPort(void)
{
    /* Enables the clock for PORT0 controller: Enables clock */
    CLOCK_EnableClock(PHSCA_SPI_IP_CLK);

    /* PORT0_24 (pin B6) is configured as FC1_P0 */
    PORT_SetPinMux(PHSCA_SPI_PORT, PHSCA_SPI_SDO, PHSCA_SPI_SDO_ALT_FUNC);

    /** Enable buffer for SDO pin */
    PHSCA_SPI_INPUT_BUFFER_ENABLE(PHSCA_SPI_PORT, PHSCA_SPI_SDO);

    /* PORT0_26 (pin F10) is configured as SDI */
    PORT_SetPinMux(PHSCA_SPI_PORT, PHSCA_SPI_SDI, PHSCA_SPI_SDI_ALT_FUNC);

    /** Enable buffer for SDI pin */
    PHSCA_SPI_INPUT_BUFFER_ENABLE(PHSCA_SPI_PORT, PHSCA_SPI_SDI);

    /* PORT0_25 (pin A6) is configured as FC1_P1 */
    PORT_SetPinMux(PHSCA_SPI_PORT, PHSCA_SPI_SCK, PHSCA_SPI_SCK_ALT_FUNC);

    /** Enable buffer for SCK pin */
    PHSCA_SPI_INPUT_BUFFER_ENABLE(PHSCA_SPI_PORT, PHSCA_SPI_SCK);
}

phscaSpi_Status_t phscaSpi_Init(void)
{
    phscaSpi_Status_t status = PHSCA_SPI_STATUS_ERROR;

    if (false == isSpiInitialized)
    {
        phscaSpi_InitPort();

        /*!< Switch FLEXCOMM to PLL_DIV */
        CLOCK_AttachClk(PHSCA_SPI_CLK_ID);
        /*!< Set FLEXCOMMCLKDIV divider to value 1 */
        CLOCK_SetClkDiv(PHSCA_SPI_CLK_DIV_ID, 1U);

        lpspi_master_config_t const config = {
            .baudRate                      = PHSCA_SPI_BAUDRATE,
            .bitsPerFrame                  = 8u,
            .cpol                          = kLPSPI_ClockPolarityActiveHigh,
            .cpha                          = kLPSPI_ClockPhaseFirstEdge,
            .direction                     = kLPSPI_MsbFirst,
            .pcsToSckDelayInNanoSec        = 50UL,
            .lastSckToPcsDelayInNanoSec    = 50UL,
            .betweenTransferDelayInNanoSec = 250UL,
            .whichPcs                      = kLPSPI_Pcs0,
            .pcsActiveHighOrLow            = kLPSPI_PcsActiveLow,
            .pinCfg                        = kLPSPI_SdiInSdoOut,
            .dataOutConfig                 = kLpspiDataOutRetained};

        LPSPI_MasterInit(PHSCA_SPI, &config, PHSCA_SPI_CLK_FREQ);

        isSpiInitialized = true;

        status           = PHSCA_SPI_STATUS_SUCCESS;
    }

    return status;
}

phscaSpi_Status_t phscaSpi_SendData(uint8_t const *const srcBuffer, uint32_t const srcBufferSize)
{
    phscaSpi_Status_t spiStatus = PHSCA_SPI_STATUS_NOT_INITIALIZED;

    if ((NULL == srcBuffer) || (0u == srcBufferSize))
    {
        return PHSCA_SPI_STATUS_INVALID_PARAMETER;
    }

    if (true == isSpiInitialized)
    {
        spiStatus               = PHSCA_SPI_STATUS_ERROR;

        status_t         status = kStatus_Fail;
        lpspi_transfer_t transferConfig;

        transferConfig.txData      = (uint8_t *)srcBuffer;
        transferConfig.rxData      = (uint8_t *)NULL;
        transferConfig.dataSize    = (size_t)srcBufferSize;
        transferConfig.configFlags = kLPSPI_MasterPcs0;

        status                     = LPSPI_MasterTransferBlocking(PHSCA_SPI, &transferConfig);

        if (kStatus_Success == status)
        {
            spiStatus = PHSCA_SPI_STATUS_SUCCESS;
        }
    }

    return spiStatus;
}

phscaSpi_Status_t phscaSpi_ReceiveData(uint8_t *const dstBuffer, uint32_t const dstBufferSize)
{
    phscaSpi_Status_t spiStatus = PHSCA_SPI_STATUS_NOT_INITIALIZED;

    if ((NULL == dstBuffer) || (0u == dstBufferSize))
    {
        return PHSCA_SPI_STATUS_INVALID_PARAMETER;
    }

    if (true == isSpiInitialized)
    {
        spiStatus               = PHSCA_SPI_STATUS_ERROR;

        status_t         status = kStatus_Fail;
        lpspi_transfer_t transferConfig;

        transferConfig.txData      = (uint8_t *)NULL;
        transferConfig.rxData      = (uint8_t *)dstBuffer;
        transferConfig.dataSize    = (size_t)dstBufferSize;
        transferConfig.configFlags = kLPSPI_MasterPcs0;

        status                     = LPSPI_MasterTransferBlocking(PHSCA_SPI, &transferConfig);

        if (kStatus_Success == status)
        {
            spiStatus = PHSCA_SPI_STATUS_SUCCESS;
        }
    }

    return spiStatus;
}

phscaSpi_Status_t phscaSpi_Transceive(
    uint8_t const *const srcBuffer,
    uint32_t const       srcBufferSize,
    uint8_t *const       dstBuffer,
    uint32_t const       dstBufferSize)
{
    phscaSpi_Status_t spiStatus = PHSCA_SPI_STATUS_NOT_INITIALIZED;

    if ((NULL == srcBuffer) || (0u == srcBufferSize) || (NULL == dstBuffer) || (0u == dstBufferSize) ||
        (srcBuffer == dstBuffer) || (srcBufferSize != dstBufferSize))
    {
        return PHSCA_SPI_STATUS_INVALID_PARAMETER;
    }

    if (true == isSpiInitialized)
    {
        status_t         status = kStatus_Fail;
        lpspi_transfer_t transferConfig;

        transferConfig.txData      = (uint8_t *)srcBuffer;
        transferConfig.rxData      = (uint8_t *)dstBuffer;
        transferConfig.dataSize    = (size_t)dstBufferSize;
        transferConfig.configFlags = kLPSPI_MasterPcs0 | kLPSPI_MasterPcsContinuous;

        status                     = LPSPI_MasterTransferBlocking(PHSCA_SPI, &transferConfig);

        if (kStatus_Success == status)
        {
            spiStatus = PHSCA_SPI_STATUS_SUCCESS;
        }
        else
        {
            spiStatus = PHSCA_SPI_STATUS_ERROR;
        }
    }

    return spiStatus;
}
