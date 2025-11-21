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

#ifndef PHSCA_TIMER_CONFIG_H_

#define PHSCA_TIMER_CONFIG_H_ 1

/**
 * This file contains all Timer module related configurations.
 */

/* Included Files */
#ifdef UNIT_TEST
    #include "fsl_clock_Fake.h"
    #include "fsl_ctimer_Fake.h"
#else
    #include "fsl_clock.h"
    #include "fsl_ctimer.h"
#endif
/* Macros definitions */

/** Timer peripheral clock source */
#define PHSCA_TIMER_CLK          kPLL0_to_CTIMER4

/** Timer peripheral in use by Timer module */
#define PHSCA_TIMER              CTIMER4

/** Timer clock divider name */
#define PHSCA_TIMER_CLK_DIV_NAME kCLOCK_DivCtimer4Clk

/** Timer clock divider. Be careful with this value! Timer has issue if
 *  working on higher frequencies. Keep timer CLK up to 1MHz resolution
 *  after division. */
#define PHSCA_TIMER_CLK_DIV      150u

/** Timer match register */
#define PHSCA_TIMER_MATCH        kCTIMER_Match_0

/* Types definitions */

/* Data declarations */

/* Functions declarations */

#endif /* PHSCA_TIMER_CONFIG_H_ */
