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

extern uint8_t epsInfo[5];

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

#define U16(msb, lsb) ((uint16_t)(((msb) << 8) | (lsb)))
#define S16(msb, lsb) ((int16_t)(((msb) << 8) | (lsb)))

void debug_print_analog_housekeeping(void)
{
    // Command 0xE0 packet length to string
    uint8_to_hex_string(analogHkDataPckt.pcktLen, pcktLen);

    // Command 0xE0 command code to string
    uint8_to_hex_string(analogHkDataPckt.cmdCode, cmdCode);

    // PCU Solar Panel data
    printk("\nSPX[4]: [%u, %u, %u, %u]\n",
        U16(analogHkDataPckt.spx_voltage_Msb, analogHkDataPckt.spx_voltage_Lsb),
        U16(analogHkDataPckt.spx_current_Msb, analogHkDataPckt.spx_current_Lsb),
        U16(analogHkDataPckt.mpptx_voltage_Msb, analogHkDataPckt.mpptx_voltage_Lsb),
        U16(analogHkDataPckt.mpptx_current_Msb, analogHkDataPckt.mpptx_current_Lsb));

    printk("SPY[4]: [%u, %u, %u, %u]\n",
        U16(analogHkDataPckt.spy_voltage_Msb, analogHkDataPckt.spy_voltage_Lsb),
        U16(analogHkDataPckt.spy_current_Msb, analogHkDataPckt.spy_current_Lsb),
        U16(analogHkDataPckt.mppty_voltage_Msb, analogHkDataPckt.mppty_voltage_Lsb),
        U16(analogHkDataPckt.mppty_current_Msb, analogHkDataPckt.mppty_current_Lsb));

    printk("SPZ[4]: [%u, %u, %u, %u]\n",
        U16(analogHkDataPckt.spz_voltage_Msb, analogHkDataPckt.spz_voltage_Lsb),
        U16(analogHkDataPckt.spz_current_Msb, analogHkDataPckt.spz_current_Lsb),
        U16(analogHkDataPckt.mpptz_voltage_Msb, analogHkDataPckt.mpptz_voltage_Lsb),
        U16(analogHkDataPckt.mpptz_current_Msb, analogHkDataPckt.mpptz_current_Lsb));

    // PDU Output Voltage
    printk("\nOUT_VSNS_3V3[4]: [%u, %u, %u, %u]\n",
        U16(analogHkDataPckt.CN30SW1_3V3_voltage_Msb, analogHkDataPckt.CN30SW1_3V3_voltage_Lsb),
        U16(analogHkDataPckt.CN30SW2_3V3_voltage_Msb, analogHkDataPckt.CN30SW2_3V3_voltage_Lsb),
        U16(analogHkDataPckt.CN30SW3_3V3_voltage_Msb, analogHkDataPckt.CN30SW3_3V3_voltage_Lsb),
        U16(analogHkDataPckt.CN37SW4_3V3_voltage_Msb, analogHkDataPckt.CN37SW4_3V3_voltage_Lsb));

    printk("OUT_VSNS_5V[4]: [%u, %u, %u, %u]\n",
        U16(analogHkDataPckt.CN30SW1_5V_voltage_Msb, analogHkDataPckt.CN30SW1_5V_voltage_Lsb),
        U16(analogHkDataPckt.CN30SW2_5V_voltage_Msb, analogHkDataPckt.CN30SW2_5V_voltage_Lsb),
        U16(analogHkDataPckt.CN30SW3_5V_voltage_Msb, analogHkDataPckt.CN30SW3_5V_voltage_Lsb),
        U16(analogHkDataPckt.CN38SW4_5V_voltage_Msb, analogHkDataPckt.CN38SW4_5V_voltage_Lsb));

    printk("OUT_VSNS_12V[2]: [%u, %u]\n",
        U16(analogHkDataPckt.CN33SW1_12V_voltage_Msb, analogHkDataPckt.CN33SW1_12V_voltage_Lsb),
        U16(analogHkDataPckt.CN35SW2_12V_voltage_Msb, analogHkDataPckt.CN35SW2_12V_voltage_Lsb));

    printk("OUT_VSNS_ALW_ON_3V3[2]: [%u, %u]\n",
        U16(analogHkDataPckt.CN39ALW1_3V3_voltage_Msb, analogHkDataPckt.CN39ALW1_3V3_voltage_Lsb),
        U16(analogHkDataPckt.CN31ALW2_3V3_voltage_Msb, analogHkDataPckt.CN31ALW2_3V3_voltage_Lsb));

    printk("OUT_VSNS_ALW_ON_5V[2]: [%u, %u]\n",
        U16(analogHkDataPckt.CN36ALW1_5V_voltage_Msb, analogHkDataPckt.CN36ALW1_5V_voltage_Lsb),
        U16(analogHkDataPckt.CN31ALW2_5V_voltage_Msb, analogHkDataPckt.CN31ALW2_5V_voltage_Lsb));

    printk("OUT_VSNS_ALW_ON_VBAT[2]: [%u, %u]\n",
        U16(analogHkDataPckt.CN26ALW1_VBAT_voltage_Msb, analogHkDataPckt.CN26ALW1_VBAT_voltage_Lsb),
        U16(analogHkDataPckt.CN31ALW2_VBAT_voltage_Msb, analogHkDataPckt.CN31ALW2_VBAT_voltage_Lsb));

    // PDU Output Current
    printk("OUT_ISNS_3V3[4]: [%u, %u, %u, %u]\n",
        U16(analogHkDataPckt.CN30SW1_3V3_current_Msb, analogHkDataPckt.CN30SW1_3V3_current_Lsb),
        U16(analogHkDataPckt.CN30SW2_3V3_current_Msb, analogHkDataPckt.CN30SW2_3V3_current_Lsb),
        U16(analogHkDataPckt.CN30SW3_3V3_current_Msb, analogHkDataPckt.CN30SW3_3V3_current_Lsb),
        U16(analogHkDataPckt.CN37SW4_3V3_current_Msb, analogHkDataPckt.CN37SW4_3V3_current_Lsb));

    printk("OUT_ISNS_5V[4]: [%u, %u, %u, %u]\n",
        U16(analogHkDataPckt.CN30SW1_5V_current_Msb, analogHkDataPckt.CN30SW1_5V_current_Lsb),
        U16(analogHkDataPckt.CN30SW2_5V_current_Msb, analogHkDataPckt.CN30SW2_5V_current_Lsb),
        U16(analogHkDataPckt.CN30SW3_5V_current_Msb, analogHkDataPckt.CN30SW3_5V_current_Lsb),
        U16(analogHkDataPckt.CN38SW4_5V_current_Msb, analogHkDataPckt.CN38SW4_5V_current_Lsb));

    printk("OUT_ISNS_12V[2]: [%u, %u]\n",
        U16(analogHkDataPckt.CN33SW1_12V_current_Msb, analogHkDataPckt.CN33SW1_12V_current_Lsb),
        U16(analogHkDataPckt.CN35SW2_12V_current_Msb, analogHkDataPckt.CN35SW2_12V_current_Lsb));

    printk("OUT_ISNS_ALW_ON_3V3[2]: [%u, %u]\n",
        U16(analogHkDataPckt.CN39ALW1_3V3_current_Msb, analogHkDataPckt.CN39ALW1_3V3_current_Lsb),
        U16(analogHkDataPckt.CN31ALW2_3V3_current_Msb, analogHkDataPckt.CN31ALW2_3V3_current_Lsb));

    printk("OUT_ISNS_ALW_ON_5V[2]: [%u, %u]\n",
        U16(analogHkDataPckt.CN36ALW1_5V_current_Msb, analogHkDataPckt.CN36ALW1_5V_current_Lsb),
        U16(analogHkDataPckt.CN31ALW2_5V_current_Msb, analogHkDataPckt.CN31ALW2_5V_current_Lsb));

    printk("OUT_ISNS_ALW_ON_VBAT[2]: [%u, %u]\n\n",
        U16(analogHkDataPckt.CN26ALW1_VBAT_current_Msb, analogHkDataPckt.CN26ALW1_VBAT_current_Lsb),
        U16(analogHkDataPckt.CN31ALW2_VBAT_current_Msb, analogHkDataPckt.CN31ALW2_VBAT_current_Lsb));

    // PACK1~3 Data
    printk("PACK1_VSNS[5]: [%u, %u, %u, %u, %u]\n",
        U16(analogHkDataPckt.pack1_voltage_Msb, analogHkDataPckt.pack1_voltage_Lsb),
        U16(analogHkDataPckt.pack1Cell1_voltage_Msb, analogHkDataPckt.pack1Cell1_voltage_Lsb),
        U16(analogHkDataPckt.pack1Cell2_voltage_Msb, analogHkDataPckt.pack1Cell2_voltage_Lsb),
        U16(analogHkDataPckt.pack1Cell3_voltage_Msb, analogHkDataPckt.pack1Cell3_voltage_Lsb),
        U16(analogHkDataPckt.pack1Cell4_voltage_Msb, analogHkDataPckt.pack1Cell4_voltage_Lsb)
    );

    printk("PACK1_ISNS: %d\n", S16(analogHkDataPckt.pack1_current_Msb, analogHkDataPckt.pack1_current_Lsb));
    printk("PACK1_VSNS_HTR: %u\n", U16(analogHkDataPckt.pack1Heater_voltage_Msb, analogHkDataPckt.pack1Heater_voltage_Lsb));
    printk("PACK1_ISNS_HTR: %d\n", S16(analogHkDataPckt.pack1Heater_current_Msb, analogHkDataPckt.pack1Heater_current_Lsb));
    printk("PACK1_TEMP[2]: [%u, %u]\n",
        U16(analogHkDataPckt.pack1Temp1_Msb, analogHkDataPckt.pack1Temp1_Lsb),
        U16(analogHkDataPckt.pack1Temp2_Msb, analogHkDataPckt.pack1Temp2_Lsb)
    );

    printk("PACK2_VSNS[5]: [%u, %u, %u, %u, %u]\n",
        U16(analogHkDataPckt.pack2_voltage_Msb, analogHkDataPckt.pack2_voltage_Lsb),
        U16(analogHkDataPckt.pack2Cell1_voltage_Msb, analogHkDataPckt.pack2Cell1_voltage_Lsb),
        U16(analogHkDataPckt.pack2Cell2_voltage_Msb, analogHkDataPckt.pack2Cell2_voltage_Lsb),
        U16(analogHkDataPckt.pack2Cell3_voltage_Msb, analogHkDataPckt.pack2Cell3_voltage_Lsb),
        U16(analogHkDataPckt.pack2Cell4_voltage_Msb, analogHkDataPckt.pack2Cell4_voltage_Lsb)
    );

    printk("PACK2_ISNS: %d\n", S16(analogHkDataPckt.pack2_current_Msb, analogHkDataPckt.pack2_current_Lsb));
    printk("PACK2_VSNS_HTR: %u\n", U16(analogHkDataPckt.pack2Heater_voltage_Msb, analogHkDataPckt.pack2Heater_voltage_Lsb));
    printk("PACK2_ISNS_HTR: %d\n", S16(analogHkDataPckt.pack2Heater_current_Msb, analogHkDataPckt.pack2Heater_current_Lsb));
    printk("PACK2_TEMP[2]: [%u, %u]\n",
        U16(analogHkDataPckt.pack2Temp1_Msb, analogHkDataPckt.pack2Temp1_Lsb),
        U16(analogHkDataPckt.pack2Temp2_Msb, analogHkDataPckt.pack2Temp2_Lsb)
    );

    printk("PACK3_VSNS[5]: [%u, %u, %u, %u, %u]\n",
        U16(analogHkDataPckt.pack3_voltage_Msb, analogHkDataPckt.pack3_voltage_Lsb),
        U16(analogHkDataPckt.pack3Cell1_voltage_Msb, analogHkDataPckt.pack3Cell1_voltage_Lsb),
        U16(analogHkDataPckt.pack3Cell2_voltage_Msb, analogHkDataPckt.pack3Cell2_voltage_Lsb),
        U16(analogHkDataPckt.pack3Cell3_voltage_Msb, analogHkDataPckt.pack3Cell3_voltage_Lsb),
        U16(analogHkDataPckt.pack3Cell4_voltage_Msb, analogHkDataPckt.pack3Cell4_voltage_Lsb)
    );

    printk("PACK3_ISNS: %d\n", S16(analogHkDataPckt.pack3_current_Msb, analogHkDataPckt.pack3_current_Lsb));
    printk("PACK3_VSNS_HTR: %u\n", U16(analogHkDataPckt.pack3Heater_voltage_Msb, analogHkDataPckt.pack3Heater_voltage_Lsb));
    printk("PACK3_ISNS_HTR: %d\n", S16(analogHkDataPckt.pack3Heater_current_Msb, analogHkDataPckt.pack3Heater_current_Lsb));
    printk("PACK3_TEMP[2]: [%u, %u]\n\n",
        U16(analogHkDataPckt.pack3Temp1_Msb, analogHkDataPckt.pack3Temp1_Lsb),
        U16(analogHkDataPckt.pack3Temp2_Msb, analogHkDataPckt.pack3Temp2_Lsb)
    );

    // PCBA Temps
    printk("PCBA_TEMP[3]: [%u, %u, %u]\n\n",
        U16(analogHkDataPckt.pduPcbTemp_Msb, analogHkDataPckt.pduPcbTemp_Lsb),
        U16(analogHkDataPckt.pcuPcbTemp_Msb, analogHkDataPckt.pcuPcbTemp_Lsb),
        U16(analogHkDataPckt.bmuPcbTemp_Msb, analogHkDataPckt.bmuPcbTemp_Lsb));

    // Checksum
    printk("CHECKSUM: 0x%02x \n\n", analogHkDataPckt.checksum);
}

void debug_print_digital_housekeeping(void) {
    uint8_t epsModeBits = (digitalHkDataPckt.epsMode >> 5) & 0x07;
    switch (epsModeBits) {
        case 0b000: printk("\n\nEPS Mode: Critical Mode\n"); break;
        case 0b001: printk("\nEPS Mode: Safe Mode\n"); break;
        case 0b010: printk("\nEPS Mode: Normal Mode\n"); break;
        case 0b011: printk("\nEPS Mode: Full Mode\n"); break;
        case 0b100: printk("\nEPS Mode: Initialization Mode\n"); break;
        default: printk("EPS Mode: Invalid value (%u)\n", epsModeBits); break;
    }


    printk("nBoots: %u\n", U16(digitalHkDataPckt.nBoots_Msb, digitalHkDataPckt.nBoots_Lsb));
    
    uint8_t bootReasonBits = (digitalHkDataPckt.lastBootReason >> 6) & 0x03;
    switch (bootReasonBits) {
        case 0b00: printk("Boot Reason: Unknown reset\n"); break;
        case 0b01: printk("Boot Reason: Internal WDT reset\n"); break;
        case 0b10: printk("Boot Reason: External WDT reset\n"); break;
        case 0b11: printk("Boot Reason: Reset command\n"); break;
        default: printk("Boot Reason: Invalid value (%u)\n\n", bootReasonBits); break;
    }

    printk("Pack1 SOC: %u\n", digitalHkDataPckt.pack1_soc);
    printk("Pack1 nCycles: %u\n",
        U16(digitalHkDataPckt.pack1_nCycles_Msb, digitalHkDataPckt.pack1_nCycles_Lsb)
    );
    printk("Pack1 maxTemp[2]: [%u, %u]\n",
        U16(digitalHkDataPckt.pack1maxBatTemp1_Msb, digitalHkDataPckt.pack1maxBatTemp1_Lsb),
        U16(digitalHkDataPckt.pack1maxBatTemp2_Msb, digitalHkDataPckt.pack1maxBatTemp2_Lsb)
    );
    printk("Pack1 minTemp[2]: [%u, %u]\n\n",
        U16(digitalHkDataPckt.pack1minBatTemp1_Msb, digitalHkDataPckt.pack1minBatTemp1_Lsb),
        U16(digitalHkDataPckt.pack1minBatTemp2_Msb, digitalHkDataPckt.pack1minBatTemp2_Lsb)
    );

    printk("Pack2 SOC: %u\n", digitalHkDataPckt.pack2_soc);
    printk("Pack2 nCycles: %u\n",
        U16(digitalHkDataPckt.pack2_nCycles_Msb, digitalHkDataPckt.pack2_nCycles_Lsb)
    );
    printk("Pack2 maxTemp[2]: [%u, %u]\n",
        U16(digitalHkDataPckt.pack2maxBatTemp1_Msb, digitalHkDataPckt.pack2maxBatTemp1_Lsb),
        U16(digitalHkDataPckt.pack2maxBatTemp2_Msb, digitalHkDataPckt.pack2maxBatTemp2_Lsb)
    );
    printk("Pack2 minTemp[2]: [%u, %u]\n\n",
        U16(digitalHkDataPckt.pack2minBatTemp1_Msb, digitalHkDataPckt.pack2minBatTemp1_Lsb),
        U16(digitalHkDataPckt.pack2minBatTemp2_Msb, digitalHkDataPckt.pack2minBatTemp2_Lsb)
    );

    printk("Pack3 SOC: %u\n", digitalHkDataPckt.pack3_soc);
    printk("Pack3 nCycles: %u\n",
        U16(digitalHkDataPckt.pack3_nCycles_Msb, digitalHkDataPckt.pack3_nCycles_Lsb)
    );
    printk("Pack3 maxTemp[2]: [%u, %u]\n",
        U16(digitalHkDataPckt.pack3maxBatTemp1_Msb, digitalHkDataPckt.pack3maxBatTemp1_Lsb),
        U16(digitalHkDataPckt.pack3maxBatTemp2_Msb, digitalHkDataPckt.pack3maxBatTemp2_Lsb)
    );
    printk("Pack3 minTemp[2]: [%u, %u]\n\n",
        U16(digitalHkDataPckt.pack3minBatTemp1_Msb, digitalHkDataPckt.pack3minBatTemp1_Lsb),
        U16(digitalHkDataPckt.pack3minBatTemp2_Msb, digitalHkDataPckt.pack3minBatTemp2_Lsb)
    );
}


void debug_print_config(void) {
    printk("\n\nInput power config.:\n");
    switch ((pduConfig.input_Channels_Msb >> 6) & 0b11) {
        case 0b00: printk("  X channel: auto\n"); break;
        case 0b01: printk("  X channel: disable\n"); break;
        case 0b10: printk("  X channel: enable\n"); break;
        default: printk("  X channel: RSVD\n"); break;
    }
    switch ((pduConfig.input_Channels_Msb >> 4) & 0b11) {
        case 0b00: printk("  Y channel: auto\n"); break;
        case 0b01: printk("  Y channel: disable\n"); break;
        case 0b10: printk("  Y channel: enable\n"); break;
        default: printk("  Y channel: RSVD\n"); break;
    }
    switch ((pduConfig.input_Channels_Msb >> 2) & 0b11) {
        case 0b00: printk("  Z channel: auto\n"); break;
        case 0b01: printk("  Z channel: disable\n"); break;
        case 0b10: printk("  Z channel: enable\n"); break;
        default: printk("  Z channel: RSVD\n"); break;
    }

    printk("\nOutput path config.:\n");
    switch ((pduConfig.powersource >> 7) & 0b1) {
        case 0b0: printk("  To LEPS (CN4): enable\n"); break;
        case 0b1: printk("  To LEPS (CN4): disable\n"); break;
    }
    switch ((pduConfig.powersource >> 6) & 0b1) {
        case 0b0: printk("  To ext. (CN3): enable\n"); break;
        case 0b1: printk("  To ext. (CN3): disable\n"); break;
    }
    switch ((pduConfig.powersource >> 4) & 0b11) {
        case 0b00: printk("  Power source: auto\n"); break;
        case 0b01: printk("  Power source: batteries\n"); break;
        case 0b10: printk("  Power source: solar panel\n"); break;
        case 0b11: printk("  Power source: RSVD\n"); break;
    }

    printk("\nCharger config.:\n");
    switch ((pduConfig.chargerConfig >> 7) & 0b1) {
        case 0b0: printk("  Software charger MPPT: disable\n"); break;
        case 0b1: printk("  Software charger MPPT: enable (TBI)\n"); break;
    }
    switch ((pduConfig.chargerConfig >> 6) & 0b1) {
        case 0b0: printk("  JEITA: disable\n"); break;
        case 0b1: printk("  JEITA: enable(TBI)\n"); break;
    }
    switch ((pduConfig.chargerConfig >> 4) & 0b11) {
        case 0b00: printk("  Charger 1: auto\n"); break;
        case 0b01: printk("  Charger 1: disable\n"); break;
        case 0b10: printk("  Charger 1: enable\n"); break;
        case 0b11: printk("  Charger 1: RSVD\n"); break;
    }
    switch ((pduConfig.chargerConfig >> 2) & 0b11) {
        case 0b00: printk("  Charger 2: auto\n"); break;
        case 0b01: printk("  Charger 2: disable\n"); break;
        case 0b10: printk("  Charger 2: enable\n"); break;
        case 0b11: printk("  Charger 2: RSVD\n"); break;
    }
    switch ((pduConfig.chargerConfig) & 0b11) {
        case 0b00: printk("  Charger 3: auto\n"); break;
        case 0b01: printk("  Charger 3: disable\n"); break;
        case 0b10: printk("  Charger 3: enable\n"); break;
        case 0b11: printk("  Charger 3: RSVD\n"); break;
    }

    printk("\nCharger 1 current limit: %u mA\n",
        U16(pduConfig.charger1_current_Msb, pduConfig.charger1_current_Lsb)
    );
    printk("Charger 2 current limit: %u mA\n",
        U16(pduConfig.charger2_current_Msb, pduConfig.charger2_current_Lsb)
    );
    printk("Charger 3 current limit: %u mA\n\n",
        U16(pduConfig.charger3_current_Msb, pduConfig.charger3_current_Lsb)
    );

    printk("Heater turn-on  temperature: %u dK\n",
        U16(pduConfig.minTempHeaterActivation_Msb, pduConfig.minTempHeaterActivation_Lsb)
    );
    printk("Heater turn-off temperature: %u dK\n\n",
        U16(pduConfig.maxTempHeaterDeactivation_Msb, pduConfig.maxTempHeaterDeactivation_Lsb)
    );

    printk("Nrml mode voltage threshold: %u mV\n",
        U16(pduConfig.nrmlModeVoltageThreshold_Msb, pduConfig.nrmlModeVoltageThreshold_Lsb)
    );
    printk("Safe mode voltage threshold: %u mV\n",
        U16(pduConfig.safeModeVoltageThreshold_Msb, pduConfig.safeModeVoltageThreshold_Lsb)
    );
    printk("Ctrc mode voltage threshold: %u mV\n\n",
        U16(pduConfig.crtcModeVoltageThreshold_Msb, pduConfig.crtcModeVoltageThreshold_Lsb)
    );


    printk("Operational mode controller: %s\n",
        (pduConfig.outputChannelController == 0x80) ? "on" : "off"
    );
    printk("Full mode channel mask: 0x%04X\n",
        U16(pduConfig.fullModeOutputConfig_Msb, pduConfig.fullModeOutputConfig_Lsb)
    );
    printk("Nrml mode channel mask: 0x%04X\n",
        U16(pduConfig.nrmlModeOutputConfig_Msb, pduConfig.nrmlModeOutputConfig_Lsb)
    );
    printk("Safe mode channel mask: 0x%04X\n",
        U16(pduConfig.safeModeOutputConfig_Msb, pduConfig.safeModeOutputConfig_Lsb)
    );
    printk("Ctrc mode channel mask: 0x%04X\n",
        U16(pduConfig.ctrcModeOutputConfig_Msb, pduConfig.ctrcModeOutputConfig_Lsb)
    );
    printk("Init mode channel mask: 0x%04X\n",
        U16(pduConfig.initModeOutputConfig_Msb, pduConfig.initModeOutputConfig_Lsb)
    );



    printk("\nOutput config.:\n");

    printk("\n");
}


void debug_print_eps_version(void) {
    printk("\nHardware version: %u\n", epsInfo[2]);
    printk("Software version: %u\n\n", epsInfo[3]);
}

#undef U16
#undef S16

#endif
