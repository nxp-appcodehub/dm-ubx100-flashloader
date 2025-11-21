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

#include "phscaIrq.h"
#include "phscaIrqConfig_int.h"
#include <stdbool.h>

/* Macros definitions */

/** Interrupt Select (IRQS) mask: mask bits to zero which are setting */
#define PHSCA_IRQ_GPIO_ICR_IRQS_MASK  0x00100000u

/** Interrupt Select (IRQS) offset in Interrupt Control Register (ICR) */
#define PHSCA_IRQ_GPIO_ICR_IRQS_SHIFT 20u

#define PHSCA_IRQ_GPIO_ICR_IRQS(x)    ((x << PHSCA_IRQ_GPIO_ICR_IRQS_SHIFT) & PHSCA_IRQ_GPIO_ICR_IRQS_MASK)

/** Interrupt Status Flag (ISF) mask: mask bits to zero which are setting
 *  0b0..Configured interrupt is not detected.
 *  0b1..Configured interrupt is detected.
 *  	 The flag remains set until a logic 1 is written to the flag.
 *  	 If the pin is configured for a level sensitive interrupt,
 *  	 and the pin remains asserted, then the flag is set again
 *  	 immediately after it is cleared.
 */
#define PHSCA_IRQ_GPIO_ICR_ISF_MASK   0x01000000u

/** Interrupt Status Flag (ISF) offset in Interrupt Control Register (ICR) */
#define PHSCA_IRQ_GPIO_ICR_ISF_SHIFT  24u

#define PHSCA_IRQ_GPIO_ICR_ISF(x)     ((x << PHSCA_IRQ_GPIO_ICR_ISF_SHIFT) & PHSCA_IRQ_GPIO_ICR_ISF_MASK)

#ifdef STATIC
    #undef STATIC
#endif
#ifdef UNIT_TEST
    #define STATIC
#else
    #define STATIC static
#endif

/* Types definitions */

/* Data declarations */

/** Shows if IRQ is enabled on configured pin */
STATIC bool isIrqEnabled                     = false;

/** Global variable to store the callback function */
STATIC phscaIrq_callback_t interruptCallback = NULL;

/* Functions definitions */

phscaIrq_Status_t phscaIrq_Enable(void)
{
    phscaIrq_Status_t status = PHSCA_IRQ_STATUS_ERROR;
    if (false == isIrqEnabled)
    {
        GPIO_Type *const gpioHandle = PHSCA_IRQ_GPIO_BASE;

        // Set pin interrupt configuration
        gpioHandle->ICR[PHSCA_IRQ_GPIO_PIN] &= ~(PHSCA_IRQ_GPIO_ICR_IRQS_MASK | PHSCA_IRQ_GPIO_ICR_ISF_MASK);
        gpioHandle->ICR[PHSCA_IRQ_GPIO_PIN] |= PHSCA_IRQ_GPIO_ICR_IRQS(PHSCA_IRQ_ICRPIN_IRQS_irqs0);

        // Configure interrupt trigger
        GPIO_SetPinInterruptConfig(gpioHandle, PHSCA_IRQ_GPIO_PIN, PHSCA_IRQ_TRIGGER);

        uint32_t mask       = 1u << PHSCA_IRQ_GPIO_PIN;

        // Clears GPIO pin interrupt status flags
        gpioHandle->ISFR[0] = mask;

        GPIO_PinClearInterruptFlag(PHSCA_IRQ_GPIO_BASE, PHSCA_IRQ_GPIO_PIN);
        IRQ_ClearPendingIRQ(PHSCA_IRQ_NUM_IN_NVIC);

        // Enable interrupt
        status_t irqStatus = EnableIRQ(PHSCA_IRQ_NUM_IN_NVIC);

        if (kStatus_Success == irqStatus)
        {
            isIrqEnabled = true;
            status       = PHSCA_IRQ_STATUS_SUCCESS;
        }
    }
    else
    {
        status = PHSCA_IRQ_STATUS_SUCCESS;
    }

    return status;
}

phscaIrq_Status_t phscaIrq_Disable(void)
{
    phscaIrq_Status_t status = PHSCA_IRQ_STATUS_ERROR;

    if (true == isIrqEnabled)
    {
        // Disable Interrupt Status Flag by writing 0000b in IRQC field of ICR register
        GPIO_SetPinInterruptConfig(PHSCA_IRQ_GPIO_BASE, PHSCA_IRQ_GPIO_PIN, kGPIO_InterruptStatusFlagDisabled);

        // Disable IRQ in NVIC
        status_t irqStatus = DisableIRQ(PHSCA_IRQ_NUM_IN_NVIC);
        if (kStatus_Success == irqStatus)
        {
            isIrqEnabled = false;
            status       = PHSCA_IRQ_STATUS_SUCCESS;
        }
    }
    else
    {
        status = PHSCA_IRQ_STATUS_SUCCESS;
    }

    return status;
}

phscaIrq_Status_t phscaIrq_RegisterCallback(phscaIrq_callback_t callback)
{
    interruptCallback = callback;

    return PHSCA_IRQ_STATUS_SUCCESS;
}

/**
 * Interrupt service fuction triggered when falling edge detected on PHSCA_IRQ_GPIO_PIN and IRQ is enabled
 */
void PHSCA_IRQ_ISR_HANDLER(void)
{
#if (defined(FSL_FEATURE_PORT_HAS_NO_INTERRUPT) && FSL_FEATURE_PORT_HAS_NO_INTERRUPT)
    // Clear external interrupt flag
    GPIO_GpioClearInterruptFlags(PHSCA_IRQ_GPIO_BASE, 1u << PHSCA_IRQ_GPIO_PIN);
#else
    // Clear external interrupt flag
    GPIO_PortClearInterruptFlags(PHSCA_IRQ_GPIO_BASE, 1U << PHSCA_IRQ_GPIO_PIN);
#endif

    // Check if callback is registered
    if (NULL != interruptCallback)
    {
        // Call the registered callback function
        interruptCallback();
    }
}
