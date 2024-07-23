/*
 * global.c
 *
 *  Created on: Oct 17, 2023
 *      Author: bensh
 */

#include <global.h>

void wait_ms
(
        int waitingTime_in_ms
)
{
    int count;
    for (count = 0; count < waitingTime_in_ms; count++)
    {
        __delay_cycles(16000);
    }
}

uint8_t* int16ToInt8(uint16_t data, uint8_t dataArr[2])
{
    dataArr[0] = data>>8;
    dataArr[1] = data;
    return dataArr;
}
