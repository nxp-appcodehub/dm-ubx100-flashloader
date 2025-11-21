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

#ifndef PHSCA_IRQ_CONFIG_INT_H_

#define PHSCA_IRQ_CONFIG_INT_H_ 1

/* Included Files */

#include "phscaGpioConfig.h"

#ifdef UNIT_TEST
    #include "fsl_gpio_Fake.h"
    #include "fsl_port_Fake.h"
    #include "fsl_common_arm_Fake.h"
#else
    #include <fsl_gpio.h>
    #include <fsl_common_arm.h>
#endif

/* Macros definitions */

/** GPIO base address used for IRQ_N pin configuration */
#define PHSCA_IRQ_GPIO_BASE         PHSCA_GPIO_IRQ_N_GPIO_BASE

/** Physical pin number corresponding to IRQ_N pin */
#define PHSCA_IRQ_GPIO_PIN          PHSCA_GPIO_IRQ_N_PIN

#define PHSCA_IRQ_TRIGGER           kGPIO_InterruptFallingEdge
/** IRQS - Interrupt Select
 *  0b0..Interrupt/trigger output/DMA request 0.
 *  0b1..Interrupt/trigger output/DMA request 1.
 */
#define PHSCA_IRQ_ICRPIN_IRQS_irqs0 0x00000000u

#if defined(OM_UBX100_001_REV_A) && (OM_UBX100_001_REV_A == 1)
    /** Interrupt number in NVIC: GPIO3 interrupt 0 */
    #define PHSCA_IRQ_NUM_IN_NVIC GPIO30_IRQn

    #define PHSCA_IRQ_ISR_HANDLER GPIO30_IRQHandler
#elif defined(OM_UBX100_001_REV_B) && (OM_UBX100_001_REV_B == 1)
    /** Interrupt number in NVIC: GPIO5 interrupt 0 */
    #define PHSCA_IRQ_NUM_IN_NVIC GPIO50_IRQn

    #define PHSCA_IRQ_ISR_HANDLER GPIO50_IRQHandler
#else
    /** Interrupt number in NVIC: GPIO0 interrupt 0 */
    #define PHSCA_IRQ_NUM_IN_NVIC GPIO00_IRQn

    // @TODO we will not need handler, only for testing, remove in the end
    #define PHSCA_IRQ_ISR_HANDLER GPIO00_IRQHandler
#endif

/* Types definitions */

/* Data declarations */

/* Functions declarations */

#endif /* PHSCA_IRQ_CONFIG_INT_H_ */
