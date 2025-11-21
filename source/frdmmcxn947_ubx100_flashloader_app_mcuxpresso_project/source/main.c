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
 * @file    main.c
 *
 * v2.0.0
 *
 * @brief   Application entry point.
 */

/*******************************************************************************
 *                                Includes
 ******************************************************************************/
/* Standard libraries */
#include <stdio.h>

/* MCUXpresso configurator */
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"

/* SDK */
#include "fsl_debug_console.h"

/* Application */
#include "ubx100_flashloader_app.h"

/*******************************************************************************
 *                               Definitions
 ******************************************************************************/

/*******************************************************************************
 *                             Global variables
 ******************************************************************************/
flashloader_app_status_t status = FLASHLOADER_APP_SUCCESS;

/*******************************************************************************
 *                        Static function prototypes
 ******************************************************************************/
static void app_system_init(void);
static void app_resources_init(void);
static void app_handle_process(void);
static void app_handle_error(void);
static void app_handle_success(void);

/*******************************************************************************
 *                                  Code
 ******************************************************************************/
/*******************************************************************************
 * Function: main
 * Brief:    Application entry point
 ******************************************************************************/
int main(void)
{
    /* Initialize system */
    app_system_init();

    /* Initialize application specific resources */
    app_resources_init();

    /* Handle process */
    app_handle_process();
}

/*******************************************************************************
 *                      Static functions definitions
 ******************************************************************************/
/*******************************************************************************
 * Function: app_system_init
 * Brief:    Application system initialization
 ******************************************************************************/
static void app_system_init(void)
{
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitBootPeripherals();

    /* Debug console enabling */
#ifndef BOARD_INIT_DEBUG_CONSOLE_PERIPHERAL
    BOARD_InitDebugConsole();
#endif
}

/*******************************************************************************
 * Function: app_resources_init
 * Brief:    Application resources initialization
 ******************************************************************************/
static void app_resources_init(void)
{
	status = flashloader_app_init();
    if (status != FLASHLOADER_APP_SUCCESS)
    {
    	flashloader_app_handle_error();
    }
}

/*******************************************************************************
 * Function: app_handle_process
 * Brief:    Application process handler
 ******************************************************************************/
static void app_handle_process(void)
{
    /* Print instructions and wait for operator to press ENTER */
    flashloader_app_print_menu();
    PRINTF("\r\n");

    /* Begin flashing process */
    status = flashloader_app_flash_target();
    if (status != FLASHLOADER_APP_SUCCESS)
    {
        app_handle_error();
    }

    PRINTF("\r\n");

    /* Print instructions and wait for operator to press ENTER */
    flashloader_app_print_end_menu();

    PRINTF("\r\n");

    app_handle_success();

    PRINTF("\r\n");
}

/*******************************************************************************
 * Function: app_handle_error
 * Brief:    Application general error handler
 ******************************************************************************/
static void app_handle_error(void)
{
	flashloader_app_handle_error();
}

/*******************************************************************************
 * Function: app_handle_success
 * Brief:    Application general success handler
 ******************************************************************************/
static void app_handle_success(void)
{
	flashloader_app_handle_success();
}

/*******************************************************************************
 *                                   EOF
 ******************************************************************************/
