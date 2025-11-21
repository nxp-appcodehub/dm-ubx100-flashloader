/*
 *  Copyright 2025 NXP
 *
 *  NXP Proprietary. This software is owned or controlled by NXP and may only be
 *  used strictly in accordance with the applicable license terms.  By expressly
 *  accepting such terms or by downloading, installing, activating and/or
 *  otherwise using the software, you are agreeing that you have read, and that
 *  you agree to comply with and are bound by, such license terms.  If you do not
 *  agree to be bound by the applicable license terms, then you may not retain,
 *  install, activate or otherwise use the software.
 */

/*
 * ubx100_flashloader_app.h
 *
 * v2.0.0
 *
 * Header file of flashloader sample application
 */

#ifndef UBX100_FLASHLOADER_APP_H_
#define UBX100_FLASHLOADER_APP_H_


/*******************************************************************************
 *                                Includes
 ******************************************************************************/

/*******************************************************************************
 *                               Definitions
 ******************************************************************************/

/*******************************************************************************
 *                               Data types
 ******************************************************************************/
/* Application status datay type*/
typedef enum flashloader_app_status {
    FLASHLOADER_APP_SUCCESS,
    FLASHLOADER_APP_ERROR
} flashloader_app_status_t;

/*******************************************************************************
 *                             API prototypes
 ******************************************************************************/

flashloader_app_status_t flashloader_app_init(void);
flashloader_app_status_t flashloader_app_flash_target(void);
void flashloader_app_print_menu(void);
void flashloader_app_print_end_menu(void);
void flashloader_app_handle_error(void);
void flashloader_app_handle_success(void);

/*******************************************************************************
 *                                   EOF
 ******************************************************************************/

#endif /* UBX100_FLASHLOADER_APP_H_ */
