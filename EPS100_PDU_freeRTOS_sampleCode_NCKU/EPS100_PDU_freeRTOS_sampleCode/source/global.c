/**
 * ************************************************************************
 * 
 * @file global.c
 * @brief This file contains the implement of global functions.
 * @details For the use of functions, please see global.h.
 * @author bensh / Wayne Lee
 * @date 2024-08-14
 * 
 * ************************************************************************
 * @copyright Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


// List of includes
#include "source/global.h"

// Global variables
#pragma PERSISTENT( packetBuffer )
cmdPacket_t packetBuffer = {0x00};

void wait_ms(int waitingTime_in_ms)
{
    int count;
    for (count = 0; count < waitingTime_in_ms; count++){
        // MSP430 built-in function, delay operation about 1 ms for clock 
        // working at 16 MHz.
        __delay_cycles(16000);
    }
}

uint8_t *int16ToInt8(uint16_t data, uint8_t dataArr[2])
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

inline static uint16_t uint8x2_to_uint16(const uint8_t MSB, const uint8_t LSB) {
    return (MSB << 8) | LSB;
}

inline static int16_t uint8x2_to_int16(const uint8_t MSB, const uint8_t LSB) {
    uint16_t num = 0;
    num = (MSB << 8) | LSB;
    if (num > (uint16_t)32767) {
        num = (uint16_t)65535 - num;
        num++;
        return -num;
    } else {
        return num;
    }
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
    

    // Variables from ADCs and packet information
    static uint8_t pcktLen;
    static uint8_t cmdCode;
    static uint16_t spxV;
    static uint16_t spxI;
    static uint16_t MPPTxV;
    static uint16_t MPPTxI;
    static uint16_t spyV;
    static uint16_t spyI;
    static uint16_t spyI;
    static uint16_t spyI;
    static uint16_t spyI;
    static uint16_t MPPTyV;
    static uint16_t MPPTyI;
    static uint16_t spzV;
    static uint16_t spzV;
    static uint16_t spzI;
    static uint16_t MPPTzV;
    static uint16_t MPPTzI;
    static uint16_t sw1_3v3;
    static uint16_t sw2_3v3;
    static uint16_t sw3_3v3;
    static uint16_t sw4_3v3;
    static uint16_t sw1_5v;
    static uint16_t sw2_5v;
    static uint16_t sw3_5v;
    static uint16_t sw4_5v;
    static uint16_t sw1_12v;
    static uint16_t sw2_12v;
    static uint16_t alw1_3v3;
    static uint16_t alw2_3v3;
    static uint16_t alw1_5v;
    static uint16_t alw2_5v;
    static uint16_t alw1_vbat;
    static uint16_t alw2_vbat;
    static uint16_t sw1_3v3_I;
    static uint16_t sw2_3v3_I;
    static uint16_t sw3_3v3_I;
    static uint16_t sw4_3v3_I;
    static uint16_t sw1_5v_I;
    static uint16_t sw2_5v_I;
    static uint16_t sw3_5v_I;
    static uint16_t sw4_5v_I;
    static uint16_t sw1_12v_I;
    static uint16_t sw2_12v_I;
    static uint16_t alw1_3v3_I;
    static uint16_t alw2_3v3_I;
    static uint16_t alw1_5v_I;
    static uint16_t alw2_5v_I;
    static uint16_t alw1_vbat_I;
    static uint16_t alw2_vbat_I;
    static uint16_t pack1_tot;
    static uint16_t pack1_cell1;
    static uint16_t pack1_cell2;
    static uint16_t pack1_cell3;
    static uint16_t pack1_cell4;
    static int16_t pack1_isns;
    static uint16_t pack1_htr_vsns;
    static int16_t pack1_htr_isns;
    static uint16_t pack1_htr_vsns;
    static uint16_t pack1_temp1;
    static uint16_t pack1_temp2;
    static uint16_t pack2_tot;
    static uint16_t pack2_cell1;
    static uint16_t pack2_cell2;
    static uint16_t pack2_cell3;
    static uint16_t pack2_cell4;
    static int16_t pack2_isns;
    static uint16_t pack2_htr_vsns;
    static int16_t pack2_htr_isns;
    static uint16_t pack2_htr_vsns;
    static uint16_t pack2_temp1;
    static uint16_t pack2_temp2;
    static uint16_t pack3_tot;
    static uint16_t pack3_cell1;
    static uint16_t pack3_cell2;
    static uint16_t pack3_cell3;
    static uint16_t pack3_cell4;
    static int16_t pack3_isns;
    static uint16_t pack3_htr_vsns;
    static int16_t pack3_htr_isns;
    static uint16_t pack3_htr_vsns;
    static uint16_t pack3_temp1;
    static uint16_t pack3_temp2;
    static uint16_t pcba_temp_pdu;
    static uint16_t pcba_temp_pcu;
    static uint16_t pcba_temp_bmu;
    static uint8_t chksum;
    
    // Print the analog housekeeping data via the defined UART CONSOLE_PORT
    void debug_print_analog_housekeeping(void)
    {
        // Command 0xE0 packet length to string
        uint8_to_hex_string(analogHkDataPckt.pcktLen, pcktLen);

        // Command 0xE0 command code to string
        uint8_to_hex_string(analogHkDataPckt.cmdCode, cmdCode);

        // PCU analog housekeeping data to strings
        spxV = uint8x2_to_uint16(analogHkDataPckt.spx_voltage_Msb,analogHkDataPckt.spx_voltage_Lsb);
        spxI = uint8x2_to_uint16(analogHkDataPckt.spx_current_Msb,analogHkDataPckt.spx_current_Lsb);
        MPPTxV = uint8x2_to_uint16(analogHkDataPckt.mpptx_voltage_Msb,analogHkDataPckt.mpptx_voltage_Lsb);
        MPPTxI = uint8x2_to_uint16(analogHkDataPckt.mpptx_current_Msb,analogHkDataPckt.mpptx_current_Lsb);
        spyV = uint8x2_to_uint16(analogHkDataPckt.spy_voltage_Msb,analogHkDataPckt.spy_voltage_Lsb);
        spyI = uint8x2_to_uint16(analogHkDataPckt.spy_current_Msb,analogHkDataPckt.spy_current_Lsb);
        MPPTyV = uint8x2_to_uint16(analogHkDataPckt.mppty_voltage_Msb,analogHkDataPckt.mppty_voltage_Lsb);
        MPPTyI = uint8x2_to_uint16(analogHkDataPckt.mppty_current_Msb,analogHkDataPckt.mppty_current_Lsb);
        spzV = uint8x2_to_uint16(analogHkDataPckt.spz_voltage_Msb,analogHkDataPckt.spz_voltage_Lsb);
        spzI = uint8x2_to_uint16(analogHkDataPckt.spz_current_Msb,analogHkDataPckt.spz_current_Lsb);
        MPPTzV = uint8x2_to_uint16(analogHkDataPckt.mpptz_voltage_Msb,analogHkDataPckt.mpptz_voltage_Lsb);
        MPPTzI = uint8x2_to_uint16(analogHkDataPckt.mpptz_current_Msb,analogHkDataPckt.mpptz_current_Lsb);

        // PDU analog housekeeping data to strings
        sw1_3v3 = uint8x2_to_uint16(analogHkDataPckt.CN30SW1_3V3_voltage_Msb, analogHkDataPckt.CN30SW1_3V3_voltage_Lsb);
        sw2_3v3 = uint8x2_to_uint16(analogHkDataPckt.CN30SW2_3V3_voltage_Msb, analogHkDataPckt.CN30SW2_3V3_voltage_Lsb);
        sw3_3v3 = uint8x2_to_uint16(analogHkDataPckt.CN30SW3_3V3_voltage_Msb, analogHkDataPckt.CN30SW3_3V3_voltage_Lsb);
        sw4_3v3 = uint8x2_to_uint16(analogHkDataPckt.CN37SW4_3V3_voltage_Msb, analogHkDataPckt.CN37SW4_3V3_voltage_Lsb);
        sw1_5v = uint8x2_to_uint16(analogHkDataPckt.CN30SW1_5V_voltage_Msb, analogHkDataPckt.CN30SW1_5V_voltage_Lsb);
        sw2_5v = uint8x2_to_uint16(analogHkDataPckt.CN30SW2_5V_voltage_Msb, analogHkDataPckt.CN30SW2_5V_voltage_Lsb);
        sw3_5v = uint8x2_to_uint16(analogHkDataPckt.CN30SW3_5V_voltage_Msb, analogHkDataPckt.CN30SW3_5V_voltage_Lsb);
        sw4_5v = uint8x2_to_uint16(analogHkDataPckt.CN38SW4_5V_voltage_Msb, analogHkDataPckt.CN38SW4_5V_voltage_Lsb);
        sw1_12v = uint8x2_to_uint16(analogHkDataPckt.CN33SW1_12V_voltage_Msb, analogHkDataPckt.CN33SW1_12V_voltage_Lsb);
        sw2_12v = uint8x2_to_uint16(analogHkDataPckt.CN35SW2_12V_voltage_Msb, analogHkDataPckt.CN35SW2_12V_voltage_Lsb);
        alw1_3v3 = uint8x2_to_uint16(analogHkDataPckt.CN39ALW1_3V3_voltage_Msb, analogHkDataPckt.CN39ALW1_3V3_voltage_Lsb);
        alw2_3v3 = uint8x2_to_uint16(analogHkDataPckt.CN31ALW2_3V3_voltage_Msb, analogHkDataPckt.CN31ALW2_3V3_voltage_Lsb);
        alw1_5v = uint8x2_to_uint16(analogHkDataPckt.CN36ALW1_5V_voltage_Msb, analogHkDataPckt.CN36ALW1_5V_voltage_Lsb);
        alw2_5v = uint8x2_to_uint16(analogHkDataPckt.CN31ALW2_5V_voltage_Msb, analogHkDataPckt.CN31ALW2_5V_voltage_Lsb);
        alw1_vbat = uint8x2_to_uint16(analogHkDataPckt.CN26ALW1_VBAT_voltage_Msb, analogHkDataPckt.CN26ALW1_VBAT_voltage_Lsb);
        alw2_vbat = uint8x2_to_uint16(analogHkDataPckt.CN31ALW2_VBAT_voltage_Msb, analogHkDataPckt.CN31ALW2_VBAT_voltage_Lsb);
        sw1_3v3_I = uint8x2_to_uint16(analogHkDataPckt.CN30SW1_3V3_current_Msb, analogHkDataPckt.CN30SW1_3V3_current_Lsb);
        sw2_3v3_I = uint8x2_to_uint16(analogHkDataPckt.CN30SW2_3V3_current_Msb, analogHkDataPckt.CN30SW2_3V3_current_Lsb);
        sw3_3v3_I = uint8x2_to_uint16(analogHkDataPckt.CN30SW3_3V3_current_Msb, analogHkDataPckt.CN30SW3_3V3_current_Lsb);
        sw4_3v3_I = uint8x2_to_uint16(analogHkDataPckt.CN37SW4_3V3_current_Msb, analogHkDataPckt.CN37SW4_3V3_current_Lsb);
        sw1_5v_I = uint8x2_to_uint16(analogHkDataPckt.CN30SW1_5V_current_Msb, analogHkDataPckt.CN30SW1_5V_current_Lsb);
        sw2_5v_I = uint8x2_to_uint16(analogHkDataPckt.CN30SW2_5V_current_Msb, analogHkDataPckt.CN30SW2_5V_current_Lsb);
        sw3_5v_I = uint8x2_to_uint16(analogHkDataPckt.CN30SW3_5V_current_Msb, analogHkDataPckt.CN30SW3_5V_current_Lsb);
        sw4_5v_I = uint8x2_to_uint16(analogHkDataPckt.CN38SW4_5V_current_Msb, analogHkDataPckt.CN38SW4_5V_current_Lsb);
        sw1_12v_I = uint8x2_to_uint16(analogHkDataPckt.CN33SW1_12V_current_Msb, analogHkDataPckt.CN33SW1_12V_current_Lsb);
        sw2_12v_I = uint8x2_to_uint16(analogHkDataPckt.CN35SW2_12V_current_Msb, analogHkDataPckt.CN35SW2_12V_current_Lsb);
        alw1_3v3_I = uint8x2_to_uint16(analogHkDataPckt.CN39ALW1_3V3_current_Msb, analogHkDataPckt.CN39ALW1_3V3_current_Lsb);
        alw2_3v3_I = uint8x2_to_uint16(analogHkDataPckt.CN31ALW2_3V3_current_Msb, analogHkDataPckt.CN31ALW2_3V3_current_Lsb);
        alw1_5v_I = uint8x2_to_uint16(analogHkDataPckt.CN36ALW1_5V_current_Msb, analogHkDataPckt.CN36ALW1_5V_current_Lsb);
        alw2_5v_I = uint8x2_to_uint16(analogHkDataPckt.CN31ALW2_5V_current_Msb, analogHkDataPckt.CN31ALW2_5V_current_Lsb);
        alw1_vbat_I = uint8x2_to_uint16(analogHkDataPckt.CN26ALW1_VBAT_current_Msb, analogHkDataPckt.CN26ALW1_VBAT_current_Lsb);
        alw2_vbat_I = uint8x2_to_uint16(analogHkDataPckt.CN31ALW2_VBAT_current_Msb, analogHkDataPckt.CN31ALW2_VBAT_current_Lsb);

        // PDU analog housekeeping data to strings
        pack1_tot = uint8x2_to_uint16(analogHkDataPckt.pack1_voltage_Msb, analogHkDataPckt.pack1_voltage_Lsb);
        pack1_cell1 = uint8x2_to_uint16(analogHkDataPckt.pack1Cell1_voltage_Msb, analogHkDataPckt.pack1Cell1_voltage_Lsb);
        pack1_cell2 = uint8x2_to_uint16(analogHkDataPckt.pack1Cell2_voltage_Msb, analogHkDataPckt.pack1Cell2_voltage_Lsb);
        pack1_cell3 = uint8x2_to_uint16(analogHkDataPckt.pack1Cell3_voltage_Msb, analogHkDataPckt.pack1Cell3_voltage_Lsb);
        pack1_cell4 = uint8x2_to_uint16(analogHkDataPckt.pack1Cell4_voltage_Msb, analogHkDataPckt.pack1Cell4_voltage_Lsb);
        pack1_isns = uint8x2_to_int16(analogHkDataPckt.pack1_current_Msb, analogHkDataPckt.pack1_current_Lsb);
        pack1_htr_vsns = uint8x2_to_uint16(analogHkDataPckt.pack1Heater_voltage_Msb, analogHkDataPckt.pack1Heater_voltage_Lsb);
        pack1_htr_isns = uint8x2_to_int16(analogHkDataPckt.pack1Heater_current_Msb, analogHkDataPckt.pack1Heater_current_Lsb);
        pack1_temp1 = uint8x2_to_uint16(analogHkDataPckt.pack1Temp1_Msb, analogHkDataPckt.pack1Temp1_Lsb);
        pack1_temp2 = uint8x2_to_uint16(analogHkDataPckt.pack1Temp2_Msb, analogHkDataPckt.pack1Temp2_Lsb);
        pack2_tot = uint8x2_to_uint16(analogHkDataPckt.pack2_voltage_Msb, analogHkDataPckt.pack2_voltage_Lsb);
        pack2_cell1 = uint8x2_to_uint16(analogHkDataPckt.pack2Cell1_voltage_Msb, analogHkDataPckt.pack2Cell1_voltage_Lsb);
        pack2_cell2 = uint8x2_to_uint16(analogHkDataPckt.pack2Cell2_voltage_Msb, analogHkDataPckt.pack2Cell2_voltage_Lsb);
        pack2_cell3 = uint8x2_to_uint16(analogHkDataPckt.pack2Cell3_voltage_Msb, analogHkDataPckt.pack2Cell3_voltage_Lsb);
        pack2_cell4 = uint8x2_to_uint16(analogHkDataPckt.pack2Cell4_voltage_Msb, analogHkDataPckt.pack2Cell4_voltage_Lsb);
        pack2_isns = uint8x2_to_int16(analogHkDataPckt.pack2_current_Msb, analogHkDataPckt.pack2_current_Lsb);
        pack2_htr_vsns = uint8x2_to_uint16(analogHkDataPckt.pack2Heater_voltage_Msb, analogHkDataPckt.pack2Heater_voltage_Lsb);
        pack2_htr_isns = uint8x2_to_int16(analogHkDataPckt.pack2Heater_current_Msb, analogHkDataPckt.pack2Heater_current_Lsb);
        pack2_temp1 = uint8x2_to_uint16(analogHkDataPckt.pack2Temp1_Msb, analogHkDataPckt.pack2Temp1_Lsb);
        pack2_temp2 = uint8x2_to_uint16(analogHkDataPckt.pack2Temp2_Msb, analogHkDataPckt.pack2Temp2_Lsb);
        pack3_tot = uint8x2_to_uint16(analogHkDataPckt.pack3_voltage_Msb, analogHkDataPckt.pack3_voltage_Lsb);
        pack3_cell1 = uint8x2_to_uint16(analogHkDataPckt.pack3Cell1_voltage_Msb, analogHkDataPckt.pack3Cell1_voltage_Lsb);
        pack3_cell2 = uint8x2_to_uint16(analogHkDataPckt.pack3Cell2_voltage_Msb, analogHkDataPckt.pack3Cell2_voltage_Lsb);
        pack3_cell3 = uint8x2_to_uint16(analogHkDataPckt.pack3Cell3_voltage_Msb, analogHkDataPckt.pack3Cell3_voltage_Lsb);
        pack3_cell4 = uint8x2_to_uint16(analogHkDataPckt.pack3Cell4_voltage_Msb, analogHkDataPckt.pack3Cell4_voltage_Lsb);
        pack3_isns = uint8x2_to_int16(analogHkDataPckt.pack3_current_Msb, analogHkDataPckt.pack3_current_Lsb);
        pack3_htr_vsns = uint8x2_to_uint16(analogHkDataPckt.pack3Heater_voltage_Msb, analogHkDataPckt.pack3Heater_voltage_Lsb);
        pack3_htr_isns = uint8x2_to_int16(analogHkDataPckt.pack3Heater_current_Msb, analogHkDataPckt.pack3Heater_current_Lsb);
        pack3_temp1 = uint8x2_to_uint16(analogHkDataPckt.pack3Temp1_Msb, analogHkDataPckt.pack3Temp1_Lsb);
        pack3_temp2 = uint8x2_to_uint16(analogHkDataPckt.pack3Temp2_Msb, analogHkDataPckt.pack3Temp2_Lsb);

        // PCBA analog housekeeping data to strings
        pcba_temp_pdu = uint8x2_to_uint16(analogHkDataPckt.pduPcbTemp_Msb, analogHkDataPckt.pduPcbTemp_Lsb);
        pcba_temp_pcu = uint8x2_to_uint16(analogHkDataPckt.pcuPcbTemp_Msb, analogHkDataPckt.pcuPcbTemp_Lsb);
        pcba_temp_bmu = uint8x2_to_uint16(analogHkDataPckt.bmuPcbTemp_Msb, analogHkDataPckt.bmuPcbTemp_Lsb);

        // Print PCU solar Panels' analog housekeeping data
        printk("\nSPX[4]: [%hu, %hu, %hu, %hu]\n", spxV, spxI, MPPTxV, MPPTxI);
        printk("SPY[4]: [%hu, %hu, %hu, %hu]\n", spyV, spyI, MPPTyV, MPPTyI);
        printk("SPZ[4]: [%hu, %hu, %hu, %hu]\n", spzV, spzI, MPPTzV, MPPTzI);
        
        // Print PDU's analog housekeeping data of output channels
        printk("\nOUT_VSNS_3V3[4]: [%hu, %hu, %hu, %hu]\n", sw1_3v3, sw2_3v3, sw3_3v3, sw4_3v3);
        printk("OUT_VSNS_5V[4]: [%hu, %hu, %hu, %hu]\n", sw1_5v, sw2_5v, sw3_5v, sw4_5v);
        printk("OUT_VSNS_12V[2]: [%hu, %hu]\n", sw1_12v, sw2_12v);
        printk("OUT_VSNS_ALW_ON_3V3[2]: [%hu, %hu]\n", alw1_3v3, alw2_3v3);
        printk("OUT_VSNS_ALW_ON_5V[2]: [%hu, %hu]\n", alw1_5v, alw2_5v);
        printk("OUT_VSNS_ALW_ON_VBAT[2]: [%hu, %hu]\n", alw1_vbat, alw2_vbat);
        printk("OUT_ISNS_3V3[4]: [%hu, %hu, %hu, %hu]\n", sw1_3v3_I, sw2_3v3_I, sw3_3v3_I, sw4_3v3_I);
        printk("OUT_ISNS_5V[4]: [%hu, %hu, %hu, %hu]\n", sw1_5v_I, sw2_5v_I, sw3_5v_I, sw4_5v_I);
        printk("OUT_ISNS_12V[2]: [%hu, %hu]\n", sw1_12v_I, sw2_12v_I);
        printk("OUT_ISNS_ALW_ON_3V3[2]: [%hu, %hu]\n", alw1_3v3_I, alw2_3v3_I);
        printk("OUT_ISNS_ALW_ON_5V[2]: [%hu, %hu]\n", alw1_5v_I, alw2_5v_I);
        printk("OUT_ISNS_ALW_ON_VBAT[2]: [%hu, %hu]\n", alw1_vbat_I, alw2_vbat_I);

        // Print BPUs' analog housekeeping data (collected by BMU)
        printk("\nPACK1_VSNS[5]: [%hu, %hu, %hu, %hu, %hu]\n", pack1_tot, pack1_cell1, pack1_cell2, pack1_cell3, pack1_cell4);
        printk("PACK1_ISNS: %hd\n", pack1_isns);
        printk("PACK1_VSNS_HTR: %hu\n", pack1_htr_vsns);
        printk("PACK1_ISNS_HTR: %hd\n", pack1_htr_isns);
        printk("PACK1_TEMP[2]: [%hu, %hu]\n", pack1_temp1, pack1_temp2);
        printk("PACK2_VSNS[5]: [%hu, %hu, %hu, %hu, %hu]\n", pack2_tot, pack2_cell1, pack2_cell2, pack2_cell3, pack2_cell4);
        printk("PACK2_ISNS: %hd\n", pack2_isns);
        printk("PACK2_VSNS_HTR: %hu\n", pack2_htr_vsns);
        printk("PACK2_ISNS_HTR: %hd\n", pack2_htr_isns);
        printk("PACK2_TEMP[2]: [%hu, %hu]\n", pack2_temp1, pack2_temp2);
        printk("PACK3_VSNS[5]: [%hu, %hu, %hu, %hu, %hu]\n", pack3_tot, pack3_cell1, pack3_cell2, pack3_cell3, pack3_cell4);
        printk("PACK3_ISNS: %hd\n", pack3_isns);
        printk("PACK3_VSNS_HTR: %hu\n", pack3_htr_vsns);
        printk("PACK3_ISNS_HTR: %hd\n", pack3_htr_isns);
        printk("PACK3_TEMP[2]: [%hu, %hu]\n", pack3_temp1, pack3_temp2);

        // Print PCBA temperature (PDU, PCU, and BMU)
        printk("\nPCBA_TEMP[3]: [%hu, %hu, %hu]\n", pcba_temp_pdu, pcba_temp_pcu, pcba_temp_bmu);

        // Print Command 0xE0 Checksum
        printk("CHECKSUM: 0x%02x \n\n", analogHkDataPckt.checksum);

    }
#endif
