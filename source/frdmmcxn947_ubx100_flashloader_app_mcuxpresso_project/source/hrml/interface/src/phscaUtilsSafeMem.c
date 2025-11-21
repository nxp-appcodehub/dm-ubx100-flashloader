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
#include <stddef.h>
#include <string.h>

#include "phscaUtilsSafeMem.h"

/* Macros definitions */

/* Types definitions */

/* Data declarations */

/* Functions definitions */

phscaUtils_Status_t phscaUtilsSafeMem_Set(
    uint8_t *const dstBuffer, uint32_t const dstBuffSize, uint8_t const setValue, uint32_t const setSize)
{
    phscaUtils_Status_t status = PHSCA_UTILS_STATUS_ERROR;

    if ((NULL == dstBuffer) || (0ul == dstBuffSize) || (0ul == setSize))
    {
        status = PHSCA_UTILS_STATUS_INVALID_PARAMETER;
    }
    else
    {
        if (dstBuffSize < setSize)
        {
            status = PHSCA_UTILS_STATUS_INVALID_OPERATION;
        }
        else
        {
            (void)memset((void *)dstBuffer, setValue, setSize);

            status = PHSCA_UTILS_STATUS_SUCCESS;
        }
    }

    return status;
}

phscaUtils_Status_t phscaUtilsSafeMem_Copy(
    uint8_t *const       dstBuffer,
    uint32_t const       dstBuffSize,
    uint8_t const *const srcBuffer,
    uint32_t const       srcBuffSize,
    uint32_t const       copySize)
{
    phscaUtils_Status_t status = PHSCA_UTILS_STATUS_ERROR;

    if ((NULL == dstBuffer) || (0ul == dstBuffSize) || (NULL == srcBuffer) || (0ul == srcBuffSize) || (0ul == copySize))
    {
        status = PHSCA_UTILS_STATUS_INVALID_PARAMETER;
    }
    else
    {
        if ((srcBuffSize < copySize) || (dstBuffSize < copySize))
        {
            status = PHSCA_UTILS_STATUS_INVALID_OPERATION;
        }
        else
        {
            (void)memcpy((void *)dstBuffer, (void *)srcBuffer, copySize);

            status = PHSCA_UTILS_STATUS_SUCCESS;
        }
    }

    return status;
}
