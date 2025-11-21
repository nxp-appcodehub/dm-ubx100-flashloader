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
/**
 * @file phscaRadioModemNotification.h
 * @brief Defines and declarations for interpreting notifications from Radio Modem.
 */

#ifndef PHSCA_RADIO_MODEM_NOTIFICATION_H_
#define PHSCA_RADIO_MODEM_NOTIFICATION_H_ 1

/* Included Files */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "phscaUtilsAssert.h"

/* Macros definitions */

/* Types definitions */

/** Notification states for RadioModem layer */
typedef enum phscaRadioModemNotificationType_e
{
    /** Notification state when there is no action for Radio layer */
    PHSCA_RADIOMODEM_NOTIFICATION_NONE            = 0x00u,
    /** Notification state when RX trigger is completed */
    PHSCA_RADIOMODEM_NOTIFICATION_RXDONE          = 0x01u,
    /** Notification state when TX trigger is completed */
    PHSCA_RADIOMODEM_NOTIFICATION_TXDONE          = 0x02u,
    /** Notification state when RX trigger is failed */
    PHSCA_RADIOMODEM_NOTIFICATION_RXFAIL          = 0x03u,
    /** Notification state when TX trigger is failed */
    PHSCA_RADIOMODEM_NOTIFICATION_TXFAIL          = 0x04u,
    /** Notification state when HW error happened during communication */
    PHSCA_RADIOMODEM_NOTIFICATION_HWERROR         = 0x05u,
    /** Notification state for clear channel assessment */
    PHSCA_RADIOMODEM_NOTIFICATION_CCA             = 0x06u,
    /** Notification state when RX block is received */
    PHSCA_RADIOMODEM_NOTIFICATION_RX_STREAM       = 0x07u,
    /** Notification state when last RX block is received */
    PHSCA_RADIOMODEM_NOTIFICATION_RX_STREAM_FINAL = 0x08u,
    /** This value is intended to keep the 32 bit size of the enum. Shall never be changed. */
    PHSCA_RADIOMODEM_NOTIFICATION_RESERVED        = (uint32_t)0xFFFFFFFFu
} phscaRadioModemNotificationType_t;

/**
 * Radio Modem Protocols.
 */
typedef enum phscaRadioModemProtocol_e
{
    /** Radio modem protocol None  */
    PHSCA_RADIOMODEM_PROTOCOL_NONE     = 0x00u,
    /** Radio modem protocol Wireless-MBUS  */
    PHSCA_RADIOMODEM_PROTOCOL_WMBUS    = 0x01u,
    /** Radio modem protocol WiSUN  */
    PHSCA_RADIOMODEM_PROTOCOL_WISUN    = 0x02u,
    /** Radio modem protocol  Amazon Sidewalk */
    PHSCA_RADIOMODEM_PROTOCOL_SIDEWALK = 0x03u,
    /** Radio modem protocol  Zigbee */
    PHSCA_RADIOMODEM_PROTOCOL_ZIGBEE   = 0x04u,
    /** This value is intended to keep the 32 bit size of the enum. Shall never be changed. */
    PHSCA_RADIOMODEM_PROTOCOL_RESERVED = (uint32_t)0xFFFFFFFFu
} phscaRadioModemProtocol_t;

/**
 * Radio Modem status explaining reason for frame transmission failure.
 */
typedef enum phscaRadioModemTxFailStatus_e
{
    /** The ongoing TriggerTx command was aborted. */
    PHSCA_RADIOMODEM_TXFAIL_ABORTED  = 0x00u,
    /** Number of valid values in phscaRadioModemTxFailStatus_t enumeration.  */
    PHSCA_RADIOMODEM_TXFAIL_COUNT    = 0x01u,
    /** This value is intended to keep the 32 bit size of the enum. Shall never be changed. */
    PHSCA_RADIOMODEM_TXFAIL_RESERVED = (uint32_t)0xFFFFFFFFu
} phscaRadioModemTxFailStatus_t;

/**
 * Radio Modem status explaining reason for frame reception failure.
 */
typedef enum phscaRadioModemRxFailStatus_e
{
    /** The ongoing TriggerRx command was aborted. */
    PHSCA_RADIOMODEM_RXFAIL_ABORTED         = 0x00u,
    /** Radio modem could not receive frame due to frame being longer than maximum supported length.  */
    PHSCA_RADIOMODEM_RXFAIL_BUFFER_OVERFLOW = 0x01u,
    /** Radio modem could not receive frame since sync bytes are not received in predefined timeout period */
    PHSCA_RADIOMODEM_RXFAIL_TIMEOUT         = 0x02u,
    /** Radio modem could not receive frame due to analog/digital setup failure */
    PHSCA_RADIOMODEM_RXFAIL_SETUP_FAIL      = 0x03u,
    /** Radio modem could not receive frame due to preamble pattern is not detected */
    PHSCA_RADIOMODEM_RXFAIL_WUP_FAIL        = 0x04u,
    /** Number of valid values in phscaRadioModemRxFailStatus_t enumeration.  */
    PHSCA_RADIOMODEM_RXFAIL_COUNT           = 0x05u,
    /** This value is intended to keep the 32 bit size of the enum. Shall never be changed. */
    PHSCA_RADIOMODEM_RXFAIL_RESERVED        = (uint32_t)0xFFFFFFFFu
} phscaRadioModemRxFailStatus_t;

/**
 * Notification data containing information on TX done event.
 */
typedef struct __PACKED phscaRadioModemNotificationTxDone_s
{
    /** Value 0 means no payload (only pre an post amble data). Value 1 means that the payload is also included. */
    uint32_t payloadPresent : 1;
    /** Reserved for future use. */
    uint32_t rfu            : 31;
} phscaRadioModemNotificationTxDone_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaRadioModemNotificationTxDone_t) == 4u,
    "sizeof(phscaRadioModemNotificationTxDone_t) must be exactly 4 bytes");

/**
 * Notification data containing information on TX failure event.
 */
typedef struct __PACKED phscaRadioModemNotificationTxFail_s
{
    /** Radio Modem status explaining the reason for TX failure. */
    phscaRadioModemTxFailStatus_t txFailureStatus;
} phscaRadioModemNotificationTxFail_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaRadioModemNotificationTxFail_t) == 4u,
    "sizeof(phscaRadioModemNotificationTxFail_t) must be exactly 4 bytes");

/**
 * Notification data containing information on RX failure event.
 */
typedef struct __PACKED phscaRadioModemNotificationRxFail_s
{
    /** Radio Modem status explaining the reason for RX failure. */
    phscaRadioModemRxFailStatus_t rxFailureStatus;
} phscaRadioModemNotificationRxFail_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaRadioModemNotificationRxFail_t) == 4u,
    "sizeof(phscaRadioModemNotificationRxFail_t) must be exactly 4 bytes");

/**
 * Radio Modem hardware failure flags.
 */
typedef enum phscaRadioModem_Flags_e
{
    /** Flag indicating general radio hardware error */
    PHSCA_RADIOMODEM_FLAG_RADIO_FAIL = 1u << 0u,
    /** Flag indicating radio PLL error */
    PHSCA_RADIOMODEM_FLAG_PLL_FAIL   = 1u << 1u,
    /** Number of valid values in phscaRadioModem_Flags_t enumeration.  */
    PHSCA_RADIOMODEM_FLAG_COUNT      = 2u,
    /** This value is intended to keep the 32 bit size of the enum. Shall never be changed. */
    PHSCA_RADIOMODEM_FLAG_RESERVED   = (uint32_t)0xFFFFFFFFu
} phscaRadioModem_Flags_t;

/**
 * Notification data containing information on hardware error event.
 */
typedef struct __PACKED phscaRadioModemNotificationHwError_s
{
    /** Radio Modem flag indicating which hardware error occurred. */
    phscaRadioModem_Flags_t flags;
} phscaRadioModemNotificationHwError_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaRadioModemNotificationHwError_t) == 4u,
    "sizeof(phscaRadioModemNotificationHwError_t) must be exactly 4 bytes");

/**
 * Radio Modem status explaining the outcome of the clear channel assessment.
 */
typedef enum phscaRadioModemCCAStatus_e
{
    /** Channel is free. */
    PHSCA_RADIOMODEM_CCA_CHANNEL_FREE = 0x00u,
    /** Channel is busy. */
    PHSCA_RADIOMODEM_CCA_CHANNEL_BUSY = 0x01u,
    /** CCA command was aborted. */
    PHSCA_RADIOMODEM_CCA_ABORTED      = 0x02u,
    /** This value is intended to keep the 32 bit size of the enum. Shall never be changed. */
    PHSCA_RADIOMODEM_CCA_RESERVED     = (uint32_t)0xFFFFFFFFu
} phscaRadioModemCCAStatus_t;

/**
 * Notification data containing the CCA information.
 */
typedef struct __PACKED phscaRadioModemNotificationCCA_s
{
    /** Radio Modem flag indicating indicating the CCA status. */
    phscaRadioModemCCAStatus_t flags;
} phscaRadioModemNotificationCCA_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaRadioModemNotificationCCA_t) == 4u, "sizeof(phscaRadioModemNotificationCCA_t) must be exactly 4 bytes");

/**
 * Notification data containing information on RX done event.
 */
typedef struct __PACKED phscaRadioModemNotificationRxDone_s
{
    /** The current Radio Modem protocol. */
    phscaRadioModemProtocol_t protocol;
    /**
     * Protocol specific mode:
     * - WMBUS: See @ref phscaRadioModemWmbus_Mode_t for details.
     * - WISUN: See @ref phscaRadioModemWisun_Mode_t for details.
     */
    uint32_t mode;
    /** Received signal strength information measured during frame reception. */
    int32_t rssi;
    /** Number of valid received payload bytes. */
    uint32_t payloadLength;
    /**
     * Protocol specific information:
     * - WMBUS: Stores information about the frame type. See @ref phscaRadioModemWmbus_FrameType_t for more info.
     */
    uint32_t extendedInfo;
    /**
     * Stores the execution time of the Trigger Rx command. See @ref phscaRadioModemCommon_SetTriggerRxTimestamp for
     * details.
     */
    uint32_t triggerRxTimestamp;
} phscaRadioModemNotificationRxDone_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaRadioModemNotificationRxDone_t) == (4u + 4u + 4u + 4u + 4u + 4u),
    "sizeof(phscaRadioModemNotificationRxDone_t) must be exactly 24 bytes");

/**
 * Notification data containing information on RX stream event.
 */
typedef struct __PACKED phscaRadioModemNotificationRxBlock_s
{
    /** The current Radio Modem protocol. */
    phscaRadioModemProtocol_t protocol;
    /**
     * Protocol specific mode:
     * - WMBUS: See @ref phscaRadioModemWmbus_Mode_t for details.
     * - WISUN: See @ref phscaRadioModemWisun_Mode_t for details.
     */
    uint32_t mode;
    /** Received signal strength information measured during frame reception. */
    int32_t rssi;
    /** Number of valid received block bytes. */
    uint32_t blockLength;
    /**
     * Protocol specific information:
     * - WMBUS: Stores information about the frame type. See @ref phscaRadioModemWmbus_FrameType_t for more info.
     */
    uint32_t extendedInfo;
    /**
     * Stores the execution time of the Trigger Rx command. See @ref phscaRadioModemCommon_SetTriggerRxTimestamp for
     * details.
     */
    uint32_t triggerRxTimestamp;
    /** Pointer to block data buffer */
    uint8_t blockBuffer[128];
} phscaRadioModemNotificationRxBlock_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaRadioModemNotificationRxBlock_t) == (4u + 4u + 4u + 4u + 4u + 4u + 128u),
    "sizeof(phscaRadioModemNotificationRxBlock_t) must be exactly 148 bytes");

/**
 * Notification data specific for notification type.
 */
typedef union __PACKED
{
    /** Notification data containing information on RX done event. */
    phscaRadioModemNotificationRxDone_t dataRx;
    /** Notification data containing information on TX done event. */
    phscaRadioModemNotificationTxDone_t dataTx;
    /** Notification data containing information on RX failure event. */
    phscaRadioModemNotificationRxFail_t dataRxFail;
    /** Notification data containing information on TX failure event. */
    phscaRadioModemNotificationTxFail_t dataTxFail;
    /** Notification data containing information on hardware error event. */
    phscaRadioModemNotificationHwError_t dataHW;
    /** Notification data containing the CCA information. */
    phscaRadioModemNotificationCCA_t dataCCA;
    /** Notification data containing information on RX stream event. */
    phscaRadioModemNotificationRxBlock_t dataRxStream;
} phscaRadioModemNotificationData_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaRadioModemNotificationData_t) == 152u,
    "sizeof(phscaRadioModemNotificationData_t) must be exactly 152 bytes");

/**
 * Encapsulates RadioModem notification data.
 */
typedef struct __PACKED phscaRadioModemNotification_s
{
    /** Type of notification */
    phscaRadioModemNotificationType_t type;
    /** Notification data specific for notification type. */
    phscaRadioModemNotificationData_t notificationData;
} phscaRadioModemNotification_t;

PHSCA_UTILS_ASSERT_STATIC(
    sizeof(phscaRadioModemNotification_t) == (4u + 152u),
    "sizeof(phscaRadioModemNotification_t) must be exactly 156 bytes");

#endif /* PHSCA_RADIO_MODEM_NOTIFICATION_H_ */
