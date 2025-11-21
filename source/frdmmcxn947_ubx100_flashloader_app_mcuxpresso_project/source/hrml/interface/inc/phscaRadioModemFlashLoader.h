/*
 * Copyright 2024 NXP
 *
 * NXP Proprietary. This software is owned or controlled by NXP and may only
 * be used strictly in accordance with the applicable license terms. By
 * expressly accepting such terms or by downloading, installing, activating
 * and/or otherwise using the software, you are agreeing that you have read,
 * and that you agree to comply with and are bound by, such license terms.  If
 * you do not agree to be bound by the applicable license terms, then you may
 * not retain, install, activate or otherwise use the software.
 */
#ifndef PHSCARADIOMODEM_FLASH_LOADER_H_

#define PHSCARADIOMODEM_FLASH_LOADER_H_ 1

#include "phscaRadioModemTypes.h"

/** EROM page size in bytes. */
#define PHSCA_RADIOMODEM_FLASH_PAGE_SIZE       64u

/** The size of the passphrase in bytes. */
#define PHSCA_RADIOMODEM_FLASH_PASSPHRASE_SIZE 16u

/** Array type representing data for a flash page */
typedef uint8_t phscaRadioModemFlash_DataArray_t[PHSCA_RADIOMODEM_FLASH_PAGE_SIZE];

/** Array type representing a passphrase */
typedef uint8_t phscaRadioModemFlash_PassPhraseArray_t[PHSCA_RADIOMODEM_FLASH_PASSPHRASE_SIZE];

/**
 * Prepares the flash to start the flash operation.
 *
 * @details The following preconditions have to be met:
 * - The host must be initialized by calling @ref phscaRadioModemCommon_Init function.
 * - The flash loader must be activated by one of the following actions:
 *  - Calling @ref phscaRadioModemUtils_ActivateFlashLoader in DEFAULT or RECOVERY mode.
 *  - Flash state is invalid. Activation is done automatically by the boot loader.
 * - The flash module must be unlocked. See @ref phscaRadioModemFlashLoader_Lock.
 *
 * Note: After this operation the user flash is marked as invalid. A reset right after this command will activate the
 * boot loader automatically. Use @ref phscaRadioModemFlashLoader_FinishDownload to mark the user flash as valid again.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR
 *   - If flash loader was not activated.
 *   - If flash is locked.
 *   - In case of another internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemFlashLoader_StartDownload(void);

/**
 * Write data to a flash page.
 *
 * @details The following preconditions have to be met:
 * - The host must be initialized by calling @ref phscaRadioModemCommon_Init function.
 * - The flash loader must be activated by one of the following actions:
 *  - Calling @ref phscaRadioModemUtils_ActivateFlashLoader in DEFAULT or RECOVERY mode.
 *  - Flash state is invalid. Activation is done automatically by the boot loader.
 * - The flash module must be unlocked. See @ref phscaRadioModemFlashLoader_Lock.
 * - The flash state has to be in invalid state. See @ref phscaRadioModemFlashLoader_StartDownload.
 *
 * @param[in] address The page address to be written. It has to be aligned to a flash page address.
 * @param[in] pData Content to be written to flash.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful and content is written to flash.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER
 *   - If @p address is not a valid flash page address.
 *   - If @p address is not aligned to a flash page address.
 *   - If @p pData is NULL.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR
 *   - If flash loader was not activated.
 *   - If flash is locked.
 *   - If flash is in valid state.
 *   - In case of another internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemFlashLoader_WritePage(
    uint32_t const address, phscaRadioModemFlash_DataArray_t const pData);

/**
 * Finalizes a flash operation and switches the user flash into valid state.
 *
 * @details The following preconditions have to be met:
 * - The host must be initialized by calling @ref phscaRadioModemCommon_Init function.
 * - The flash loader must be activated by one of the following actions:
 *  - Calling @ref phscaRadioModemUtils_ActivateFlashLoader in DEFAULT or RECOVERY mode.
 *  - Flash state is invalid. Activation is done automatically by the boot loader.
 * - The flash module must be unlocked. See @ref phscaRadioModemFlashLoader_Lock.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR
 *   - If flash loader was not activated.
 *   - If flash is locked.
 *   - In case of another internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemFlashLoader_FinishDownload(void);

/**
 * Performs CRC32 calculation over a given address range in flash.
 *
 * @details The following preconditions have to be met:
 * - The host must be initialized by calling @ref phscaRadioModemCommon_Init function.
 * - The flash loader must be activated by one of the following actions:
 *  - Calling @ref phscaRadioModemUtils_ActivateFlashLoader in DEFAULT or RECOVERY mode.
 *  - Flash state is invalid. Activation is done automatically by the boot loader.
 * - The flash module must be unlocked. See @ref phscaRadioModemFlashLoader_Lock.
 * - The flash state has to be in valid state.
 *
 * @param[out] pCrc The calculated CRC32.
 * @param[in] startAddress The start page address for CRC32 calculation. It has to be aligned to a flash page address.
 * @param[in] endAddress The end page address for CRC32 calculation. It has to be aligned to a flash page address.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER
 *   - If @p pCrc is NULL.
 *   - If @p startAddress is not a valid flash page address.
 *   - If @p startAddress is not aligned to a flash page start address.
 *   - If @p endAddress is not a valid flash page address.
 *   - If @p endAddress is not aligned to a flash page end address.
 *   - If given address range is not valid.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR
 *   - If flash loader was not activated.
 *   - If flash is locked.
 *   - If flash is in invalid state.
 *   - In case of another internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemFlashLoader_CalculateCRC(
    uint32_t *const pCrc, uint32_t const startAddress, uint32_t const endAddress);

/**
 * This command performs a hard reset.
 *
 * @details The following preconditions have to be met:
 * - The host must be initialized by calling @ref phscaRadioModemCommon_Init function.
 * - The flash loader must be activated by one of the following actions:
 *  - Calling @ref phscaRadioModemUtils_ActivateFlashLoader in DEFAULT or RECOVERY mode.
 *  - Flash state is invalid. Activation is done automatically by the boot loader.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR
 *   - If flash loader was not activated.
 *   - In case of another internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemFlashLoader_HardReset(void);

/**
 * Erase the whole user flash and set it to unlocked.
 *
 * @details The following preconditions have to be met:
 * - The host must be initialized by calling @ref phscaRadioModemCommon_Init function.
 * - The flash loader must be activated by one of the following actions:
 *  - Calling @ref phscaRadioModemUtils_ActivateFlashLoader in DEFAULT or RECOVERY mode.
 *  - Flash state is invalid. Activation is done automatically by the boot loader.
 *
 * Note: The user flash is in invalid state after this operation.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS If call is successful and flash has been erased.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR
 *   - If flash loader was not activated.
 *   - In case of another internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemFlashLoader_Erase(void);

/**
 * Locks the flash module.
 *
 * @details This command locks the flash module. The only flash function working in locked stated is
 * @ref phscaRadioModemFlashLoader_Erase which unlocks the flash again.
 * The following preconditions have to be met:
 * - The host must be initialized by calling @ref phscaRadioModemCommon_Init function.
 * - The flash loader must be activated by one of the following actions:
 *  - Calling @ref phscaRadioModemUtils_ActivateFlashLoader in DEFAULT or RECOVERY mode.
 *  - Flash state is invalid. Activation is done automatically by the boot loader.
 *
 * @return Returns the following status codes:
 * - #PHSCA_RADIOMODEM_STATUS_SUCCESS if call is successful.
 * - #PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED if the Host was not initialized.
 * - #PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT in case of communication issues with the Radio Modem.
 * - #PHSCA_RADIOMODEM_STATUS_ERROR
 *   - If flash loader was not activated.
 *   - In case of another internal failure.
 */
phscaRadioModem_Status_t phscaRadioModemFlashLoader_Lock(void);

#endif /* PHSCARADIOMODEM_FLASH_LOADER_H_ */
