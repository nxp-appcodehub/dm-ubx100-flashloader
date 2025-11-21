/*
 * Copyright 2023-2024 NXP
 *
 * NXP Proprietary. This software is owned or controlled by NXP and may only
 * be used strictly in accordance with the applicable license terms. By
 * expressly accepting such terms or by downloading, installing, activating
 * and/or otherwise using the software, you are agreeing that you have read,
 * and that you agree to comply with and are bound by, such license terms.  If
 * you do not agree to be bound by the applicable license terms, then you may
 * not retain, install, activate or otherwise use the software.
 */

#ifndef PHSCA_UTILS_ASSERT_H_

#define PHSCA_UTILS_ASSERT_H_ 1

/**
 * This file contains all Utility related functions.
 */

/* Included Files */
#ifdef UNIT_TEST
    #include <stdint.h>

    #include <cmsis_gcc.h>
#else
    #include <cmsis_compiler.h>
#endif

/* Macros definitions */

#if !defined(UNIT_TEST) && !defined(PYWRAPPER)
    /**
     * @brief Creates a static (compile-time) assertion.
     *
     * @param[in] expr is a constant (compile-time) expression to be asserted.
     * @param[in] msg is a string literal documenting the static assertion.
     */
    #define PHSCA_UTILS_ASSERT_STATIC(expr, msg) __extension__ _Static_assert((expr), "" msg "")
#else
    #define PHSCA_UTILS_ASSERT_STATIC(expr, msg)
#endif

/* Types definitions */

/* Data declarations */

/* Functions declarations */

#endif /* PHSCA_UTILS_ASSERT_H_ */
