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
    static const char OUT_VSNS_3V3[] = "\nOUT_VSNS_3V3[4]: [";
    static const char OUT_VSNS_5V[] = "]\nOUT_VSNS_5V[4]: [";
    static const char OUT_VSNS_12V[] = "]\nOUT_VSNS_12V[2]: [";
    static const char OUT_VSNS_ALW_ON_3V3[] = "]\nOUT_VSNS_ALW_ON_3V3[2]: [";
    static const char OUT_VSNS_ALW_ON_5V[] = "]\nOUT_VSNS_ALW_ON_5V[2]: [";
    static const char OUT_VSNS_ALW_ON_VBAT[] = "]\nOUT_VSNS_ALW_ON_VBAT[2]: [";
    static const char OUT_ISNS_3V3[] = "]\nOUT_ISNS_3V3[4]: [";
    static const char OUT_ISNS_5V[] = "]\nOUT_ISNS_5V[4]: [";
    static const char OUT_ISNS_12V[] = "]\nOUT_ISNS_12V[2]: [";
    static const char OUT_ISNS_ALW_ON_3V3[] = "]\nOUT_ISNS_ALW_ON_3V3[2]: [";
    static const char OUT_ISNS_ALW_ON_5V[] = "]\nOUT_ISNS_ALW_ON_5V[2]: [";
    static const char OUT_ISNS_ALW_ON_VBAT[] = "]\nOUT_ISNS_ALW_ON_VBAT[2]: [";
    static const char PACK1_VSNS[] = "\nPACK1_VSNS[5]: [";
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
    static const char CHECKSUM[] = "\nCHECKSUM: ";
    static const char comma[] = ", ";

    // Variables from ADCs and packet information
    static char pcktLen[5];
    static char cmdCode[5];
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
    static char sw1_3v3[6];
    static char sw2_3v3[6];
    static char sw3_3v3[6];
    static char sw4_3v3[6];
    static char sw1_5v[6];
    static char sw2_5v[6];
    static char sw3_5v[6];
    static char sw4_5v[6];
    static char sw1_12v[6];
    static char sw2_12v[6];
    static char alw1_3v3[6];
    static char alw2_3v3[6];
    static char alw1_5v[6];
    static char alw2_5v[6];
    static char alw1_vbat[6];
    static char alw2_vbat[6];
    static char sw1_3v3_I[6];
    static char sw2_3v3_I[6];
    static char sw3_3v3_I[6];
    static char sw4_3v3_I[6];
    static char sw1_5v_I[6];
    static char sw2_5v_I[6];
    static char sw3_5v_I[6];
    static char sw4_5v_I[6];
    static char sw1_12v_I[6];
    static char sw2_12v_I[6];
    static char alw1_3v3_I[6];
    static char alw2_3v3_I[6];
    static char alw1_5v_I[6];
    static char alw2_5v_I[6];
    static char alw1_vbat_I[6];
    static char alw2_vbat_I[6];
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
    static char pcba_temp_pdu[6];
    static char pcba_temp_pcu[6];
    static char pcba_temp_bmu[6];
    static char chksum[5];
    
    // Print the analog housekeeping data via the defined UART CONSOLE_PORT
    void debug_print_analog_housekeeping(void)
    {
        // Command 0xE0 packet length to string
        uint8_to_hex_string(analogHkDataPckt.pcktLen, pcktLen);

        // Command 0xE0 command code to string
        uint8_to_hex_string(analogHkDataPckt.cmdCode, cmdCode);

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

        // PDU analog housekeeping data to strings
        uint8x2_to_uint16_str(analogHkDataPckt.CN30SW1_3V3_voltage_Msb, analogHkDataPckt.CN30SW1_3V3_voltage_Lsb, sw1_3v3);
        uint8x2_to_uint16_str(analogHkDataPckt.CN30SW2_3V3_voltage_Msb, analogHkDataPckt.CN30SW2_3V3_voltage_Lsb, sw2_3v3);
        uint8x2_to_uint16_str(analogHkDataPckt.CN30SW3_3V3_voltage_Msb, analogHkDataPckt.CN30SW3_3V3_voltage_Lsb, sw3_3v3);
        uint8x2_to_uint16_str(analogHkDataPckt.CN37SW4_3V3_voltage_Msb, analogHkDataPckt.CN37SW4_3V3_voltage_Lsb, sw4_3v3);
        uint8x2_to_uint16_str(analogHkDataPckt.CN30SW1_5V_voltage_Msb, analogHkDataPckt.CN30SW1_5V_voltage_Lsb, sw1_5v);
        uint8x2_to_uint16_str(analogHkDataPckt.CN30SW2_5V_voltage_Msb, analogHkDataPckt.CN30SW2_5V_voltage_Lsb, sw2_5v);
        uint8x2_to_uint16_str(analogHkDataPckt.CN30SW3_5V_voltage_Msb, analogHkDataPckt.CN30SW3_5V_voltage_Lsb, sw3_5v);
        uint8x2_to_uint16_str(analogHkDataPckt.CN38SW4_5V_voltage_Msb, analogHkDataPckt.CN38SW4_5V_voltage_Lsb, sw4_5v);
        uint8x2_to_uint16_str(analogHkDataPckt.CN33SW1_12V_voltage_Msb, analogHkDataPckt.CN33SW1_12V_voltage_Lsb, sw1_12v);
        uint8x2_to_uint16_str(analogHkDataPckt.CN35SW2_12V_voltage_Msb, analogHkDataPckt.CN35SW2_12V_voltage_Lsb, sw2_12v);
        uint8x2_to_uint16_str(analogHkDataPckt.CN39ALW1_3V3_voltage_Msb, analogHkDataPckt.CN39ALW1_3V3_voltage_Lsb, alw1_3v3);
        uint8x2_to_uint16_str(analogHkDataPckt.CN31ALW2_3V3_voltage_Msb, analogHkDataPckt.CN31ALW2_3V3_voltage_Lsb, alw2_3v3);
        uint8x2_to_uint16_str(analogHkDataPckt.CN36ALW1_5V_voltage_Msb, analogHkDataPckt.CN36ALW1_5V_voltage_Lsb, alw1_5v);
        uint8x2_to_uint16_str(analogHkDataPckt.CN31ALW2_5V_voltage_Msb, analogHkDataPckt.CN31ALW2_5V_voltage_Lsb, alw2_5v);
        uint8x2_to_uint16_str(analogHkDataPckt.CN26ALW1_VBAT_voltage_Msb, analogHkDataPckt.CN26ALW1_VBAT_voltage_Lsb, alw1_vbat);
        uint8x2_to_uint16_str(analogHkDataPckt.CN31ALW2_VBAT_voltage_Msb, analogHkDataPckt.CN31ALW2_VBAT_voltage_Lsb, alw2_vbat);
        uint8x2_to_uint16_str(analogHkDataPckt.CN30SW1_3V3_current_Msb, analogHkDataPckt.CN30SW1_3V3_current_Lsb, sw1_3v3_I);
        uint8x2_to_uint16_str(analogHkDataPckt.CN30SW2_3V3_current_Msb, analogHkDataPckt.CN30SW2_3V3_current_Lsb, sw2_3v3_I);
        uint8x2_to_uint16_str(analogHkDataPckt.CN30SW3_3V3_current_Msb, analogHkDataPckt.CN30SW3_3V3_current_Lsb, sw3_3v3_I);
        uint8x2_to_uint16_str(analogHkDataPckt.CN37SW4_3V3_current_Msb, analogHkDataPckt.CN37SW4_3V3_current_Lsb, sw4_3v3_I);
        uint8x2_to_uint16_str(analogHkDataPckt.CN30SW1_5V_current_Msb, analogHkDataPckt.CN30SW1_5V_current_Lsb, sw1_5v_I);
        uint8x2_to_uint16_str(analogHkDataPckt.CN30SW2_5V_current_Msb, analogHkDataPckt.CN30SW2_5V_current_Lsb, sw2_5v_I);
        uint8x2_to_uint16_str(analogHkDataPckt.CN30SW3_5V_current_Msb, analogHkDataPckt.CN30SW3_5V_current_Lsb, sw3_5v_I);
        uint8x2_to_uint16_str(analogHkDataPckt.CN38SW4_5V_current_Msb, analogHkDataPckt.CN38SW4_5V_current_Lsb, sw4_5v_I);
        uint8x2_to_uint16_str(analogHkDataPckt.CN33SW1_12V_current_Msb, analogHkDataPckt.CN33SW1_12V_current_Lsb, sw1_12v_I);
        uint8x2_to_uint16_str(analogHkDataPckt.CN35SW2_12V_current_Msb, analogHkDataPckt.CN35SW2_12V_current_Lsb, sw2_12v_I);
        uint8x2_to_uint16_str(analogHkDataPckt.CN39ALW1_3V3_current_Msb, analogHkDataPckt.CN39ALW1_3V3_current_Lsb, alw1_3v3_I);
        uint8x2_to_uint16_str(analogHkDataPckt.CN31ALW2_3V3_current_Msb, analogHkDataPckt.CN31ALW2_3V3_current_Lsb, alw2_3v3_I);
        uint8x2_to_uint16_str(analogHkDataPckt.CN36ALW1_5V_current_Msb, analogHkDataPckt.CN36ALW1_5V_current_Lsb, alw1_5v_I);
        uint8x2_to_uint16_str(analogHkDataPckt.CN31ALW2_5V_current_Msb, analogHkDataPckt.CN31ALW2_5V_current_Lsb, alw2_5v_I);
        uint8x2_to_uint16_str(analogHkDataPckt.CN26ALW1_VBAT_current_Msb, analogHkDataPckt.CN26ALW1_VBAT_current_Lsb, alw1_vbat_I);
        uint8x2_to_uint16_str(analogHkDataPckt.CN31ALW2_VBAT_current_Msb, analogHkDataPckt.CN31ALW2_VBAT_current_Lsb, alw2_vbat_I);

        // PDU analog housekeeping data to strings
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

        // PCBA analog housekeeping data to strings
        uint8x2_to_uint16_str(analogHkDataPckt.pduPcbTemp_Msb, analogHkDataPckt.pduPcbTemp_Lsb, pcba_temp_pdu);
        uint8x2_to_uint16_str(analogHkDataPckt.pcuPcbTemp_Msb, analogHkDataPckt.pcuPcbTemp_Lsb, pcba_temp_pcu);
        uint8x2_to_uint16_str(analogHkDataPckt.bmuPcbTemp_Msb, analogHkDataPckt.bmuPcbTemp_Lsb, pcba_temp_bmu);

        // Checksum to string
        uint8_to_hex_string(analogHkDataPckt.checksum, chksum);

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

        // Print PDU's analog housekeeping data of output channels
        printk(OUT_VSNS_3V3);
        printk(sw1_3v3); printk(comma); printk(sw2_3v3); printk(comma); printk(sw3_3v3); printk(comma); printk(sw4_3v3);
        printk(OUT_VSNS_5V);
        printk(sw1_5v); printk(comma); printk(sw2_5v); printk(comma); printk(sw3_5v); printk(comma); printk(sw4_5v);
        printk(OUT_VSNS_12V);
        printk(sw1_12v); printk(comma); printk(sw2_12v);
        printk(OUT_VSNS_ALW_ON_3V3);
        printk(alw1_3v3); printk(comma); printk(alw2_3v3);
        printk(OUT_VSNS_ALW_ON_5V);
        printk(alw1_5v); printk(comma); printk(alw2_5v);
        printk(OUT_VSNS_ALW_ON_VBAT);
        printk(alw1_vbat); printk(comma); printk(alw2_vbat);
        printk(OUT_ISNS_3V3);
        printk(sw1_3v3_I); printk(comma); printk(sw2_3v3_I); printk(comma); printk(sw3_3v3_I); printk(comma); printk(sw4_3v3_I);
        printk(OUT_ISNS_5V);
        printk(sw1_5v_I); printk(comma); printk(sw2_5v_I); printk(comma); printk(sw3_5v_I); printk(comma); printk(sw4_5v_I);
        printk(OUT_ISNS_12V);
        printk(sw1_12v_I); printk(comma); printk(sw2_12v_I);
        printk(OUT_ISNS_ALW_ON_3V3);
        printk(alw1_3v3_I); printk(comma); printk(alw2_3v3_I);
        printk(OUT_ISNS_ALW_ON_5V);
        printk(alw1_5v_I); printk(comma); printk(alw2_5v_I);
        printk(OUT_ISNS_ALW_ON_VBAT);
        printk(alw1_vbat_I); printk(comma); printk(alw2_vbat_I);
        printk("]\n");

        // Print BPUs' analog housekeeping data (collected by BMU)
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

        // Print PCBA temperature (PDU, PCU, and BMU)
        printk(PCBAS_TEMP); printk(pcba_temp_pdu); printk(comma); printk(pcba_temp_pcu); printk(comma);
        printk(pcba_temp_bmu);
        printk("]\n");

        // Print Command 0xE0 Checksum
        printk(CHECKSUM);
        printk(chksum);
        printk("\n\n");
    }
#endif
