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

/** @brief Implementation of Transport module */

/* Included Files */
#include "phscaGpio.h"
#include "phscaIrq.h"
#include "phscaMcu.h"
#include "phscaSpi.h"
#include "phscaTimer.h"

#include "phscaTransport.h"

/* Macros definitions */

#ifdef STATIC
    #undef STATIC
#endif

#ifdef UNIT_TEST
    #define STATIC
#else
    #define STATIC static
#endif

/* Types definitions */

/** Blocking request flag clear value */
#define PHSCA_TRANSPORT_BLOCKING_REQ_CLEAR         0x00u
/**  Blocking request flag set value  */
#define PHSCA_TRANSPORT_BLOCKING_REQ_SET           0xFFu
/** Minimal allowed time in microseconds (us) to hold RST_N low before setting it high again. */
#define PHSCA_TRANSPORT_RESET_DURATION_MIN         5u
/** Default time in microseconds (us) to hold RST_N low before setting it high again. */
#define PHSCA_TRANSPORT_RESET_DURATION_DEFAULT     20u
/** Default delay to allow UBX100 to boot up after hard physical reset, in microseconds (us). */
#define PHSCA_TRANSPORT_RESET_BOOTUP_DELAY_DEFAULT 5000u

/* Data declarations */

/* Functions definitions */

/**
 * Function is used to wait until communication interface is ready.
 *
 * @param[in] gpioLevel GPIO pin level which shows when interface is ready.
 * @param[in] timeout Timeout value in microseconds.
 *
 * @return #PHSCA_TRANSPORT_STATUS_SUCCESS if call is successful.\n
 * #PHSCA_TRANSPORT_STATUS_INVALID_PARAMETER if @p gpioLevel is invalid or @p timeout is 0u.\n
 * #PHSCA_TRANSPORT_STATUS_TIMEOUT if timeout occurs.
 */
STATIC phscaTransport_Status_t
    phscaTransport_WaitForInterfaceReady(phscaGpio_Level_t const gpioLevel, uint32_t const timeout)
{
    phscaTransport_Status_t transportStatus = PHSCA_TRANSPORT_STATUS_ERROR;
    phscaTimer_Status_t     timerStatus     = PHSCA_TIMER_STATUS_ERROR;
    phscaGpio_Level_t       currentState    = PHSCA_GPIO_LEVEL_HIGH;

    if ((PHSCA_GPIO_LEVEL_COUNT <= gpioLevel) || (0u == timeout))
    {
        return PHSCA_TRANSPORT_STATUS_INVALID_PARAMETER;
    }

    timerStatus = phscaTimer_Start(timeout);

    if (PHSCA_TIMER_STATUS_SUCCESS != timerStatus)
    {
        return transportStatus;
    }

    do
    {
        currentState = phscaGpio_GetLevel(PHSCA_GPIO_RDY_N);
        timerStatus  = phscaTimer_GetStatus();
    } while ((currentState != gpioLevel) && (PHSCA_TIMER_STATUS_RUNNING == timerStatus));

    timerStatus = phscaTimer_Stop();

    if (PHSCA_TIMER_STATUS_SUCCESS != timerStatus)
    {
        transportStatus = PHSCA_TRANSPORT_STATUS_TIMEOUT;
    }
    else
    {
        transportStatus = PHSCA_TRANSPORT_STATUS_SUCCESS;
    }

    return transportStatus;
}

/**
 * Check if theres is a pending response and ready to be processed.
 *
 * @return If the response is ready returns true, otherwise false.
 */
STATIC bool phscaTransport_IsResponseReady(void)
{
    bool result                = false;

    phscaGpio_Level_t irqLevel = phscaGpio_GetLevel(PHSCA_GPIO_IRQ_N);
    if (PHSCA_GPIO_LEVEL_LOW == irqLevel)
    {
        result = true;
    }

    return result;
}

/**
 * Maps GPIO statuses success and not initialized to their transport layer counterparts, otherwise returns generic
 * error.
 *
 * @param[in] gpioStatus GPIO status code to be mapped to its transport layer counterpart.
 *
 * @return #PHSCA_TRANSPORT_STATUS_SUCCESS if @p gpioStatus equals PHSCA_GPIO_STATUS_SUCCESS.\n
 * #PHSCA_TRANSPORT_STATUS_NOT_INITIALIZED if @p gpioStatus equals PHSCA_GPIO_STATUS_NOT_INITIALIZED.\n
 * #PHSCA_TRANSPORT_STATUS_ERROR for all other values of @p gpioStatus .
 */
STATIC phscaTransport_Status_t phscaTransport_mapGpioErrorCode(phscaGpio_Status_t gpioStatus)
{
    switch (gpioStatus)
    {
        case PHSCA_GPIO_STATUS_SUCCESS:
            return PHSCA_TRANSPORT_STATUS_SUCCESS;
            break;
        case PHSCA_GPIO_STATUS_NOT_INITIALIZED:
            return PHSCA_TRANSPORT_STATUS_NOT_INITIALIZED;
            break;
        default:
            return PHSCA_TRANSPORT_STATUS_ERROR;
    }
}

phscaTransport_Status_t phscaTransport_Init(void)
{
    phscaGpio_Status_t gpioStatus;
    gpioStatus = phscaGpio_Init();

    if (PHSCA_GPIO_STATUS_SUCCESS != gpioStatus)
    {
        return PHSCA_TRANSPORT_STATUS_ERROR;
    }

    phscaTimer_Status_t timerStatus;
    timerStatus = phscaTimer_Init();

    if (PHSCA_TIMER_STATUS_SUCCESS != timerStatus)
    {
        return PHSCA_TRANSPORT_STATUS_ERROR;
    }

    phscaSpi_Status_t spiStatus;
    spiStatus = phscaSpi_Init();

    if (PHSCA_SPI_STATUS_SUCCESS != spiStatus)
    {
        return PHSCA_TRANSPORT_STATUS_ERROR;
    }

    return PHSCA_TRANSPORT_STATUS_SUCCESS;
}

phscaTransport_Status_t phscaTransport_SelectInterface(uint32_t const timeout)
{
    phscaTransport_Status_t transportStatus = PHSCA_TRANSPORT_STATUS_ERROR;

    if (0u == timeout)
    {
        return PHSCA_TRANSPORT_STATUS_INVALID_PARAMETER;
    }

    phscaGpio_Status_t gpioStatus;

    gpioStatus = phscaGpio_SetLevel(PHSCA_GPIO_CS_N, PHSCA_GPIO_LEVEL_LOW);

    if (PHSCA_GPIO_STATUS_SUCCESS != gpioStatus)
    {
        return transportStatus;
    }

    transportStatus = phscaTransport_WaitForInterfaceReady(PHSCA_GPIO_LEVEL_LOW, timeout);

    return transportStatus;
}

phscaTransport_Status_t phscaTransport_DeSelectInterface(uint32_t const timeout)
{
    phscaTransport_Status_t transportStatus = PHSCA_TRANSPORT_STATUS_ERROR;

    if (0u == timeout)
    {
        return PHSCA_TRANSPORT_STATUS_INVALID_PARAMETER;
    }

    phscaGpio_Status_t gpioStatus;

    gpioStatus = phscaGpio_SetLevel(PHSCA_GPIO_CS_N, PHSCA_GPIO_LEVEL_HIGH);

    if (PHSCA_GPIO_STATUS_SUCCESS != gpioStatus)
    {
        return transportStatus;
    }

    transportStatus = phscaTransport_WaitForInterfaceReady(PHSCA_GPIO_LEVEL_HIGH, timeout);

    return transportStatus;
}

phscaTransport_Status_t phscaTransport_Send(uint8_t const *const buffer, uint32_t const bufferSize)
{
    phscaTransport_Status_t transportStatus = PHSCA_TRANSPORT_STATUS_SUCCESS;

    if ((NULL == buffer) || (0u == bufferSize))
    {
        return PHSCA_TRANSPORT_STATUS_INVALID_PARAMETER;
    }

    phscaSpi_Status_t spiStatus = phscaSpi_SendData(buffer, bufferSize);

    if (PHSCA_SPI_STATUS_SUCCESS != spiStatus)
    {
        transportStatus = PHSCA_TRANSPORT_STATUS_ERROR;
    }

    return transportStatus;
}

phscaTransport_Status_t phscaTransport_DisableInterrupt(void)
{
    phscaTransport_Status_t transportStatus = PHSCA_TRANSPORT_STATUS_ERROR;
    phscaIrq_Status_t       irqStatus       = PHSCA_IRQ_STATUS_ERROR;

    irqStatus                               = phscaIrq_Disable();

    if (PHSCA_IRQ_STATUS_SUCCESS != irqStatus)
    {
        return transportStatus;
    }
    else
    {
        return PHSCA_TRANSPORT_STATUS_SUCCESS;
    }
}

phscaTransport_Status_t phscaTransport_WaitForConfirmation(uint32_t const timeout)
{
    phscaTransport_Status_t transportStatus = PHSCA_TRANSPORT_STATUS_ERROR;

    if (0u == timeout)
    {
        return PHSCA_TRANSPORT_STATUS_INVALID_PARAMETER;
    }

    if (PHSCA_TIMER_STATUS_SUCCESS != phscaTimer_Start(timeout))
    {
        return transportStatus;
    }

    transportStatus = PHSCA_TRANSPORT_STATUS_TIMEOUT;
    while ((PHSCA_TIMER_STATUS_RUNNING == phscaTimer_GetStatus()))
    {
        if (phscaTransport_IsResponseReady())
        {
            if (PHSCA_TIMER_STATUS_SUCCESS == phscaTimer_Stop())
            {
                transportStatus = PHSCA_TRANSPORT_STATUS_SUCCESS;
            }
            break;
        }
    }

    return transportStatus;
}

phscaTransport_Status_t phscaTransport_Receive(uint8_t *const buffer, uint32_t const bufferSize)
{
    phscaTransport_Status_t transportStatus = PHSCA_TRANSPORT_STATUS_SUCCESS;

    if ((NULL == buffer) || (0u == bufferSize))
    {
        return PHSCA_TRANSPORT_STATUS_INVALID_PARAMETER;
    }

    phscaSpi_Status_t spiStatus = phscaSpi_ReceiveData(buffer, bufferSize);

    if (PHSCA_SPI_STATUS_SUCCESS != spiStatus)
    {
        transportStatus = PHSCA_TRANSPORT_STATUS_ERROR;
    }

    return transportStatus;
}

phscaTransport_Status_t phscaTransport_ResetDevice(uint32_t resetDurationUs)
{
    phscaTimer_Status_t timerStatus = PHSCA_TIMER_STATUS_ERROR;
    phscaGpio_Status_t  gpioStatus  = PHSCA_GPIO_STATUS_ERROR;

    if (PHSCA_TRANSPORT_RESET_DURATION_MIN > resetDurationUs)
    {
        resetDurationUs = PHSCA_TRANSPORT_RESET_DURATION_DEFAULT;
    }

    gpioStatus = phscaGpio_SetLevel(PHSCA_GPIO_RST_N, PHSCA_GPIO_LEVEL_LOW);

    if (PHSCA_GPIO_STATUS_SUCCESS != gpioStatus)
    {
        return phscaTransport_mapGpioErrorCode(gpioStatus);
    }

    timerStatus = phscaTimer_Delay(resetDurationUs);

    if (PHSCA_TIMER_STATUS_SUCCESS != timerStatus)
    {
        return PHSCA_TRANSPORT_STATUS_ERROR;
    }

    gpioStatus = phscaGpio_SetLevel(PHSCA_GPIO_RST_N, PHSCA_GPIO_LEVEL_HIGH);

    if (PHSCA_GPIO_STATUS_SUCCESS != gpioStatus)
    {
        return phscaTransport_mapGpioErrorCode(gpioStatus);
    }

    return PHSCA_TRANSPORT_STATUS_SUCCESS;
}

phscaTransport_Status_t phscaTransport_ActivateFlashLoaderRecovery(void)
{
    phscaMcu_Status_t status = PHSCA_MCU_STATUS_ERROR;

    status                   = phscaMcu_StartFlashLoaderRecovery();

    if (PHSCA_MCU_STATUS_SUCCESS != status)
    {
        return PHSCA_TRANSPORT_STATUS_ERROR;
    }

    return PHSCA_TRANSPORT_STATUS_SUCCESS;
}
