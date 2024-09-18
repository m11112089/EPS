/**
 * ************************************************************************
 * 
 * @file global.c
 * @brief This file contains the implement of global functions.
 * @details For the use of functions, please see global.h.
 * @author bensh / Wayne Lee
 * @date 2024-09-16 (Created: 2023-10-17)
 * 
 * ************************************************************************
 * @copyright Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


// List of Includes
#include "source/global.h"


void wait_ms(int waitingTime_in_ms)
{
    int count;
    for (count = 0; count < waitingTime_in_ms; count++)
    {
        __delay_cycles(16000);  // this value may change based on your
                                // clock configuration
    }
}


uint8_t* int16ToInt8(uint16_t data, uint8_t dataArr[2])
{
    dataArr[0] = data>>8;
    dataArr[1] = data;
    return dataArr;
}


void uint8_to_hex_string(uint8_t num, char output[5]) {
    const char hex_chars[] = "0123456789abcdef";
    output[0] = '0';
    output[1] = 'x';
    output[2] = hex_chars[(num >> 4) & 0x0F];
    output[3] = hex_chars[num & 0x0F];
    output[4] = '\0';
}
