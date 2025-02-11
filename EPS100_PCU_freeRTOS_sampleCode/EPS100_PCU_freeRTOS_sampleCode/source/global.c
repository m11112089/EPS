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
#include "liscoDriver/msp430_uart.h"
#include "source/sendTelemetry.h"
#include "source/printk.h"


void wait_ms(int waitingTime_in_ms)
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

void uint8_to_hex_string(uint8_t num, char output[5]) {
    const char hex_chars[] = "0123456789abcdef";
    output[0] = '0';
    output[1] = 'x';
    output[2] = hex_chars[(num >> 4) & 0x0F];
    output[3] = hex_chars[num & 0x0F];
    output[4] = '\0';
}


void uint8x2_to_uint16_str(const uint8_t MSB, const uint8_t LSB, char output[6]) {
    uint16_t num = 0;
    num = (MSB << 8) | LSB;

    int i = 0;
    uint16_t temp = num;

    do {
        i++;
        temp /= 10;
    } while (temp != 0);

    output[i] = '\0';

    while (num != 0) {
        output[--i] = (num % 10) + '0';
        num /= 10;
    }

    if (i == 1) {
        output[0] = '0';
        output[1] = '\0';
    }
}


void uint8x2_to_int16_str(uint8_t MSB, uint8_t LSB, char output[7])
{
    uint16_t num = 0;
    num = (MSB << 8) | LSB;
    if (num > (uint16_t)32767) {
        output[0] = '-';
        num = (uint16_t)65535 - num;
        num++;
    } else {
        output[0] = '+';
    }

    int i = 1;
    uint16_t temp = num;

    do {
        i++;
        temp /= 10;
    } while (temp != 0);

    output[i] = '\0';

    while (num != 0) {
        output[--i] = (num % 10) + '0';
        num /= 10;
    }

    if (i == 2) {
        output[1] = '0';
        output[2] = '\0';
    }
}


// Display debug information
#if DISPLAY_DEBUG_INFO == 1
    // These variables should be defined to be static const char arrays,
    // not the local variables in the function. That is because the local
    // variables created in the stack will run out of the stack space of
    // the FreeRTOS task, and the program will crash.

    // Constant strings for the debug print
    // static const char Dlen[] = "DATA_LEN: ";
    // static const char code[] = "\nCODE: ";
    static const char spx[] = "\nSPX[4]: [";
    static const char spy[] = "]\nSPY[4]: [";
    static const char spz[] = "]\nSPZ[4]: [";
    static const char PCBAS_TEMP[] = "\nPCBA_TEMP[3]: [";
    static const char comma[] = ", ";

    // Variables from ADCs and packet information
    static char spxV[6];
    static char spxI[6];
    static char MPPTxV[6];
    static char MPPTxI[6];
    static char spyV[6];
    static char spyI[6];
    static char spyI[6];
    static char spyI[6];
    static char spyI[6];
    static char MPPTyV[6];
    static char MPPTyI[6];
    static char spzV[6];
    static char spzV[6];
    static char spzI[6];
    static char MPPTzV[6];
    static char MPPTzI[6];

    static char pcba_temp_pcu[6];

    // Print the analog housekeeping data via the defined UART CONSOLE_PORT
    void debug_print_analog_housekeeping(void)
    {

        // PCU analog housekeeping data to strings
        uint8x2_to_uint16_str(analogHkDataPckt.spx_voltage_Msb,analogHkDataPckt.spx_voltage_Lsb,spxV);
        uint8x2_to_uint16_str(analogHkDataPckt.spx_current_Msb,analogHkDataPckt.spx_current_Lsb,spxI);
        uint8x2_to_uint16_str(analogHkDataPckt.mpptx_voltage_Msb,analogHkDataPckt.mpptx_voltage_Lsb,MPPTxV);
        uint8x2_to_uint16_str(analogHkDataPckt.mpptx_current_Msb,analogHkDataPckt.mpptx_current_Lsb,MPPTxI);
        uint8x2_to_uint16_str(analogHkDataPckt.spy_voltage_Msb,analogHkDataPckt.spy_voltage_Lsb,spyV);
        uint8x2_to_uint16_str(analogHkDataPckt.spy_current_Msb,analogHkDataPckt.spy_current_Lsb,spyI);
        uint8x2_to_uint16_str(analogHkDataPckt.mppty_voltage_Msb,analogHkDataPckt.mppty_voltage_Lsb,MPPTyV);
        uint8x2_to_uint16_str(analogHkDataPckt.mppty_current_Msb,analogHkDataPckt.mppty_current_Lsb,MPPTyI);
        uint8x2_to_uint16_str(analogHkDataPckt.spz_voltage_Msb,analogHkDataPckt.spz_voltage_Lsb,spzV);
        uint8x2_to_uint16_str(analogHkDataPckt.spz_current_Msb,analogHkDataPckt.spz_current_Lsb,spzI);
        uint8x2_to_uint16_str(analogHkDataPckt.mpptz_voltage_Msb,analogHkDataPckt.mpptz_voltage_Lsb,MPPTzV);
        uint8x2_to_uint16_str(analogHkDataPckt.mpptz_current_Msb,analogHkDataPckt.mpptz_current_Lsb,MPPTzI);


        // PCBA analog housekeeping data to strings
        uint8x2_to_uint16_str(analogHkDataPckt.pcu_pcba_temp_Msb, analogHkDataPckt.pcu_pcba_temp_Lsb, pcba_temp_pcu);



        // Print PCU solar Panels' analog housekeeping data
        printk(spx);
        printk(spxV); printk(comma); printk(spxI); printk(comma);
        printk(MPPTxV); printk(comma); printk(MPPTxI);
        printk(spy);
        printk(spyV); printk(comma); printk(spyI); printk(comma);
        printk(MPPTyV); printk(comma); printk(MPPTyI);
        printk(spz);
        printk(spzV); printk(comma); printk(spzI); printk(comma);
        printk(MPPTzV); printk(comma); printk(MPPTzI);
        printk("]\n");

        // Print PCBA temperature (PDU, PCU, and BMU)
        printk(PCBAS_TEMP); printk("0"); printk(comma); printk(pcba_temp_pcu); printk(comma);
        printk("0");
        printk("]\n");
    }
#endif

