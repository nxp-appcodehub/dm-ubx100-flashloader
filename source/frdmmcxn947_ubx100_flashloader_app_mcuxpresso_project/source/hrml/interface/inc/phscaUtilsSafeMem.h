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

#ifndef PHSCA_UTILS_SAFEMEM_H_

#define PHSCA_UTILS_SAFEMEM_H_ 1

/**
 * This file contains all Utility related functions.
 */

/* Included Files */
#include <stdint.h>

#include "phscaUtilsTypes.h"

/* Macros definitions */

/* Types definitions */

/* Data declarations */

/* Functions declarations */

/**
 * Function is used to set specific memory chunk with provided byte value.
 *
 * @param[out] dstBuffer Destination memory buffer (buffer to be set)
 * @param[in] dstBuffSize Destination buffer size
 * @param[in] setValue Value to be set
 * @param[in] setSize Amount of memory locations of destination buffer
 * to be set.
 *
 * @return PHSCA_UTILS_STATUS_SUCCESS if call successful, otherwise
 * PHSCA_UTILS_STATUS_INVALID_PARAMETER if some of parameters are not valid,
 * PHSCA_UTILS_STATUS_INVALID_OPERATION if not allowed operation reached.
 */
phscaUtils_Status_t phscaUtilsSafeMem_Set(
    uint8_t *const dstBuffer, uint32_t const dstBuffSize, uint8_t const setValue, uint32_t const setSize);

/**
 * Function is used to copy data from source memory buffer to destination
 * memory buffer.
 *
 * @param[out] dstBuffer Destination memory buffer
 * @param[in] dstBuffSize Destination buffer size
 * @param[in] srcBuffer Source memory buffer
 * @param[in] srcBuffSize Source buffer size
 * @param[in] copySize Amount of memory locations of source buffer
 * to be copied to destination buffer.
 *
 * @return PHSCA_UTILS_STATUS_SUCCESS if call successful, otherwise
 * PHSCA_UTILS_STATUS_INVALID_PARAMETER if some of parameters are not valid,
 * PHSCA_UTILS_STATUS_INVALID_OPERATION if not allowed operation is reached.
 */
phscaUtils_Status_t phscaUtilsSafeMem_Copy(
    uint8_t *const       dstBuffer,
    uint32_t const       dstBuffSize,
    uint8_t const *const srcBuffer,
    uint32_t const       srcBuffSize,
    uint32_t const       copySize);

#endif /* PHSCA_UTILS_SAFEMEM_H_ */
