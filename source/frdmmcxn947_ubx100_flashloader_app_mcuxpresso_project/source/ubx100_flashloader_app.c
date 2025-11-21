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
 * ubx100_flashloader_app.c
 *
 * v2.0.0
 *
 * Source code implementation of flashloader sample application
 */

/*******************************************************************************
 *                                Includes
 ******************************************************************************/
/* Application */
#include "ubx100_flashloader_app.h"

/* Standard libraries */
#include <inttypes.h>

/* Radio modem driver header files */
#include "phscaRadioModemCommon.h"
#include "phscaRadioModemTest.h"
#include "phscaRadioModemUtils.h"
#include "phscaRadioModemWmbus.h"
#include "phscaRadioModemNotification.h"
#include "phscaRadioModemWisun.h"
#include "phscaRadioModemFlashLoader.h"
#include "RadioModem_UBX100.h"
#include "phscaTimer.h"

/* SDK */
#include "fsl_common.h"
#include "fsl_debug_console.h"
#include "fsl_crc.h"

/* BRD config */
#include "pin_mux.h"
#include "peripherals.h"

#include "uart_input.h"
#include <inttypes.h>

/*******************************************************************************
 *                               Definitions
 ******************************************************************************/
#define APP_VERVSION "v2.0.0"

/*******************************************************************************
 *                               Data types
 ******************************************************************************/

/*******************************************************************************
 *                             Global variables
 ******************************************************************************/
volatile bool radioModemCBRequiresServicing = false; // HRML callback status flag

/*******************************************************************************
 *                        Static function prototypes
 ******************************************************************************/
static void prepare_crc_peripherial(void);
static uint32_t calculate_crc(const uint8_t *pStart, const uint8_t *pEnd);
static void handle_hrmi_print_error_msg(phscaRadioModem_Status_t cmd_status);

/*******************************************************************************
 *                             API definitions
 ******************************************************************************/
/*******************************************************************************
 * Function: flashloader_app_init
 * Brief:    Initializes application and resources.
 ******************************************************************************/
flashloader_app_status_t flashloader_app_init(void)
{
	phscaRadioModem_Status_t hrml_status = PHSCA_RADIOMODEM_STATUS_ERROR;

    // Print application version
    PRINTF( "\r\n" );
    PRINTF( "\r\n================================================================================\r\n" );
    PRINTF( "  UBX100 flashloader app" " %s", APP_VERVSION );
    PRINTF( "\r\n================================================================================\r\n" );

    hrml_status = phscaRadioModemCommon_Init();

    if (PHSCA_RADIOMODEM_STATUS_SUCCESS != hrml_status)
    {
    	PRINTF("\r\n Error during phscaRadioModemCommon_Init");
        handle_hrmi_print_error_msg(hrml_status);

        return FLASHLOADER_APP_ERROR;
    }

    return FLASHLOADER_APP_SUCCESS;
}

/*******************************************************************************
 * Function: functional_test_flash
 * Brief:   Flashes UBX100
 ******************************************************************************/
flashloader_app_status_t flashloader_app_flash_target(void)
{
    phscaRadioModem_Status_t hrml_status = PHSCA_RADIOMODEM_STATUS_ERROR;

    uint32_t Host_CRC_Code = 0ul;    // // to be flashed
    uint32_t Host_CRC_Cust = 0ul;    //
    uint32_t UBXB_CRC_Code = 0ul;    // // Before flash
    uint32_t UBXB_CRC_Cust = 0ul;    //
    uint32_t UBXA_CRC_Code = 0ul;    // // After Flash
    uint32_t UBXA_CRC_Cust = 0ul;    //

    bool skip_flash = false;

    /* Resets the target UBX100 through hardware RESET line */
    PRINTF("\r\n\t   Reset target UBX100...");
    PRINTF("\r\n\t    >phscaRadioModemUtils_Reset\r\n");

    hrml_status = phscaRadioModemUtils_Reset(PHSCA_RADIOMODEM_RESET_HARD_PHYSICAL);
    if(PHSCA_RADIOMODEM_STATUS_SUCCESS != hrml_status)
    {
        PRINTF("Error during phscaRadioModemUtils_Reset");
    }

    PRINTF("\r\n\t   Calculate CRC from binary in host memory...");

    const uint16_t crc1Adr1 = (  0u * PHSCA_RADIOMODEM_FLASH_PAGE_SIZE);
    const uint16_t crc1Adr2 = (506u * PHSCA_RADIOMODEM_FLASH_PAGE_SIZE) - 1;
    const uint16_t crc2Adr1 = (507u * PHSCA_RADIOMODEM_FLASH_PAGE_SIZE);
    const uint16_t crc2Adr2 = (508u * PHSCA_RADIOMODEM_FLASH_PAGE_SIZE) - 1;

    /* Initialize CRC peripheral in host and calculate CRC from UBX100 binary in host memory */
    prepare_crc_peripherial();
    Host_CRC_Code = calculate_crc(&RadioModem_UBX100_bin[crc1Adr1], &RadioModem_UBX100_bin[crc1Adr2]);

    prepare_crc_peripherial();
    Host_CRC_Cust = calculate_crc(&RadioModem_UBX100_bin[crc2Adr1], &RadioModem_UBX100_bin[crc2Adr2]);

    PRINTF("\r\n\t    >Host_CRC_Code [0x%04X..0x%04X] : 0x%08X", crc1Adr1, crc1Adr2, Host_CRC_Code);
    PRINTF("\r\n\t    >Host_CRC_Cust [0x%04X..0x%04X] : 0x%08X", crc2Adr1, crc2Adr2, Host_CRC_Cust);
    PRINTF("\r\n");

    /* !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
     *
     * IMPORTANT NOTE:
     * After activating Flashloader, consecutive commands must be executed
     * without delay.
     * Lack of SPI traffic for more than one second will put UBX100 to low
     * power mode and abort flashing procedure
     * !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
     * */

    PRINTF("\r\n\t   Activate flashloader...");
    PRINTF("\r\n\t    >phscaRadioModemUtils_ActivateFlashLoader\r\n");

    hrml_status = phscaRadioModemUtils_ActivateFlashLoader(PHSCA_RADIOMODEM_ACTIVATE_FLASH_LOADER_RECOVERY);
    if (PHSCA_RADIOMODEM_STATUS_SUCCESS != hrml_status)
    {
         PRINTF("\r\n\t    Error during phscaRadioModemUtils_ActivateFlashLoader");
         PRINTF("\r\n\t    Error Num = %d", hrml_status );
         handle_hrmi_print_error_msg(hrml_status);
         PRINTF("\r\n\t" );
         PRINTF("\r\n\t Issues could be:");
         PRINTF("\r\n\t  - UBX100 board not connected");
         PRINTF("\r\n\t  - Wrong GPIO mapping, see define OM_UBX100_001_REV");
         PRINTF("\r\n\t  - UBX100 not in PROTECTED");
         PRINTF("\r\n\t  - UBX100 without bootloader");
         PRINTF("\r\n\t");

         return FLASHLOADER_APP_ERROR;
    }


	/* Verify CRC in target UBX100 and determine if update is required
	 * Calculate CRC in UBX100 memory
	 */
    PRINTF("\r\n\t   Calculate CRC from UBX100 before programming...");
    PRINTF("\r\n\t    >phscaRadioModemFlashLoader_CalculateCRC\r\n");

    hrml_status = phscaRadioModemFlashLoader_CalculateCRC(&UBXB_CRC_Code, crc1Adr1, crc1Adr2);
    if (PHSCA_RADIOMODEM_STATUS_SUCCESS != hrml_status)
    {
       PRINTF("\r\n\t Error during phscaRadioModemFlashLoader_CalculateCRC");
       handle_hrmi_print_error_msg(hrml_status);

       return FLASHLOADER_APP_ERROR;
    }

    hrml_status = phscaRadioModemFlashLoader_CalculateCRC(&UBXB_CRC_Cust, crc2Adr1, crc2Adr2);
    if (PHSCA_RADIOMODEM_STATUS_SUCCESS != hrml_status)
    {
       PRINTF("\r\n\t Error during phscaRadioModemFlashLoader_CalculateCRC");
       handle_hrmi_print_error_msg(hrml_status);

       return FLASHLOADER_APP_ERROR;
    }

    PRINTF("\r\n\t    >UBXB_CRC_Code [0x%04X..0x%04X] : 0x%08X", crc1Adr1, crc1Adr2, UBXB_CRC_Code);
    PRINTF("\r\n\t    >UBXB_CRC_Cust [0x%04X..0x%04X] : 0x%08X", crc2Adr1, crc2Adr2, UBXB_CRC_Cust);
    PRINTF("\r\n");

    /* Verify if UBX100 already contains required FW */
    if (Host_CRC_Code == UBXB_CRC_Code && Host_CRC_Cust == UBXB_CRC_Cust)
    {
        PRINTF("\r\n\t   UBX100 FW up to date...");
        PRINTF("\r\n\t   Press ESC to skip flashing or '1' and ENTER to reprogram the target");
        PRINTF("\r\n\t   >");

        char cmdStr[3];
        uint8_t read_char;
        bool quit = false;

        while(1)
        {
            read_char = GetUserInput( cmdStr, 2U, &quit );
            PRINTF( "%d\r\n", read_char );

            if (quit)
            {
            	skip_flash = true;
            	break;
            }

            if(cmdStr[0] != '1')
            {
            	PRINTF("\r\n\t   Press ESC to skip flashing or '1' and ENTER to reprogram the target");
            	PRINTF("\r\n\t   >");
            }
            else
            {
            	PRINTF("\r\n\t   Reactivate FlashLoader");
            	PRINTF("\r\n\t    >phscaRadioModemUtils_ActivateFlashLoader\r\n");

            	hrml_status = phscaRadioModemUtils_ActivateFlashLoader(PHSCA_RADIOMODEM_ACTIVATE_FLASH_LOADER_RECOVERY);
                if (PHSCA_RADIOMODEM_STATUS_SUCCESS != hrml_status)
                {
                	PRINTF("\r\n\t Error during phscaRadioModemUtils_ActivateFlashLoader");
                    PRINTF("\r\n\t Error Num = %d", hrml_status);
                    handle_hrmi_print_error_msg(hrml_status);

                    return FLASHLOADER_APP_ERROR;
                }

                break;   // go now ahead after while Loop
            }
        }
    }

    /* Return early from flashing if ESC was pressed required */
    if (skip_flash)
    {
    	return FLASHLOADER_APP_SUCCESS;
    }

    /* Erase target UBX100 */
    PRINTF("\r\n\t   Erase target UBX100");
    PRINTF("\r\n\t    >phscaRadioModemFlashLoader_Erase\r\n");

    hrml_status = phscaRadioModemFlashLoader_Erase();
    if (PHSCA_RADIOMODEM_STATUS_SUCCESS != hrml_status)
    {
        PRINTF("\r\n\t Error during phscaRadioModemFlashLoader_Erase");
        handle_hrmi_print_error_msg(hrml_status);

        return FLASHLOADER_APP_ERROR;
    }

    /* Program target UBX100 */
    PRINTF("\r\n\t   Program target UBX100");
    PRINTF("\r\n\t    >phscaRadioModemFlashLoader_StartDownload\r\n");

    hrml_status = phscaRadioModemFlashLoader_StartDownload();
    if (PHSCA_RADIOMODEM_STATUS_SUCCESS != hrml_status)
    {
        PRINTF("\r\n\t Error during phscaRadioModemFlashLoader_StartDownload");
        handle_hrmi_print_error_msg(hrml_status);

        return FLASHLOADER_APP_ERROR;
    }

	phscaRadioModemFlash_DataArray_t const *pSource =
	        (phscaRadioModemFlash_DataArray_t const *)&RadioModem_UBX100_bin[0u];

    PRINTF("\r\n\t   ");

    for( uint32_t i = 0u ; i <  RadioModem_UBX100_bin_len / PHSCA_RADIOMODEM_FLASH_PAGE_SIZE ; i++ )
    {
        PRINTF( "." );
        if( 31 == i%32) PRINTF("\r\n\t   ");

        /* Skip flashing UBX100 page 506 */
        if (i != 506ul)
        {
            hrml_status = phscaRadioModemFlashLoader_WritePage( i * PHSCA_RADIOMODEM_FLASH_PAGE_SIZE, (uint8_t const*)pSource );
            if (PHSCA_RADIOMODEM_STATUS_SUCCESS != hrml_status)
            {
                PRINTF("\r\n\t Error during phscaRadioModemFlashLoader_WritePage");
                handle_hrmi_print_error_msg(hrml_status);

                return FLASHLOADER_APP_ERROR;
            }
        }
        pSource++;
    }

    PRINTF("\r\n");

    /* Calculate CRC in UBX100 after flashing */
    PRINTF("\r\n\t   Calculate CRC from UBX100 after programming...");
    PRINTF("\r\n\t    >phscaRadioModemFlashLoader_CalculateCRC\r\n");

    hrml_status = phscaRadioModemFlashLoader_CalculateCRC( &UBXA_CRC_Code, crc1Adr1, crc1Adr2 );
    if (PHSCA_RADIOMODEM_STATUS_SUCCESS != hrml_status)
    {
       PRINTF("\r\n\t Error during phscaRadioModemFlashLoader_CalculateCRC");
       handle_hrmi_print_error_msg(hrml_status);

       return FLASHLOADER_APP_ERROR;
    }

    hrml_status = phscaRadioModemFlashLoader_CalculateCRC( &UBXA_CRC_Cust, crc2Adr1, crc2Adr2 );
    if (PHSCA_RADIOMODEM_STATUS_SUCCESS != hrml_status)
    {
       PRINTF("\r\n\t Error during phscaRadioModemFlashLoader_CalculateCRC");
       handle_hrmi_print_error_msg(hrml_status);

       return FLASHLOADER_APP_ERROR;
    }

    PRINTF("\r\n\t    >UBXA_CRC_Code [0x%04X..0x%04X] : 0x%08X", crc1Adr1, crc1Adr2, UBXA_CRC_Code);
    PRINTF("\r\n\t    >UBXA_CRC_Cust [0x%04X..0x%04X] : 0x%08X", crc2Adr1, crc2Adr2, UBXA_CRC_Cust);
    PRINTF("\r\n");


    /* Compare UBX100 CRC with CRC from binary on host memory */
    if (Host_CRC_Code == UBXA_CRC_Code && Host_CRC_Cust == UBXA_CRC_Cust)
    {
    	PRINTF("\r\n\t   SUCCESS: CRCs match after programming");
    	PRINTF("\r\n\t    >phscaRadioModemFlashLoader_FinishDownload");

    	hrml_status = phscaRadioModemFlashLoader_FinishDownload();
        if (PHSCA_RADIOMODEM_STATUS_SUCCESS != hrml_status)
        {
        	PRINTF("\r\n\t Error during phscaRadioModemFlashLoader_FinishDownload");
            handle_hrmi_print_error_msg(hrml_status);

            return FLASHLOADER_APP_ERROR;
        }

        PRINTF("\r\n\t    >phscaRadioModemFlashLoader_Lock");

        hrml_status = phscaRadioModemFlashLoader_Lock();
        if (PHSCA_RADIOMODEM_STATUS_SUCCESS != hrml_status)
        {
        	PRINTF("\r\n\t Error during phscaRadioModemFlashLoader_Lock");
        	handle_hrmi_print_error_msg(hrml_status);

        	return FLASHLOADER_APP_ERROR;
        }
    }
    else
    {
    	PRINTF("\r\n\t   ERROR: CRCs don't match after programming!");

        return FLASHLOADER_APP_ERROR;;
    }

    return FLASHLOADER_APP_SUCCESS;
}

/*******************************************************************************
 * Function: flashloader_app_print_menu
 * Brief:    Print menu and wait for operator to press ENTER
 ******************************************************************************/
void flashloader_app_print_menu(void)
{
    char input[3];
    uint8_t read_char;
    bool quit = false;

    PRINTF("\r\n");
    PRINTF("\r\n To start the UBX100 flashloader application press ENTER");

	while(1)
	{
		read_char = GetUserInput(input, sizeof(input), &quit);
		PRINTF("\r\n");
		if (read_char == 0 && !quit)
		{
			break;
		}
		else
		{
			PRINTF("\t> Press ENTER to continue");
		}
	}
}

/*******************************************************************************
 * Function: flashloader_app_print_end_menu
 * Brief:    Print menu and wait for operator to press ENTER
 ******************************************************************************/
void flashloader_app_print_end_menu(void)
{
    char input[3];
    uint8_t read_char;
    bool quit = false;


    PRINTF("\r\n");
    PRINTF("\r\n To end the UBX100 flashloader application press ENTER");

    while(1)
    {
        read_char = GetUserInput(input, 2U, &quit);
        PRINTF("\r\n");
		if (read_char == 0 && !quit)
		{
			break;
		}
		else
		{
			PRINTF("\t> Press ENTER to continue");
		}
    }
}

/*******************************************************************************
 * Function: flashloader_app_handle_error
 * Brief:    Application error handler
 ******************************************************************************/
void flashloader_app_handle_error(void)
{
    PRINTF("\r\n");
    PRINTF("\t==========================================\r\n");
    PRINTF("\t  Flashloader application result: FAILED!\r\n");
    PRINTF("\t==========================================\r\n");
    PRINTF("\r\n\t Reset board to try again...");

    while(1);
}

/*******************************************************************************
 * Function: flashloader_app_handle_success
 * Brief:    Application success handler
 ******************************************************************************/
void flashloader_app_handle_success(void)
{
    PRINTF("\r\n");
    PRINTF("\t==========================================\r\n");
    PRINTF("\t  Flashloader application result: PASS!\r\n");
    PRINTF("\t==========================================\r\n");
    PRINTF("\r\n\r\n\t Target successfully flashed!");
    PRINTF("\r\n\t Reset board to try again...");

    while(1);
}

/*******************************************************************************
 *                      Static functions definitions
 ******************************************************************************/
/*******************************************************************************
 * Function: prepare_crc_peripherial
 * Brief:    Prepares CRC peripheral.
 ******************************************************************************/
static void prepare_crc_peripherial(void)
{
    crc_config_t const CRC0_config = {
        .polynomial         = 0x04C11DB7,
        .seed               = 0xFFFFFFFF,
        .reflectIn          = false,
        .reflectOut         = false,
        .complementChecksum = false,
        .crcBits            = kCrcBits32,
        .crcResult          = kCrcFinalChecksum};

    CRC_Init(CRC0, &CRC0_config);
}

/*******************************************************************************
 * Function: calculate_crc
 * Brief:    Calculates CRC
 ******************************************************************************/
static uint32_t calculate_crc( const uint8_t *pStart, const uint8_t *pEnd )
{
    uint32_t crc32 = 0ul;

    CRC_WriteData( CRC0, pStart, ((uint32_t)pEnd - (uint32_t)pStart) + 1 );

    crc32 = CRC_Get32bitResult( CRC0 );

    crc32 ^= 0xFFFFFFFFul;

    return crc32;
}

/*******************************************************************************
 * Function Name : handle_hrmi_print_error_msg
 * Description :   Prints HRMI cmd error message as human readable text
 ******************************************************************************/
static void handle_hrmi_print_error_msg(phscaRadioModem_Status_t cmd_status)
{
	PRINTF("\r\n\r\n\t Details:");
	switch (cmd_status)
	{
		case PHSCA_RADIOMODEM_STATUS_TIMEOUT:
			PRINTF("\r\n\t Timeout on UBX100 (e.g. SPI communication)!");
			break;
		case PHSCA_RADIOMODEM_STATUS_HOST_TIMEOUT:
			PRINTF("\r\n\t Timeout on Host (e.g. SPI communication)!");
			break;
		case PHSCA_RADIOMODEM_STATUS_INVALID_PARAMETER:
			PRINTF("\r\n\t Command execution requested with invalid/incorrect input parameter(s)!");
			break;
		case PHSCA_RADIOMODEM_STATUS_BUSY:
			PRINTF("\r\n\t UBX100 unavailable for operation at the moment (e.g. Other command processing)!");
			phscaRadioModemCommon_Abort();
			break;
		case PHSCA_RADIOMODEM_STATUS_MODE_NOT_SELECTED:
			PRINTF("\r\n\t UBX100 setting not complete. No valid protocol/mode selected!");
			break;
		case PHSCA_RADIOMODEM_STATUS_INVALID_OPERATION:
			PRINTF("\r\n\t Request operation not allowed due to misconfiguration!");
			break;
		case PHSCA_RADIOMODEM_STATUS_NOT_INITIALIZED:
			PRINTF("\r\n\t Host not initialized (e.g. HAL initialization of SPI and GPIO not ready)");
			break;
		case PHSCA_RADIOMODEM_STATUS_NOT_CONNECTED:
			PRINTF("\r\n\t Host not connected with Radio Modem (e.g. phscaRadioModemCommon_Connect not called or version mismatch)");
			break;
		case PHSCA_RADIOMODEM_STATUS_INVALID_RESPONSE:
			PRINTF("\r\n\t UBX100 returned an invalid response");
			break;
		case PHSCA_RADIOMODEM_STATUS_LIMITED_CLOCK:
			PRINTF("\r\n\t UBX100 on limited clock. No radio operations");
			break;
		case PHSCA_RADIOMODEM_STATUS_UNKNOWN_COMMAND:
			PRINTF("\r\n\t Command not known and/or supported");
			break;
		case PHSCA_RADIOMODEM_STATUS_NOT_IMPLEMENTED:
			PRINTF("\r\n\t Functionality not available, pending implementation");
			break;
		case PHSCA_RADIOMODEM_STATUS_ERROR:
			PRINTF("\r\n\t Generic status error");
			break;
		case PHSCA_RADIOMODEM_STATUS_RESERVED:
			PRINTF("\r\n\t Reserved error");
			break;
		default:
			PRINTF("\r\n\t Unknown error message received!");
			break;
	}
}

/*******************************************************************************
 *                                   EOF
 ******************************************************************************/
