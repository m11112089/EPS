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

    #define U16(msb, lsb) ((uint16_t)(((msb) << 8) | (lsb)))
    #define S16(msb, lsb) ((int16_t)(((msb) << 8) | (lsb)))

    void debug_print_analog_housekeeping(void) {
        printk("PACK1_VSNS[5]: [%u, %u, %u, %u, %u]",
            U16(analogHkDataPckt.pack1_voltage_Msb, analogHkDataPckt.pack1_voltage_Lsb),
            U16(analogHkDataPckt.pack1Cell1_voltage_Msb, analogHkDataPckt.pack1Cell1_voltage_Lsb),
            U16(analogHkDataPckt.pack1Cell2_voltage_Msb, analogHkDataPckt.pack1Cell2_voltage_Lsb),
            U16(analogHkDataPckt.pack1Cell3_voltage_Msb, analogHkDataPckt.pack1Cell3_voltage_Lsb),
            U16(analogHkDataPckt.pack1Cell4_voltage_Msb, analogHkDataPckt.pack1Cell4_voltage_Lsb)
        );

        printk("\nPACK1_ISNS: %d", S16(analogHkDataPckt.pack1_current_Msb, analogHkDataPckt.pack1_current_Lsb));
        printk("\nPACK1_VSNS_HTR: %u", U16(analogHkDataPckt.pack1Heater_voltage_Msb, analogHkDataPckt.pack1Heater_voltage_Lsb));
        printk("\nPACK1_ISNS_HTR: %d", S16(analogHkDataPckt.pack1Heater_current_Msb, analogHkDataPckt.pack1Heater_current_Lsb));
        printk("\nPACK1_TEMP[2]: [%u, %u]",
            U16(analogHkDataPckt.pack1Temp1_Msb, analogHkDataPckt.pack1Temp1_Lsb),
            U16(analogHkDataPckt.pack1Temp2_Msb, analogHkDataPckt.pack1Temp2_Lsb)
        );

        printk("\nPACK2_VSNS[5]: [%u, %u, %u, %u, %u]",
            U16(analogHkDataPckt.pack2_voltage_Msb, analogHkDataPckt.pack2_voltage_Lsb),
            U16(analogHkDataPckt.pack2Cell1_voltage_Msb, analogHkDataPckt.pack2Cell1_voltage_Lsb),
            U16(analogHkDataPckt.pack2Cell2_voltage_Msb, analogHkDataPckt.pack2Cell2_voltage_Lsb),
            U16(analogHkDataPckt.pack2Cell3_voltage_Msb, analogHkDataPckt.pack2Cell3_voltage_Lsb),
            U16(analogHkDataPckt.pack2Cell4_voltage_Msb, analogHkDataPckt.pack2Cell4_voltage_Lsb)
        );

        printk("\nPACK2_ISNS: %d", S16(analogHkDataPckt.pack2_current_Msb, analogHkDataPckt.pack2_current_Lsb));
        printk("\nPACK2_VSNS_HTR: %u", U16(analogHkDataPckt.pack2Heater_voltage_Msb, analogHkDataPckt.pack2Heater_voltage_Lsb));
        printk("\nPACK2_ISNS_HTR: %d", S16(analogHkDataPckt.pack2Heater_current_Msb, analogHkDataPckt.pack2Heater_current_Lsb));
        printk("\nPACK2_TEMP[2]: [%u, %u]",
            U16(analogHkDataPckt.pack2Temp1_Msb, analogHkDataPckt.pack2Temp1_Lsb),
            U16(analogHkDataPckt.pack2Temp2_Msb, analogHkDataPckt.pack2Temp2_Lsb)
        );

        printk("\nPACK3_VSNS[5]: [%u, %u, %u, %u, %u]",
            U16(analogHkDataPckt.pack3_voltage_Msb, analogHkDataPckt.pack3_voltage_Lsb),
            U16(analogHkDataPckt.pack3Cell1_voltage_Msb, analogHkDataPckt.pack3Cell1_voltage_Lsb),
            U16(analogHkDataPckt.pack3Cell2_voltage_Msb, analogHkDataPckt.pack3Cell2_voltage_Lsb),
            U16(analogHkDataPckt.pack3Cell3_voltage_Msb, analogHkDataPckt.pack3Cell3_voltage_Lsb),
            U16(analogHkDataPckt.pack3Cell4_voltage_Msb, analogHkDataPckt.pack3Cell4_voltage_Lsb)
        );

        printk("\nPACK3_ISNS: %d", S16(analogHkDataPckt.pack3_current_Msb, analogHkDataPckt.pack3_current_Lsb));
        printk("\nPACK3_VSNS_HTR: %u", U16(analogHkDataPckt.pack3Heater_voltage_Msb, analogHkDataPckt.pack3Heater_voltage_Lsb));
        printk("\nPACK3_ISNS_HTR: %d", S16(analogHkDataPckt.pack3Heater_current_Msb, analogHkDataPckt.pack3Heater_current_Lsb));
        printk("\nPACK3_TEMP[2]: [%u, %u]",
            U16(analogHkDataPckt.pack3Temp1_Msb, analogHkDataPckt.pack3Temp1_Lsb),
            U16(analogHkDataPckt.pack3Temp2_Msb, analogHkDataPckt.pack3Temp2_Lsb)
        );

        printk("\nPCBA_TEMP[3]: [0, 0, %u]\n\n", U16(analogHkDataPckt.bmuPcbTemp_Msb, analogHkDataPckt.bmuPcbTemp_Lsb));
    }

    void debug_print_digital_housekeeping(void) {
        printk("EPS mode: %u\n\n", digitalHkDataPckt.epsMode);
        
        printk("Pack1 SOC: %u\n", digitalHkDataPckt.pack1_soc);
        printk("Pack1 nCycles: %u\n",
            U16(digitalHkDataPckt.pack1_nCycles_Msb, digitalHkDataPckt.pack1_nCycles_Lsb)
        );
        printk("Pack1 maxTemp[2]: [%u, %u]\n",
            U16(digitalHkDataPckt.pack1_maxTemp1_Msb, digitalHkDataPckt.pack1_maxTemp1_Lsb),
            U16(digitalHkDataPckt.pack1_maxTemp2_Msb, digitalHkDataPckt.pack1_maxTemp2_Lsb)
        );
        printk("Pack1 minTemp[2]: [%u, %u]\n\n",
            U16(digitalHkDataPckt.pack1_minTemp1_Msb, digitalHkDataPckt.pack1_minTemp1_Lsb),
            U16(digitalHkDataPckt.pack1_minTemp2_Msb, digitalHkDataPckt.pack1_minTemp2_Lsb)
        );

        printk("Pack2 SOC: %u\n", digitalHkDataPckt.pack2_soc);
        printk("Pack2 nCycles: %u\n",
            U16(digitalHkDataPckt.pack2_nCycles_Msb, digitalHkDataPckt.pack2_nCycles_Lsb)
        );
        printk("Pack2 maxTemp[2]: [%u, %u]\n",
            U16(digitalHkDataPckt.pack2_maxTemp1_Msb, digitalHkDataPckt.pack2_maxTemp1_Lsb),
            U16(digitalHkDataPckt.pack2_maxTemp2_Msb, digitalHkDataPckt.pack2_maxTemp2_Lsb)
        );
        printk("Pack2 minTemp[2]: [%u, %u]\n\n",
            U16(digitalHkDataPckt.pack2_minTemp1_Msb, digitalHkDataPckt.pack2_minTemp1_Lsb),
            U16(digitalHkDataPckt.pack2_minTemp2_Msb, digitalHkDataPckt.pack2_minTemp2_Lsb)
        );

        printk("Pack3 SOC: %u\n", digitalHkDataPckt.pack3_soc);
        printk("Pack3 nCycles: %u\n",
            U16(digitalHkDataPckt.pack3_nCycles_Msb, digitalHkDataPckt.pack3_nCycles_Lsb)
        );
        printk("Pack3 maxTemp[2]: [%u, %u]\n",
            U16(digitalHkDataPckt.pack3_maxTemp1_Msb, digitalHkDataPckt.pack3_maxTemp1_Lsb),
            U16(digitalHkDataPckt.pack3_maxTemp2_Msb, digitalHkDataPckt.pack3_maxTemp2_Lsb)
        );
        printk("Pack3 minTemp[2]: [%u, %u]\n\n",
            U16(digitalHkDataPckt.pack3_minTemp1_Msb, digitalHkDataPckt.pack3_minTemp1_Lsb),
            U16(digitalHkDataPckt.pack3_minTemp2_Msb, digitalHkDataPckt.pack3_minTemp2_Lsb)
        );
    }

    #undef U16
    #undef S16

#endif
