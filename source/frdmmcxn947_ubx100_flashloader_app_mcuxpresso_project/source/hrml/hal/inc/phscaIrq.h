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

#ifndef PHSCA_IRQ_H_

#define PHSCA_IRQ_H_ 1

/**
 * This file contains all IRQ module related functions.
 */

/* Included Files */

#include <stdint.h>
#include "phscaRadioModemTypes.h"

/* Macros definitions */

/* Types definitions */

/**
 * Status codes for the Interrupt (IRQ) APIs. The general status codes values 0-31 are reserved for
 * the IRQ module. Any underlying module status enums shall reuse the same naming stucture and values. The modules
 * shall map per assignment the above mentioned codes.
 *
 * Value of #PHSCA_IRQ_STATUS_RESERVED is reserved to keep the 32 bit size of the enum and shall never be
 * changed.
 *
 * Enumerated values between 0x20 (32u) and 0xFFFFFFFE are free to be used by other underlying module status enums.
 */
typedef enum phscaIrq_Status_e
{
    /** Status Success */
    PHSCA_IRQ_STATUS_SUCCESS        = PHSCA_RADIOMODEM_STATUS_SUCCESS,
    /** General System Error */
    PHSCA_IRQ_STATUS_ERROR          = PHSCA_RADIOMODEM_STATUS_ERROR,
    /** No callback function associated to IRQ */
    PHSCA_IRQ_STATUS_CALLBACK_EMPTY = 33u,
    /** This value is intended to keep the 32 bit size of the enum. Shall never be changed. */
    PHSCA_IRQ_STATUS_RESERVED       = PHSCA_RADIOMODEM_STATUS_RESERVED
} phscaIrq_Status_t;

/* Data declarations */

/* Functions declarations */

/**
 * @brief Enables interrupts on IRQ_N input GPIO line - P0_26 (pin F10) on MCXN947 host board.
 *
 * @return #PHSCA_IRQ_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_IRQ_STATUS_ERROR in case of internal failure.
 */
phscaIrq_Status_t phscaIrq_Enable(void);

/**
 * @brief Disables interrupts on IRQ_N input GPIO line - P0_26 (pin F10) on MCXN947 host board.
 *
 * @return #PHSCA_IRQ_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_IRQ_STATUS_ERROR in case of internal failure.
 */
phscaIrq_Status_t phscaIrq_Disable(void);

/**
 * @brief The callback function of GPIO input line IRQ_N - P0_26 (pin F10) on MCXN947 host board.
 */
typedef void (*phscaIrq_callback_t)(void);

/**
 * @brief Registers a callback function for interrupt event on GPIO input line IRQ_N - P0_26 (pin F10) on MCXN947 host
 * board.
 *
 * @param[in] callback Pointer to function to be executed on interrupt.
 *
 * @return #PHSCA_IRQ_STATUS_SUCCESS if call is successful.
 */
phscaIrq_Status_t phscaIrq_RegisterCallback(phscaIrq_callback_t callback);

#endif /* PHSCA_IRQ_H_ */
