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

#ifndef PHSCA_HAL_SPI_CONFIG_H_

#define PHSCA_HAL_SPI_CONFIG_H_ 1

/* Included Files */

#ifdef UNIT_TEST
    #include "fsl_clock_Fake.h"
    #include "fsl_port_Fake.h"
    #include "fsl_lpspi_Fake.h"
#else
    #include "fsl_clock.h"
    #include "fsl_port.h"
    #include "fsl_lpspi.h"
#endif

/* Macros definitions */

/** SPI peripheral clock source. */
#define PHSCA_SPI_CLK_FREQ 25000000u

/** SPI baud rate. */
#define PHSCA_SPI_BAUDRATE 2500000u

#if (defined(OM_UBX100_001_REV_A) && (OM_UBX100_001_REV_A == 1)) || \
    (defined(OM_UBX100_001_REV_B) && (OM_UBX100_001_REV_B == 1))
    /** SPI peripheral in use by SPI module. */
    #define PHSCA_SPI              ((LPSPI_Type *)LP_FLEXCOMM6)

    /** SPI CLK ID. */
    #define PHSCA_SPI_CLK_ID       kPLL_DIV_to_FLEXCOMM6

    /** SPI CLK DIV ID. */
    #define PHSCA_SPI_CLK_DIV_ID   kCLOCK_DivFlexcom6Clk

    /** SPI clock. */
    #define PHSCA_SPI_IP_CLK       kCLOCK_Port3

    /** SPI port. */
    #define PHSCA_SPI_PORT         PORT3

    /** SPI SDO pin. */
    #define PHSCA_SPI_SDO          20u

    /** SPI SDO pin alternate function. */
    #define PHSCA_SPI_SDO_ALT_FUNC kPORT_MuxAlt3

    /** SPI SCK pin. */
    #define PHSCA_SPI_SCK          21u

    /** SPI SDO pin alternate function. */
    #define PHSCA_SPI_SCK_ALT_FUNC kPORT_MuxAlt3

    /** SPI SDI pin. */
    #define PHSCA_SPI_SDI          22u

    /** SPI SDO pin alternate function. */
    #define PHSCA_SPI_SDI_ALT_FUNC kPORT_MuxAlt3
#else  // For LID2533 client board.
    /** SPI peripheral in use by SPI module */
    #define PHSCA_SPI              ((LPSPI_Type *)LP_FLEXCOMM1)

    /** SPI CLK ID */
    #define PHSCA_SPI_CLK_ID       kPLL_DIV_to_FLEXCOMM1

    /** SPI CLK DIV ID */
    #define PHSCA_SPI_CLK_DIV_ID   kCLOCK_DivFlexcom1Clk

    /** SPI clock. */
    #define PHSCA_SPI_IP_CLK       kCLOCK_Port0

    /** SPI port. */
    #define PHSCA_SPI_PORT         PORT0

    /** SPI SDO pin. */
    #define PHSCA_SPI_SDO          24u

    /** SPI SDO pin alternate function. */
    #define PHSCA_SPI_SDO_ALT_FUNC kPORT_MuxAlt2

    /** SPI SCK pin. */
    #define PHSCA_SPI_SCK          25u

    /** SPI SDO pin alternate function. */
    #define PHSCA_SPI_SCK_ALT_FUNC kPORT_MuxAlt2

    /** SPI SDI pin. */
    #define PHSCA_SPI_SDI          26u

    /** SPI SDO pin alternate function. */
    #define PHSCA_SPI_SDI_ALT_FUNC kPORT_MuxAlt2
#endif

/* Types definitions */

/* Data declarations */

/* Functions declarations */

#endif /* PHSCA_HAL_SPI_CONFIG_H_ */
