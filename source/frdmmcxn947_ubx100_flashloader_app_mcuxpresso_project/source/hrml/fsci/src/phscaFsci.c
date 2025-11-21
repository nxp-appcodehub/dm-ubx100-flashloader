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

/** @brief Implementation of commonly used function across Operation Groups. */

/* Included Files */
#include <stddef.h>

#include "phscaFsci.h"

#include "phscaUtilsAssert.h"
#include "phscaUtilsSafeMem.h"
#include "phscaTransport.h"
#include "phscaFsciConfig_int.h"
#include "phscaIrq.h"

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

/**
 * FSCI frame header structure.
 */
typedef struct __PACKED
{
    /** Operation Group Code: operational code for functions belonging to the same group. */
    uint8_t opcodeGroup;
    /** Specifies the exact function (message type) that is contained in the packet. */
    uint8_t messageType;
    /** The length of the payload field in bytes. */
    uint16_t length;
} phscaFsci_Header_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaFsci_Header_t) == (1u + 1u + 2u), "sizeof(phscaFsci_Header_t) must be exactly 4 bytes");

/**
 * FSCI header and payload of frame data.
 */
typedef struct __PACKED
{
    /** 4-byte FSCI Header containing Opcode Group, Message Type and Payload Length fields. */
    phscaFsci_Header_t header;
    /** Payload and checksum of the actual message. */
    uint8_t payloadWithChecksum[PHSCA_FSCI_PAYLOAD_WITH_CHECKSUM_LEN];
} phscaFsci_HeaderAndPayload_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaFsci_HeaderAndPayload_t) == (4u + PHSCA_FSCI_PAYLOAD_WITH_CHECKSUM_LEN),
    "sizeof(phscaFsci_HeaderAndPayload_t) must be exactly 2069 bytes");

/**
 * FSCI frame structure.
 */
typedef struct __PACKED
{
    /** PHSCA_FSCI_STX value of FSCI frame used for synchronization of the serial interface. */
    uint8_t syncByte;
    /** Header and payload with checksum of FSCI frame */
    phscaFsci_HeaderAndPayload_t data;
} phscaFsci_Frame_t;

PHSCA_UTILS_ASSERT_STATIC(sizeof(phscaFsci_Frame_t) == 2070u, "sizeof(phscaFsci_Frame_t) must be exactly 2070 bytes");

/* Data declarations */

/** Guard variable, shows if module is initialized */
STATIC bool isFsciInitialized = false;

/** FSCI frame data */
STATIC phscaFsci_Frame_t fsciFrame;

/** Previous FSCI frame header */
STATIC phscaFsci_Header_t fsciRequestFrameHeader;

/** Buffer containing FSCI frame data and its length */
STATIC phscaFsci_BufferInfo_t bufferInfo = {
    .bufferAddress = (uint8_t *)fsciFrame.data.payloadWithChecksum, .bufferSize = PHSCA_FSCI_MAX_PAYLOAD_LEN};

/** Notification callback function pointer */
STATIC phscaFsci_Callback_t notificationCallback = NULL;

/** Checksum field length in bytes in FSCI frame */
#define PHSCA_FSCI_CHECKSUM_LENGTH 1u

/* Functions definitions */

phscaFsci_Status_t phscaFsci_Init(void)
{
    phscaFsci_Status_t fsciStatus = PHSCA_FSCI_STATUS_SUCCESS;

    if (false == isFsciInitialized)
    {
        phscaTransport_Status_t transportStatus = phscaTransport_Init();

        if (PHSCA_TRANSPORT_STATUS_SUCCESS != transportStatus)
        {
            isFsciInitialized = false;
            fsciStatus        = PHSCA_FSCI_STATUS_ERROR;
        }
        else
        {
            isFsciInitialized = true;
        }
    }

    return fsciStatus;
}

/**
 * Calculates checksum by calculating XOR of previous value (initially 0) and the next byte in the buffer.
 *
 * @param[in] buffer Pointer to data frame whose checksum is being calculated.
 * @param[in] length Length of data frame in bytes whose checksum is being calculated.
 * @param[out] checksum The result of the calculated checksum.
 *
 * @return #PHSCA_FSCI_STATUS_SUCCESS if checksum calculated correctly.\n
 * #PHSCA_FSCI_STATUS_INVALID_PARAMETER if @p buffer or @p checksum parameters are null pointers or if @p length
 * parameter is 0.
 */
STATIC phscaFsci_Status_t
    phscaFsci_CalculateChecksum(uint8_t const *const buffer, uint32_t const length, uint8_t *const checksum)
{
    uint8_t            result;
    phscaFsci_Status_t status = PHSCA_FSCI_STATUS_INVALID_PARAMETER;

    if ((NULL != buffer) && (NULL != checksum) && (0ul != length))
    {
        result = 0u;

        for (uint32_t i = 0u; i < length; ++i)
        {
            result ^= buffer[i];
        }

        *checksum = result;

        status    = PHSCA_FSCI_STATUS_SUCCESS;
    }

    return status;
}

void phscaFsci_ResetBuffer(void)
{
    (void)phscaUtilsSafeMem_Set(
        (uint8_t *)fsciFrame.data.payloadWithChecksum,
        sizeof(fsciFrame.data.payloadWithChecksum),
        0x00u,
        sizeof(fsciFrame.data.payloadWithChecksum));
}

phscaFsci_BufferInfo_t *const phscaFsci_GetBufferInfo(void)
{
    return &bufferInfo;
}

uint32_t phscaFsci_GetApplicationDataLength(void)
{
    return (uint32_t)fsciFrame.data.header.length;
}

phscaFsci_Status_t phscaFsci_AssembleFrame(uint8_t const opcodeGroup, uint8_t const messageType, uint16_t const length)
{
    phscaFsci_Status_t status = PHSCA_FSCI_STATUS_ERROR;

    if (PHSCA_FSCI_MAX_PAYLOAD_LEN < length)
    {
        status = PHSCA_FSCI_STATUS_INVALID_PARAMETER;
    }
    else
    {
        fsciFrame.syncByte                = PHSCA_FSCI_STX;
        fsciFrame.data.header.opcodeGroup = opcodeGroup;
        fsciFrame.data.header.messageType = messageType;
        fsciFrame.data.header.length      = length;

        // Store the value of the frame header that is to be transmitted
        fsciRequestFrameHeader            = fsciFrame.data.header;

        uint16_t const dataLen            = sizeof(phscaFsci_Header_t) + length;

        // Calculate the checksum and copy it at the end of the payloadWithChecksum buffer.
        status                            = phscaFsci_CalculateChecksum(
            (uint8_t const *const)&(fsciFrame.data), dataLen, &(fsciFrame.data.payloadWithChecksum[length]));
    }

    return status;
}

/**
 * Function returns cumulative length of payload and checksum fields in FSCI frame.
 *
 * @return length of payload and checksum fields in FSCI frame.
 */
STATIC uint32_t phscaFsci_GetPayloadLength(void)
{
    return (uint32_t)fsciFrame.data.header.length + PHSCA_FSCI_CHECKSUM_LENGTH;
}

/**
 * Validate FSCI frame header by checking whether its STX, Message Type
 * and Operation Group code are in valid ranges.
 *
 * @return #PHSCA_FSCI_STATUS_SUCCESS if FSCI frame header is valid.\n
 * #PHSCA_FSCI_STATUS_PROTOCOL_ERROR if FSCI frame header is invalid.
 */
STATIC phscaFsci_Status_t phscaFsci_ValidateHeader(void)
{
    // Validate FSCI frame starts with correct sync byte
    if (PHSCA_FSCI_STX != fsciFrame.syncByte)
    {
        return PHSCA_FSCI_STATUS_PROTOCOL_ERROR;
    }

    // Check if this is an error message
    if (fsciFrame.data.header.opcodeGroup == PHSCA_FSCI_REPLY_ERROR_OPCODE &&
        fsciFrame.data.header.messageType == PHSCA_FSCI_REPLY_ERROR_MSG_TYPE &&
        fsciFrame.data.header.length == PHSCA_FSCI_REPLY_ERROR_LEN)
    {
        return PHSCA_FSCI_STATUS_SUCCESS;
    }

    // Validate FSCI response frame contains valid Operation Group Code value
    if (fsciRequestFrameHeader.opcodeGroup != fsciFrame.data.header.opcodeGroup)
    {
        return PHSCA_FSCI_STATUS_PROTOCOL_ERROR;
    }

    // Validate FSCI response frame contains valid Message Type value
    // and payload within maximum length
    if (((fsciRequestFrameHeader.messageType | PHSCA_FSCI_MSG_TYPE_CONFIRM_FLAG) !=
         fsciFrame.data.header.messageType) ||
        (PHSCA_FSCI_PAYLOAD_WITH_CHECKSUM_LEN <= fsciFrame.data.header.length))
    {
        return PHSCA_FSCI_STATUS_PROTOCOL_ERROR;
    }

    return PHSCA_FSCI_STATUS_SUCCESS;
}

/**
 * Validate FSCI frame by checking its checksum value
 *
 * @return #PHSCA_FSCI_STATUS_SUCCESS if FSCI frame is valid.\n
 * #PHSCA_FSCI_STATUS_PROTOCOL_ERROR if FSCI frame is invalid.
 */
STATIC phscaFsci_Status_t phscaFsci_ValidateFrame(void)
{
    // Validate FSCI frame contains valid checksum value
    uint32_t const dataLen = sizeof(phscaFsci_Header_t) + (uint32_t)fsciFrame.data.header.length;
    uint8_t        checksum;

    (void)phscaFsci_CalculateChecksum((uint8_t const *const)&(fsciFrame.data), dataLen, (uint8_t *const)&checksum);

    if (checksum != fsciFrame.data.payloadWithChecksum[fsciFrame.data.header.length])
    {
        return PHSCA_FSCI_STATUS_PROTOCOL_ERROR;
    }

    return PHSCA_FSCI_STATUS_SUCCESS;
}

phscaFsci_Status_t phscaFsci_TransceiveFrame(void)
{
    phscaFsci_Status_t status = PHSCA_FSCI_STATUS_NOT_INITIALIZED;

    if (true == isFsciInitialized)
    {
        /* FSCI TX flow */
        phscaTransport_Status_t transportStatus;

        transportStatus = phscaTransport_SelectInterface(PHSCA_FSCI_SELECT_IFACE_TIMEOUT);

        if (PHSCA_TRANSPORT_STATUS_SUCCESS != transportStatus)
        {
            (void)phscaTransport_DeSelectInterface(PHSCA_FSCI_DESELECT_IFACE_TIMEOUT);

            if (PHSCA_TRANSPORT_STATUS_TIMEOUT == transportStatus)
            {
                return PHSCA_FSCI_STATUS_TIMEOUT;
            }

            return PHSCA_FSCI_STATUS_ERROR;
        }

        uint16_t const fullHeaderLength = sizeof(fsciFrame.syncByte) + sizeof(phscaFsci_Header_t);
        uint32_t       payloadLength    = phscaFsci_GetPayloadLength();

        if (PHSCA_FSCI_PAYLOAD_WITH_CHECKSUM_LEN <= payloadLength)
        {
            return PHSCA_FSCI_STATUS_ERROR;
        }

        uint32_t const fsciFrameSize = (uint32_t const)fullHeaderLength + (uint32_t const)payloadLength;

        transportStatus              = phscaTransport_Send((uint8_t *)&fsciFrame, fsciFrameSize);

        if (PHSCA_TRANSPORT_STATUS_SUCCESS != transportStatus)
        {
            (void)phscaTransport_DeSelectInterface(PHSCA_FSCI_DESELECT_IFACE_TIMEOUT);

            return PHSCA_FSCI_STATUS_ERROR;
        }

        transportStatus = phscaTransport_DisableInterrupt();

        if (PHSCA_TRANSPORT_STATUS_SUCCESS != transportStatus)
        {
            (void)phscaTransport_DeSelectInterface(PHSCA_FSCI_DESELECT_IFACE_TIMEOUT);

            /* Restore User callback. */
            (void)phscaFsci_RegisterCallback(notificationCallback);

            return PHSCA_FSCI_STATUS_ERROR;
        }

        transportStatus = phscaTransport_DeSelectInterface(PHSCA_FSCI_DESELECT_IFACE_TIMEOUT);

        if (PHSCA_TRANSPORT_STATUS_SUCCESS != transportStatus)
        {
            /* Restore User callback. */
            (void)phscaFsci_RegisterCallback(notificationCallback);

            if (PHSCA_TRANSPORT_STATUS_TIMEOUT == transportStatus)
            {
                return PHSCA_FSCI_STATUS_TIMEOUT;
            }

            return PHSCA_FSCI_STATUS_ERROR;
        }

        transportStatus = phscaTransport_WaitForConfirmation(PHSCA_FSCI_REPLY_TIMEOUT);

        if (PHSCA_TRANSPORT_STATUS_SUCCESS != transportStatus)
        {
            /* Restore User callback. */
            (void)phscaFsci_RegisterCallback(notificationCallback);

            if (PHSCA_TRANSPORT_STATUS_TIMEOUT == transportStatus)
            {
                return PHSCA_FSCI_STATUS_TIMEOUT;
            }

            return PHSCA_FSCI_STATUS_ERROR;
        }

        /* FSCI RX flow */
        transportStatus = phscaTransport_SelectInterface(PHSCA_FSCI_SELECT_IFACE_TIMEOUT);

        if (PHSCA_TRANSPORT_STATUS_SUCCESS != transportStatus)
        {
            /* Restore User callback. */
            (void)phscaFsci_RegisterCallback(notificationCallback);

            (void)phscaTransport_DeSelectInterface(PHSCA_FSCI_DESELECT_IFACE_TIMEOUT);

            if (PHSCA_TRANSPORT_STATUS_TIMEOUT == transportStatus)
            {
                return PHSCA_FSCI_STATUS_TIMEOUT;
            }

            return PHSCA_FSCI_STATUS_ERROR;
        }

        transportStatus = phscaTransport_Receive((uint8_t *)&fsciFrame, fullHeaderLength);

        if (PHSCA_TRANSPORT_STATUS_SUCCESS != transportStatus)
        {
            /* Restore User callback. */
            (void)phscaFsci_RegisterCallback(notificationCallback);

            (void)phscaTransport_DeSelectInterface(PHSCA_FSCI_DESELECT_IFACE_TIMEOUT);

            return PHSCA_FSCI_STATUS_ERROR;
        }

        /* Validate received header */
        status = phscaFsci_ValidateHeader();

        if (PHSCA_FSCI_STATUS_SUCCESS != status)
        {
            (void)phscaTransport_DeSelectInterface(PHSCA_FSCI_DESELECT_IFACE_TIMEOUT);

            /* Restore User callback after transceive operation. */
            (void)phscaFsci_RegisterCallback(notificationCallback);

            return status;
        }

        payloadLength   = phscaFsci_GetPayloadLength();
        transportStatus = phscaTransport_Receive((uint8_t *)&fsciFrame.data.payloadWithChecksum, payloadLength);

        /* Restore User callback after transceive operation. */
        status          = phscaFsci_RegisterCallback(notificationCallback);

        if (PHSCA_FSCI_STATUS_SUCCESS != status)
        {
            return PHSCA_FSCI_STATUS_ERROR;
        }

        if (PHSCA_TRANSPORT_STATUS_SUCCESS != transportStatus)
        {
            (void)phscaTransport_DeSelectInterface(PHSCA_FSCI_DESELECT_IFACE_TIMEOUT);

            return PHSCA_FSCI_STATUS_ERROR;
        }

        transportStatus = phscaTransport_DeSelectInterface(PHSCA_FSCI_DESELECT_IFACE_TIMEOUT);

        if (PHSCA_TRANSPORT_STATUS_SUCCESS != transportStatus)
        {
            if (PHSCA_TRANSPORT_STATUS_TIMEOUT == transportStatus)
            {
                return PHSCA_FSCI_STATUS_TIMEOUT;
            }

            return PHSCA_FSCI_STATUS_ERROR;
        }

        /* Validate received frame is correct */
        status = phscaFsci_ValidateFrame();
    }

    return status;
}

phscaFsci_Status_t phscaFsci_RegisterCallback(phscaFsci_Callback_t callback)
{
    // Store user callback
    notificationCallback = callback;

    // Register and enable user callback
    phscaIrq_Status_t irqStatus;

    (void)phscaIrq_RegisterCallback((phscaIrq_callback_t)notificationCallback);

    irqStatus = phscaIrq_Enable();
    if (PHSCA_IRQ_STATUS_SUCCESS != irqStatus)
    {
        return PHSCA_FSCI_STATUS_ERROR;
    }

    return PHSCA_FSCI_STATUS_SUCCESS;
}
