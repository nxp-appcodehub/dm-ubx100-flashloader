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

#ifndef PHSCA_GPIO_CONFIG_H_

#define PHSCA_GPIO_CONFIG_H_ 1

/* Included Files */

#ifdef UNIT_TEST
    #include "fsl_gpio_Fake.h"
#endif

/* Macros definitions */

/* GPIO base address, port and pin number used for IRQ_N pin configuration. */
#if defined(OM_UBX100_001_REV_A) && (OM_UBX100_001_REV_A == 1)
    #define PHSCA_GPIO_IRQ_N_GPIO_BASE GPIO3
    #define PHSCA_GPIO_IRQ_N_PORT_BASE PORT3
    #define PHSCA_GPIO_IRQ_N_PIN       19u
#elif defined(OM_UBX100_001_REV_B) && (OM_UBX100_001_REV_B == 1)
    #define PHSCA_GPIO_IRQ_N_GPIO_BASE GPIO5
    #define PHSCA_GPIO_IRQ_N_PORT_BASE PORT5
    #define PHSCA_GPIO_IRQ_N_PIN       7u
#else
    // For LID2533 client board.
    #define PHSCA_GPIO_IRQ_N_GPIO_BASE GPIO0
    #define PHSCA_GPIO_IRQ_N_PORT_BASE PORT0
    #define PHSCA_GPIO_IRQ_N_PIN       27u
#endif

/* GPIO base address, port and pin number used for RDY_N pin configuration. */
#if (defined(OM_UBX100_001_REV_A) && (OM_UBX100_001_REV_A == 1))
    #define PHSCA_GPIO_RDY_N_GPIO_BASE GPIO5
    #define PHSCA_GPIO_RDY_N_PORT_BASE PORT5
    #define PHSCA_GPIO_RDY_N_PIN       7u
#elif defined(OM_UBX100_001_REV_B) && (OM_UBX100_001_REV_B == 1)
    #define PHSCA_GPIO_RDY_N_GPIO_BASE GPIO3
    #define PHSCA_GPIO_RDY_N_PORT_BASE PORT3
    #define PHSCA_GPIO_RDY_N_PIN       19u
#else
    // For LID2533 client board.
    #define PHSCA_GPIO_RDY_N_GPIO_BASE GPIO0
    #define PHSCA_GPIO_RDY_N_PORT_BASE PORT0
    #define PHSCA_GPIO_RDY_N_PIN       10u
#endif

/* GPIO base address, port and pin number used for CS_N pin configuration. */
#if (defined(OM_UBX100_001_REV_A) && (OM_UBX100_001_REV_A == 1)) || \
    (defined(OM_UBX100_001_REV_B) && (OM_UBX100_001_REV_B == 1))
    #define PHSCA_GPIO_CS_N_GPIO_BASE GPIO3
    #define PHSCA_GPIO_CS_N_PORT_BASE PORT3
    #define PHSCA_GPIO_CS_N_PIN       23u
#else
    // For LID2533 client board.
    #define PHSCA_GPIO_CS_N_GPIO_BASE GPIO4
    #define PHSCA_GPIO_CS_N_PORT_BASE PORT4
    #define PHSCA_GPIO_CS_N_PIN       0u
#endif

/* GPIO base address, port and pin number used for RST_N pin configuration. */
#if (defined(OM_UBX100_001_REV_A) && (OM_UBX100_001_REV_A == 1)) || \
    (defined(OM_UBX100_001_REV_B) && (OM_UBX100_001_REV_B == 1))
    #define PHSCA_GPIO_RST_N_GPIO_BASE GPIO1
    #define PHSCA_GPIO_RST_N_PORT_BASE PORT1
    #define PHSCA_GPIO_RST_N_PIN       3u
#else
    // For LID2533 client board.
    #define PHSCA_GPIO_RST_N_GPIO_BASE GPIO1
    #define PHSCA_GPIO_RST_N_PORT_BASE PORT1
    #define PHSCA_GPIO_RST_N_PIN       23u
#endif

/* Types definitions */

/* Data declarations */

/* Functions declarations */

#endif /* PHSCA_GPIO_CONFIG_H_ */
