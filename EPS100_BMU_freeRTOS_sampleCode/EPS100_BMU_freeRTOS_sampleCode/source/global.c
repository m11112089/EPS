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
#include "source/printk.h"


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


// hex to char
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

// For bq40z50 current
void uint8x2_to_int16_str(uint8_t MSB, uint8_t LSB, char output[7]) {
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
    static const char PACK1_VSNS[] = "PACK1_VSNS[5]: [";
    static const char PACK1_ISNS[] = "]\nPACK1_ISNS: ";
    static const char PACK1_VSNS_HTR[] = "\nPACK1_VSNS_HTR: ";
    static const char PACK1_ISNS_HTR[] = "\nPACK1_ISNS_HTR: ";
    static const char PACK1_BAT_TEMP[] = "\nPACK1_TEMP[2]: [";
    static const char PACK2_VSNS[] = "]\nPACK2_VSNS[5]: [";
    static const char PACK2_ISNS[] = "]\nPACK2_ISNS: ";
    static const char PACK2_VSNS_HTR[] = "\nPACK2_VSNS_HTR: ";
    static const char PACK2_ISNS_HTR[] = "\nPACK2_ISNS_HTR: ";
    static const char PACK2_BAT_TEMP[] = "\nPACK2_TEMP[2]: [";
    static const char PACK3_VSNS[] = "]\nPACK3_VSNS[5]: [";
    static const char PACK3_ISNS[] = "]\nPACK3_ISNS: ";
    static const char PACK3_VSNS_HTR[] = "\nPACK3_VSNS_HTR: ";
    static const char PACK3_ISNS_HTR[] = "\nPACK3_ISNS_HTR: ";
    static const char PACK3_BAT_TEMP[] = "\nPACK3_TEMP[2]: [";
    static const char PCBAS_TEMP[] = "]\nPCBA_TEMP[3]: [";
    static const char comma[] = ", ";
    static char pack1_tot[6];
    static char pack1_cell1[6];
    static char pack1_cell2[6];
    static char pack1_cell3[6];
    static char pack1_cell4[6];
    static char pack1_isns[7];
    static char pack1_htr_vsns[6];
    static char pack1_htr_isns[7];
    static char pack1_htr_vsns[6];
    static char pack1_temp1[6];
    static char pack1_temp2[6];
    static char pack2_tot[6];
    static char pack2_cell1[6];
    static char pack2_cell2[6];
    static char pack2_cell3[6];
    static char pack2_cell4[6];
    static char pack2_isns[7];
    static char pack2_htr_vsns[6];
    static char pack2_htr_isns[7];
    static char pack2_htr_vsns[6];
    static char pack2_temp1[6];
    static char pack2_temp2[6];
    static char pack3_tot[6];
    static char pack3_cell1[6];
    static char pack3_cell2[6];
    static char pack3_cell3[6];
    static char pack3_cell4[6];
    static char pack3_isns[7];
    static char pack3_htr_vsns[6];
    static char pack3_htr_isns[7];
    static char pack3_htr_vsns[6];
    static char pack3_temp1[6];
    static char pack3_temp2[6];
    static char pcba_temp_bmu[6];

    void debug_print_analog_housekeeping(void) {
            uint8x2_to_uint16_str(analogHkDataPckt.pack1_voltage_Msb, analogHkDataPckt.pack1_voltage_Lsb, pack1_tot);
            uint8x2_to_uint16_str(analogHkDataPckt.pack1Cell1_voltage_Msb, analogHkDataPckt.pack1Cell1_voltage_Lsb, pack1_cell1);
            uint8x2_to_uint16_str(analogHkDataPckt.pack1Cell2_voltage_Msb, analogHkDataPckt.pack1Cell2_voltage_Lsb, pack1_cell2);
            uint8x2_to_uint16_str(analogHkDataPckt.pack1Cell3_voltage_Msb, analogHkDataPckt.pack1Cell3_voltage_Lsb, pack1_cell3);
            uint8x2_to_uint16_str(analogHkDataPckt.pack1Cell4_voltage_Msb, analogHkDataPckt.pack1Cell4_voltage_Lsb, pack1_cell4);
            uint8x2_to_int16_str(analogHkDataPckt.pack1_current_Msb, analogHkDataPckt.pack1_current_Lsb, pack1_isns);
            uint8x2_to_uint16_str(analogHkDataPckt.pack1Heater_voltage_Msb, analogHkDataPckt.pack1Heater_voltage_Lsb, pack1_htr_vsns);
            uint8x2_to_int16_str(analogHkDataPckt.pack1Heater_current_Msb, analogHkDataPckt.pack1Heater_current_Lsb, pack1_htr_isns);
            uint8x2_to_uint16_str(analogHkDataPckt.pack1Temp1_Msb, analogHkDataPckt.pack1Temp1_Lsb, pack1_temp1);
            uint8x2_to_uint16_str(analogHkDataPckt.pack1Temp2_Msb, analogHkDataPckt.pack1Temp2_Lsb, pack1_temp2);
            uint8x2_to_uint16_str(analogHkDataPckt.pack2_voltage_Msb, analogHkDataPckt.pack2_voltage_Lsb, pack2_tot);
            uint8x2_to_uint16_str(analogHkDataPckt.pack2Cell1_voltage_Msb, analogHkDataPckt.pack2Cell1_voltage_Lsb, pack2_cell1);
            uint8x2_to_uint16_str(analogHkDataPckt.pack2Cell2_voltage_Msb, analogHkDataPckt.pack2Cell2_voltage_Lsb, pack2_cell2);
            uint8x2_to_uint16_str(analogHkDataPckt.pack2Cell3_voltage_Msb, analogHkDataPckt.pack2Cell3_voltage_Lsb, pack2_cell3);
            uint8x2_to_uint16_str(analogHkDataPckt.pack2Cell4_voltage_Msb, analogHkDataPckt.pack2Cell4_voltage_Lsb, pack2_cell4);
            uint8x2_to_int16_str(analogHkDataPckt.pack2_current_Msb, analogHkDataPckt.pack2_current_Lsb, pack2_isns);
            uint8x2_to_uint16_str(analogHkDataPckt.pack2Heater_voltage_Msb, analogHkDataPckt.pack2Heater_voltage_Lsb, pack2_htr_vsns);
            uint8x2_to_int16_str(analogHkDataPckt.pack2Heater_current_Msb, analogHkDataPckt.pack2Heater_current_Lsb, pack2_htr_isns);
            uint8x2_to_uint16_str(analogHkDataPckt.pack2Temp1_Msb, analogHkDataPckt.pack2Temp1_Lsb, pack2_temp1);
            uint8x2_to_uint16_str(analogHkDataPckt.pack2Temp2_Msb, analogHkDataPckt.pack2Temp2_Lsb, pack2_temp2);
            uint8x2_to_uint16_str(analogHkDataPckt.pack3_voltage_Msb, analogHkDataPckt.pack3_voltage_Lsb, pack3_tot);
            uint8x2_to_uint16_str(analogHkDataPckt.pack3Cell1_voltage_Msb, analogHkDataPckt.pack3Cell1_voltage_Lsb, pack3_cell1);
            uint8x2_to_uint16_str(analogHkDataPckt.pack3Cell2_voltage_Msb, analogHkDataPckt.pack3Cell2_voltage_Lsb, pack3_cell2);
            uint8x2_to_uint16_str(analogHkDataPckt.pack3Cell3_voltage_Msb, analogHkDataPckt.pack3Cell3_voltage_Lsb, pack3_cell3);
            uint8x2_to_uint16_str(analogHkDataPckt.pack3Cell4_voltage_Msb, analogHkDataPckt.pack3Cell4_voltage_Lsb, pack3_cell4);
            uint8x2_to_int16_str(analogHkDataPckt.pack3_current_Msb, analogHkDataPckt.pack3_current_Lsb, pack3_isns);
            uint8x2_to_uint16_str(analogHkDataPckt.pack3Heater_voltage_Msb, analogHkDataPckt.pack3Heater_voltage_Lsb, pack3_htr_vsns);
            uint8x2_to_int16_str(analogHkDataPckt.pack3Heater_current_Msb, analogHkDataPckt.pack3Heater_current_Lsb, pack3_htr_isns);
            uint8x2_to_uint16_str(analogHkDataPckt.pack3Temp1_Msb, analogHkDataPckt.pack3Temp1_Lsb, pack3_temp1);
            uint8x2_to_uint16_str(analogHkDataPckt.pack3Temp2_Msb, analogHkDataPckt.pack3Temp2_Lsb, pack3_temp2);
            uint8x2_to_uint16_str(analogHkDataPckt.bmuPcbTemp_Msb, analogHkDataPckt.bmuPcbTemp_Lsb, pcba_temp_bmu);

            printk(PACK1_VSNS);
            printk(pack1_tot); printk(comma); printk(pack1_cell1); printk(comma);
            printk(pack1_cell2); printk(comma); printk(pack1_cell3); printk(comma); printk(pack1_cell4);
            printk(PACK1_ISNS); printk(pack1_isns);
            printk(PACK1_VSNS_HTR); printk(pack1_htr_vsns); printk(PACK1_ISNS_HTR); printk(pack1_htr_isns);
            printk(PACK1_BAT_TEMP); printk(pack1_temp1); printk(comma); printk(pack1_temp2);
            printk(PACK2_VSNS);
            printk(pack2_tot); printk(comma); printk(pack2_cell1); printk(comma);
            printk(pack2_cell2); printk(comma); printk(pack2_cell3); printk(comma); printk(pack2_cell4);
            printk(PACK2_ISNS); printk(pack2_isns);
            printk(PACK2_VSNS_HTR); printk(pack2_htr_vsns); printk(PACK2_ISNS_HTR); printk(pack2_htr_isns);
            printk(PACK2_BAT_TEMP); printk(pack2_temp1); printk(comma); printk(pack2_temp2);
            printk(PACK3_VSNS);
            printk(pack3_tot); printk(comma); printk(pack3_cell1); printk(comma);
            printk(pack3_cell2); printk(comma); printk(pack3_cell3); printk(comma); printk(pack3_cell4);
            printk(PACK3_ISNS); printk(pack3_isns);
            printk(PACK3_VSNS_HTR); printk(pack3_htr_vsns); printk(PACK3_ISNS_HTR); printk(pack3_htr_isns);
            printk(PACK3_BAT_TEMP); printk(pack3_temp1); printk(comma); printk(pack3_temp2);

            printk(PCBAS_TEMP); printk("0"); printk(comma); printk("0"); printk(comma);
            printk(pcba_temp_bmu);
            printk("]\n\n");
    }
#endif
