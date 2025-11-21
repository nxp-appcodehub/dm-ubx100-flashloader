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
 * uart_input.h
 *
 * v1.0.0
 *
 * This module implements functions for getting user input from console.
 */

#ifndef UART_INPUT_H_
#define UART_INPUT_H_

/*******************************************************************************
 *                                Includes
 ******************************************************************************/
#include "fsl_common.h"

/*******************************************************************************
 *                               Definitions
 ******************************************************************************/

/*******************************************************************************
 *                               Data types
 ******************************************************************************/

/*******************************************************************************
 *                            External variables
 ******************************************************************************/

/*******************************************************************************
 *                             API prototypes
 ******************************************************************************/

/*!
 * @brief Prints a message along with a range defined by parameters to serial
 * output.
 *
 * Printed message is a challenge for the user to put a number in defined range.
 * Min. and max. are unsigned.
 *
 * @param msg Message to printed.
 * @param min Min. value.
 * @param max Max. value.
 * @param base Desired numbers base (min, max). Supported values: 10, 16.
 */
void PrintMsgRangeUint(const char *msg, uint32_t min, uint32_t max,
        uint8_t base);

/*!
 * @brief Prints a message along with a range defined by parameters to serial
 * output.
 *
 * Printed message is a challenge for the user to put a number in defined range.
 * Min. and max. are signed.
 *
 * @param msg Message to printed.
 * @param min Min. value.
 * @param max Max. value.
 */
void PrintMsgRangeInt(const char *msg, int32_t min, int32_t max);

/*!
 * @brief Returns true if a character was received into (LP)UART periphery.
 *
 * @return True in case of received byte, false otherwise.
 */
bool UartWasCharRcv();

/*!
 * @brief Reads from stdin which is attached to (LP)UART.
 *
 * Input is limited by given length and user must press enter to
 * confirm message.
 *
 * @param str     Pointer to the memory where to store input string.
 * @param length  Maximal expected length of the input string.
 *                Without null-terminating character.
 * @param quit    Indicates if the user wants to cancel current command.
 *
 * @return Number of actually read characters.
 */
uint8_t GetUserInput(char *str, uint8_t length, bool *quit);

/*!
 * @brief Reads hexadecimal symbols from stdin which is attached to (LP)UART.
 *
 * Other symbols than A-F, a-f, 0-9, ESC and BACKSPACE are ignored.
 * After reading specified number of symbols, the function ends automatically,
 * without pressing enter.
 *
 * @param str     Pointer to the memory where to store input string.
 * @param length  Number of hexadecimal symbols.
 * @param quit    Indicates if the user wants to cancel current command.
 *
 * @return Number of actually read characters.
 */
void GetUserInputHex(char *str, uint8_t length, bool *quit);

/*!
 * @brief Reads user's input from serial input, converts it to signed number
 * and checks if the number is in defined range.
 *
 * It prints a new challenge message when input string is not valid and continues
 * until the user puts a correct value.
 *
 * The function can be interrupted by receiving 'Esc'.
 *
 * @param intMin  Min. value of the number.
 * @param intMax  Max. value of the number.
 * @param quit    True when user pressed 'Esc'.
 *
 * @return Number read from serial input.
 */
int32_t GetUserInputIntValid(int32_t intMin, int32_t intMax, bool *quit);

/*!
 * @brief Reads user's input from serial input, converts it to unsigned number
 * and checks if the number is in defined range.
 *
 * It prints a new challenge message when input string is not valid and continues
 * until the user puts a correct value.
 *
 * The function can be interrupted by receiving 'Esc'.
 *
 * @param intMin  Min. value of the number.
 * @param intMax  Max. value of the number.
 * @param intBase Expected number base.
 * @param quit    True when user pressed 'Esc'.
 *
 * @return Number read from serial input.
 */
uint32_t GetUserInputUnsignedValid(uint32_t intMin, uint32_t intMax,
    uint8_t intBase, bool *quit);

/*!
 * @brief Reads user's input from serial input, converts it to unsigned number
 * and checks if the number is in defined range (uint8_t). It is able to
 * recognize pressing 'enter' without any character before.
 *
 * It prints a new challenge message when input string is not valid and continues
 * until the user puts a correct value.
 *
 * The function can be interrupted by receiving 'Esc'.
 *
 * @param enter True when user pressed only 'Enter'.
 * @param quit  True when user pressed 'Esc'.
 *
 * @return Number read from serial input.
 */
uint8_t GetUserInputUint8OrEnter(bool *enter, bool *quit);

/*!
 * @brief Reads user's input from serial console, checks and converts
 * it to unsigned 32 bit number.
 *
 * @param intRes	Data entered by user.
 * @param base		Number system.
 * @param quit		Flag for command cancellation.
 */
bool GetUserInputUnsigned(uint32_t *intRes, uint8_t base, bool *quit);

/*!
 * @brief Reads user's hex input from serial console, checks and converts
 * it to unsigned 32 bit number.
 *
 * @param intRes	Data entered by user.
 * @param base		Number system.
 * @param quit		Flag for command cancellation.
 */
bool GetUserHexInputUnsigned(uint32_t *intRes, uint8_t base, bool *quit, uint8_t max_len, uint8_t *real_len);



#endif /* UART_INPUT_H_ */
/*******************************************************************************
 * EOF
 ******************************************************************************/
