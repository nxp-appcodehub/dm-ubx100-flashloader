/*
   Copyright 2016-2020, 2023-2025 NXP

   Disclaimer
   1. The NXP Software/Source Code is provided to Licensee "AS IS" without any
      warranties of any kind. NXP makes no warranties to Licensee and shall not
      indemnify Licensee or hold it harmless for any reason related to the NXP
      Software/Source Code or otherwise be liable to the NXP customer. The NXP
      customer acknowledges and agrees that the NXP Software/Source Code is
      provided AS-IS and accepts all risks of utilizing the NXP Software under
      the conditions set forth according to this disclaimer.

   2. NXP EXPRESSLY DISCLAIMS ALL WARRANTIES, EXPRESS OR IMPLIED, INCLUDING,
      BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS
      FOR A PARTICULAR PURPOSE, AND NON-INFRINGEMENT OF INTELLECTUAL PROPERTY
      RIGHTS. NXP SHALL HAVE NO LIABILITY TO THE NXP CUSTOMER, OR ITS
      SUBSIDIARIES, AFFILIATES, OR ANY OTHER THIRD PARTY FOR ANY DAMAGES,
      INCLUDING WITHOUT LIMITATION, DAMAGES RESULTING OR ALLEGED TO HAVE
      RESULTED FROM ANY DEFECT, ERROR OR OMISSION IN THE NXP SOFTWARE/SOURCE
      CODE, THIRD PARTY APPLICATION SOFTWARE AND/OR DOCUMENTATION, OR AS A
      RESULT OF ANY INFRINGEMENT OF ANY INTELLECTUAL PROPERTY RIGHT OF ANY
      THIRD PARTY. IN NO EVENT SHALL NXP BE LIABLE FOR ANY INCIDENTAL,
      INDIRECT, SPECIAL, EXEMPLARY, PUNITIVE, OR CONSEQUENTIAL DAMAGES
      (INCLUDING LOST PROFITS) SUFFERED BY NXP CUSTOMER OR ITS SUBSIDIARIES,
      AFFILIATES, OR ANY OTHER THIRD PARTY ARISING OUT OF OR RELATED TO THE NXP
      SOFTWARE/SOURCE CODE EVEN IF NXP HAS BEEN ADVISED OF THE POSSIBILITY OF
      SUCH DAMAGES.

   3. NXP reserves the right to make changes to the NXP Software/Sourcecode any
      time, also without informing customer.

   4. Licensee agrees to indemnify and hold harmless NXP and its affiliated
      companies from and against any claims, suits, losses, damages,
      liabilities, costs and expenses (including reasonable attorney's fees)
      resulting from Licensee's and/or Licensee customer's/licensee's use of the
      NXP Software/Source Code.

   SPDX-License-Identifier: BSD-3-Clause
*/

/*!
 * uart_input.c
 *
 * v1.0.0
 *
 * This file implements functions for getting user input from console.
 */

/*******************************************************************************
 *                                Includes
 ******************************************************************************/
#include <errno.h>
#include <stdio.h>

#include "uart_input.h"

/* SDK */
#include "fsl_common.h"
#include "fsl_debug_console.h"

/* BRD config */
#include "board.h"

/*******************************************************************************
 *                               Definitions
 ******************************************************************************/

/*! Message for the user to put a number. */
#define USER_MSG_INV_INT_INPUT      "\t> Enter valid number from range "
/* 10 characters for digits, 4 characters for spaces (inserted after 2/3/4 digits),
 * 1 character for sign and 1 null character. */
#define INT32_DEC_DIGITS_SPACES    (10U + 4U + 1U + 1U)

/*******************************************************************************
 *                               Data types
 ******************************************************************************/

/*******************************************************************************
 *                             Global variables
 ******************************************************************************/

/*******************************************************************************
 *                        Static function prototypes
 ******************************************************************************/
/*!
 * @brief Reads user's input from serial console, checks and converts it to
 * signed 32 bit number.
 *
 * @param intRes Read number.
 * @param quit   True when user pressed 'Esc'.
 *
 * @return True on success, otherwise false.
 */
static bool GetUserInputInt(int32_t *intRes, bool *quit);

/*!
 * @brief Reads user's input from serial console, checks and converts it to
 * unsigned 32 bit number. It is able to recognize pressing 'enter' without
 * any character before.
 *
 * The function can be interrupted by receiving 'Esc'.
 *
 * @param intRes    Read number.
 * @param base      Expected number base (10 and 16 supported).
 * @param enterOnly True when user pressed only 'Enter'.
 * @param quit      True when user pressed 'Esc'.
 *
 * @return True on success, otherwise false.
 */
static bool GetUserInputUnsignedOrEnter(uint32_t *intRes, uint8_t base,
    bool *enterOnly, bool *quit);

/*!
 * @brief Puts a space after defined number of characters (charsBeforeSpace).
 * It operates in situ (regarding resulting string), so the string (strNumRes)
 * must have enough space (sign + numLen + number of spaces + null character).
 *
 * @param strNumRes        String where the number is stored in ASCII.
 *                         This string is updated and the new string replaces
 *                         the old one.
 * @param numLen           Number of characters of the strNumRes excluding null
 *                         character.
 * @param strNumResLen     Length of the strNumRes array. It is used for
 *                         overflow check.
 * @param charsBeforeSpace Space is inserted after a specified number of
 *                         characters.
 *
 * @return Pointer to resulting string.
 */
static char *GetFormattedNum(char *strNumRes, uint8_t numLen,
    uint8_t strNumResLen, uint8_t charsBeforeSpace);

/*!
 * @brief Converts a signed number to string and insert a space after 3 digits.
 * Appends a null character at the end.
 *
 * @param number    Number to be converted.
 * @param strRes    Resulting string.
 * @param strResLen Length of an array storing resulting string.
 *
 * @return Pointer to the beginning of resulting string.
 */
static char *GetFormattedInt(int32_t number, char *strRes, uint8_t strResLen);

/*!
 * @brief Converts an unsigned number to string and insert a space after 3
 * or 4 digits (3 for decimal representation, 4 for hexadecimal). Appends a null
 * character at the end.
 *
 * @param number    Number to be converted.
 * @param base      Desired base used for conversion. Allowed values: 10, 16.
 * @param strRes    Resulting string.
 * @param strResLen Length of an array storing resulting string.
 *
 * @return Pointer to the beginning of resulting string.
 */
static char *GetFormattedUnsigned(uint32_t number, uint8_t base, char *strRes,
    uint8_t strResLen);

/*!
 * @brief Moves a character pointed by srcPtr to dstPtr. It inserts a space
 * after specified number of characters (charsBeforeSpace).
 *
 * @param srcPtr           Pointer to a character that should be moved.
 * @param dstPtr           Pointer to the position where the character
 *                         determined by srcPtr should be moved. Note that
 *                         a space can be inserted after the character
 *                         (dstPtr - 1).
 * @param pos              Position of the character (srcPtr) in a string
 *                         (starting from 0).
 * @param charsBeforeSpace Space is inserted after a specified number of
 *                         characters.
 */
static void MoveDigitChar(char **srcPtr, char **dstPtr, uint8_t pos,
    uint8_t numLen, uint8_t charsBeforeSpace);

/*******************************************************************************
 *                             API definitions
 ******************************************************************************/

/*FUNCTION**********************************************************************
 *
 * Function Name : PrintMsgRangeUint
 * Description   : Prints a message along with a range defined by parameters to
 *                 serial output.
 *
 *END**************************************************************************/
void PrintMsgRangeUint(const char *msg, uint32_t min, uint32_t max,
    uint8_t base)
{
    char intMinWithSpaces[INT32_DEC_DIGITS_SPACES] = {0};
    char intMaxWithSpaces[INT32_DEC_DIGITS_SPACES] = {0};

    PRINTF("%s <%s; %s>: ", msg,
            GetFormattedUnsigned(min, base, intMinWithSpaces, INT32_DEC_DIGITS_SPACES),
            GetFormattedUnsigned(max, base, intMaxWithSpaces, INT32_DEC_DIGITS_SPACES));
}

/*FUNCTION**********************************************************************
 *
 * Function Name : PrintMsgRangeInt
 * Description   : Prints a message along with a range defined by parameters to
 *                 serial output.
 *
 *END**************************************************************************/
void PrintMsgRangeInt(const char *msg, int32_t min, int32_t max)
{
    char intMinWithSpaces[INT32_DEC_DIGITS_SPACES] = {0};
    char intMaxWithSpaces[INT32_DEC_DIGITS_SPACES] = {0};

    PRINTF("%s <%s; %s>: ", msg,
            GetFormattedInt(min, intMinWithSpaces, INT32_DEC_DIGITS_SPACES),
            GetFormattedInt(max, intMaxWithSpaces, INT32_DEC_DIGITS_SPACES));
}

/*FUNCTION**********************************************************************
 *
 * Function Name : UartWasCharRcv
 * Description   : Returns true if a character was received into (LP)UART
 *                 periphery.
 *
 *END**************************************************************************/
bool UartWasCharRcv()
{
#if defined(FSL_FEATURE_SOC_LPUART_COUNT) && (FSL_FEATURE_SOC_LPUART_COUNT > 0)
/* LPUART */
    return (((LPUART_Type *)(BOARD_DEBUG_UART_BASEADDR))->STAT & LPUART_STAT_RDRF_MASK) > 0;
#endif
}

/*FUNCTION**********************************************************************
 *
 * Function Name : GetUserInput
 * Description   : Reads from stdin which is attached to (LP)UART.
 *
 *END**************************************************************************/
uint8_t GetUserInput(char *str, uint8_t length, bool *quit)
{
    char c = 0;
    uint8_t read = 0;

    *quit = false;

    while (1)
    {
        c = GETCHAR();

        /* Check for new line, carriage return. */
        if ((c == '\r') || (c == '\n'))
        {
            break;
        }

        /* ESC cancels the command. */
        if (c == 27)
        {
            str[0] = c;
            str[1] = '\0';
            *quit = true;
            return 1;
        }

        /* If character is backspace, do not increment counter, we want to rewrite the last character. */
        if ((c == 8) || (c == 127))
        {
            /* Do not remove more characters than it was written. */
            if (read > 0)
            {
                PUTCHAR(c);
                read--;
                /* Write space and do backspace to remove previously written character in terminal*/
                PUTCHAR(32);
                PUTCHAR(c);
            }
        }
        else
        {
            /* Accept only number of characters given by 'length'. */
            if (read < length)
            {
                PUTCHAR(c);
                str[read] = c;
                read++;
            }
        }
    }

    if (UartWasCharRcv())
    {
        c = GETCHAR();
    }

    str[read] = '\0';

    return read;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : GetUserInputHex
 * Description   : Reads hexadecimal symbols from stdin which is attached to
 *                 (LP)UART.
 *
 *END**************************************************************************/
void GetUserInputHex(char *str, uint8_t length, bool *quit)
{
    char c = 0;
    uint8_t read = 0;

    *quit = false;

    while (read < length)
    {
        c = GETCHAR();

        /* ESC cancels the command. */
        if (c == 27)
        {
            *quit = true;
            break;
        }

        /* If character is backspace, do not increment counter, we want to rewrite the last character. */
        if ((c == 8) || (c == 127))
        {
            /* Do not remove more characters than it was written. */
            if (read > 0)
            {
                PUTCHAR(c);
                read--;
            }
        }

        if (((c >= '0') && (c <= '9')) || ((c >= 'a') && (c <= 'f')) || ((c >= 'A') && (c <= 'F')))
        {
            PUTCHAR(c);
            str[read] = c;
            read++;
        }
    }
}

/*FUNCTION**********************************************************************
 *
 * Function Name : GetUserInputIntValid
 * Description   : Reads user's input from serial input, converts it to signed
 *                 number and checks if the number is in defined range.
 *
 *END**************************************************************************/
int32_t GetUserInputIntValid(int32_t intMin, int32_t intMax, bool *quit)
{
    bool success = false;
    int32_t userInputInt = 0;
    char intMinWithSpaces[INT32_DEC_DIGITS_SPACES] = {0};
    char intMaxWithSpaces[INT32_DEC_DIGITS_SPACES] = {0};

    do {
        /* Get user input. */
        success = GetUserInputInt(&userInputInt, quit);
        if (*quit)
        {
            break;
        }

        /* Check the range. */
        success = success && ((intMin <= userInputInt) && (intMax >= userInputInt));
        if (!success)
        {
            PRINTF(USER_MSG_INV_INT_INPUT "<%s; %s>: ",
                    GetFormattedInt(intMin, intMinWithSpaces, INT32_DEC_DIGITS_SPACES),
                    GetFormattedInt(intMax, intMaxWithSpaces, INT32_DEC_DIGITS_SPACES));
        }
    } while (!success);

    return userInputInt;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : GetUserInputUnsignedValid
 * Description   : Reads user's input from serial input, converts it to unsigned
 *                 number and checks if the number is in defined range.
 *
 *END**************************************************************************/
uint32_t GetUserInputUnsignedValid(uint32_t intMin, uint32_t intMax,
    uint8_t intBase, bool *quit)
{
    bool success = false;
    uint32_t userInputInt = 0;
    char intMinWithSpaces[INT32_DEC_DIGITS_SPACES] = {0};
    char intMaxWithSpaces[INT32_DEC_DIGITS_SPACES] = {0};
    const char *strPrefix = (intBase == 16U) ? "0x" : "";

    do {
        /* Get user input. */
        success = GetUserInputUnsigned(&userInputInt, intBase, quit);
        if (*quit)
        {
            break;
        }

        /* Check the range. */
        success = success && ((intMin <= userInputInt) && (intMax >= userInputInt));
        if (!success)
        {
            PRINTF(USER_MSG_INV_INT_INPUT "<%s%s; %s%s>: ",
                    strPrefix,
                    GetFormattedUnsigned(intMin, intBase, intMinWithSpaces, INT32_DEC_DIGITS_SPACES),
                    strPrefix,
                    GetFormattedUnsigned(intMax, intBase, intMaxWithSpaces, INT32_DEC_DIGITS_SPACES));
        }
    } while (!success);

    return userInputInt;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : GetUserInputIntValid
 * Description   : Reads user's input from serial input, converts it to unsigned
 *                 number and checks if the number is in defined range
 *                 (uint8_t). It is able to recognize pressing 'enter' without
 *                 any character before.
 *
 *END**************************************************************************/
uint8_t GetUserInputUint8OrEnter(bool *enter, bool *quit)
{
    bool success = false;
    uint32_t userInputInt = 0;

    do {
        /* Get user input. */
        success = GetUserInputUnsignedOrEnter(&userInputInt, 10U, enter, quit);
        if (*quit)
        {
            break;
        }

        /* Check the range. */
        success = success && (userInputInt <= 255);
        if (!success)
        {
            PRINTF("\r\n"USER_MSG_INV_INT_INPUT "<0; 255>: ");
        }
    } while (!success);

    return userInputInt;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : GetUserInputUnsigned
 * Description   : Reads user's input from serial console, checks and converts
 *                 it to unsigned 32 bit number.
 *
 *END**************************************************************************/
bool GetUserInputUnsigned(uint32_t *intRes, uint8_t base, bool *quit)
{
    char userInputStr[12] = {0};
    char *parseEndPtr = NULL;
    uint8_t readLen = 0U;
    bool success = false;

    readLen = GetUserInput(userInputStr, 11, quit);
    PRINTF("\r\n");

    if (readLen > 0U && *quit == false)
    {
        errno = 0;
        *intRes = strtoul(userInputStr, &parseEndPtr, base);

        /* The whole string must be parsed successfully. */
        success = (parseEndPtr != userInputStr) && (*parseEndPtr == '\0') &&
                (ERANGE != errno);
    }

    return success;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : GetUserHexInputUnsigned
 * Description   : Reads user's hex input from serial console, checks and converts
 *                 it to unsigned 32 bit number.
 *
 *END**************************************************************************/
bool GetUserHexInputUnsigned(uint32_t *intRes, uint8_t base, bool *quit, uint8_t max_len, uint8_t *real_len)
{
    char userInputStr[12] = {0};
    char *parseEndPtr = NULL;
    uint8_t readLen = 0U;
    bool success = false;

    readLen = GetUserInput(userInputStr, max_len, quit);
    *real_len = readLen;

    PRINTF("\r\n");

    if (readLen > 0U && *quit == false)
    {
        errno = 0;
        *intRes = strtoul(userInputStr, &parseEndPtr, base);

        /* The whole string must be parsed successfully. */
        success = (parseEndPtr != userInputStr) && (*parseEndPtr == '\0') &&
                (ERANGE != errno);
    }

    return success;
}

/*******************************************************************************
 *                      Static functions definitions
 ******************************************************************************/

/*FUNCTION**********************************************************************
 *
 * Function Name : GetUserInputInt
 * Description   : Reads user's input from serial console, checks and converts
 *                 it to signed 32 bit number.
 *
 *END**************************************************************************/
static bool GetUserInputInt(int32_t *intRes, bool *quit)
{
    char userInputStr[12] = {0};
    char *parseEndPtr = NULL;
    uint8_t readLen = 0U;
    bool success = false;

    readLen = GetUserInput(userInputStr, 11, quit);
    PRINTF("\r\n");

    if (readLen > 0U && *quit == false)
    {
        errno = 0;
        *intRes = strtol(userInputStr, &parseEndPtr, 10);

        /* The whole string must be parsed successfully. */
        success = (parseEndPtr != userInputStr) && (*parseEndPtr == '\0') &&
                (ERANGE != errno);
    }

    return success;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : GetUserInputUnsignedOrEnter
 * Description   : Reads user's input from serial console, checks and converts
 *                 it to unsigned 32 bit number. It is able to recognize
 *                 pressing 'enter' without any character before.
 *
 *END**************************************************************************/
static bool GetUserInputUnsignedOrEnter(uint32_t *intRes, uint8_t base,
    bool *enterOnly, bool *quit)
{
    char userInputStr[12] = {0};
    char *parseEndPtr = NULL;
    uint8_t readLen = 0U;
    bool success = false;

    readLen = GetUserInput(userInputStr, 11, quit);

    if (*quit == true)
    {
        success = false;
        *enterOnly = false;
        *intRes = 0;
        return false;
    }

    if (readLen > 0U)
    {
        errno = 0;
        *intRes = strtoul(userInputStr, &parseEndPtr, base);

        /* The whole string must be parsed successfully. */
        success = (parseEndPtr != userInputStr) && (*parseEndPtr == '\0') &&
                (ERANGE != errno);

        *enterOnly = false;
    }
    else
    {
        success = true;
        *enterOnly = true;
        *intRes = 0;
    }

    return success;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : GetFormattedNum
 * Description   : Puts a space after defined number of character.
 *
 *END**************************************************************************/
static char *GetFormattedNum(char *strNumRes, uint8_t numLen,
    uint8_t strNumResLen, uint8_t charsBeforeSpace)
{
    uint8_t i = 0U;
    uint8_t numSpaces = 0U;
    char *dstPtr = NULL;
    char *srcPtr = NULL;

    assert((charsBeforeSpace >= 2U) && (charsBeforeSpace <= 4U));
    assert(0U < numLen);
    assert(0U < strNumResLen);
    assert(NULL != strNumRes);

    numSpaces = numLen / charsBeforeSpace;
    numSpaces = ((numLen % charsBeforeSpace) == 0U) ? numSpaces - 1U : numSpaces;
    assert((numSpaces + numLen) < strNumResLen);

    if (((numSpaces + numLen) < strNumResLen) && (0U < numSpaces))
    {
        dstPtr = strNumRes + (numSpaces + (numLen - 1U));
        srcPtr = strNumRes + (numLen - 1U);

        for (i = 1U; i <= numLen; i++)
        {
            MoveDigitChar(&srcPtr, &dstPtr, i, numLen, charsBeforeSpace);
        }
    }

    return strNumRes;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : GetFormattedInt
 * Description   : Converts a signed number to string and insert a space after
 *                 3 digits. Appends a null character at the end.
 *
 *END**************************************************************************/
static char *GetFormattedInt(int32_t number, char *strRes, uint8_t strResLen)
{
    int numLen = 0;
    char *strResTemp = strRes;

    numLen = snprintf(strRes, strResLen, "%ld", number);

    if ((numLen >= 0) && (numLen < strResLen))
    {
        if (number < 0)
        {
            /* Skip the sign. */
            numLen--;
            strResTemp++;
        }
        /* Note: strRes is updated in this function. */
        GetFormattedNum(strResTemp, numLen, strResLen, 3U);
    }

    return strRes;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : GetFormattedUnsigned
 * Description   : Converts an unsigned number to string and insert a space
 *                 after 3 or 4 digits (3 for decimal representation, 4 for
 *                 hexadecimal). Appends a null character at the end.
 *
 *END**************************************************************************/
static char *GetFormattedUnsigned(uint32_t number, uint8_t base, char *strRes,
        uint8_t strResLen)
{
    int numLen = 0;
    char *strResTemp = strRes;
    char *format = (base == 16U) ? "%x" : "%u";
    uint8_t charsBeforeSpace = (base == 16U) ? 4U : 3U;

    numLen = snprintf(strRes, strResLen, format, number, charsBeforeSpace);

    if ((numLen >= 0) && (numLen < strResLen))
    {
        /* Note: strRes is updated in this function. */
        GetFormattedNum(strResTemp, numLen, strResLen, charsBeforeSpace);
    }

    return strRes;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : MoveDigitChar
 * Description   : Moves a character pointed by srcPtr to dstPtr. It inserts
 *                 a space after specified number of characters.
 *
 *END**************************************************************************/
static void MoveDigitChar(char **srcPtr, char **dstPtr, uint8_t pos,
    uint8_t numLen, uint8_t charsBeforeSpace)
{
    /* Move a character to new position. */
    **dstPtr = **srcPtr;
    /* Set pointers to next position. */
    (*dstPtr)--;
    (*srcPtr)--;

    /* Insert space after specified number of digits. */
    if (((pos % charsBeforeSpace) == 0U) && (pos < numLen))
    {
        **dstPtr = ' ';
        (*dstPtr)--;
    }
}

/*******************************************************************************
 * EOF
 ******************************************************************************/
