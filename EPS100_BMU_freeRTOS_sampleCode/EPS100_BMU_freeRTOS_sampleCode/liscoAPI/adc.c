/*
 * adc.c
 *
 *  Created on: Oct 11, 2023
 *      Author: bensh
 */

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <adc.h>

//*****************************************************************************
// List of Variables
//*****************************************************************************
//uint8_t adcValue[2];
//uint8_t startADC[1] = {0x01};
//uint8_t endADC[1] = {0x00};
//*****************************************************************************
// List of Functions
//*****************************************************************************

//*****************************************************************************
// See adc.h for details of how to use this function.
//*****************************************************************************
int getAllAdcData
(
    void
)
{
    uint8_t adcValue[2];

    adc12Read(VREF_2V5_VSNS, adcValue);
    //adc12Read(PCBA_TEMP, adcValue);

    adc12Read(MCU_3V3_VSNS, adcValue);
    adc12Read(MCU_3V3_ISNS, adcValue);

    adc12Read(DELIVERED_POWER_PACK1_VSNS, adcValue);
    adc12Read(DELIVERED_POWER_PACK1_ISNS, adcValue);
    adc12Read(DELIVERED_POWER_PACK2_VSNS, adcValue);
    adc12Read(DELIVERED_POWER_PACK2_ISNS, adcValue);
    adc12Read(DELIVERED_POWER_PACK3_VSNS, adcValue);
    adc12Read(DELIVERED_POWER_PACK3_ISNS, adcValue);

    adc12Read(HEATER_PACK1_VSNS, adcValue);
    adc12Read(HEATER_PACK1_ISNS, adcValue);
    adc12Read(HEATER_PACK2_VSNS, adcValue);
    adc12Read(HEATER_PACK2_ISNS, adcValue);
    adc12Read(HEATER_PACK3_VSNS, adcValue);
    adc12Read(HEATER_PACK3_ISNS, adcValue);

    // from BQ40z50// packVoltage
    // from BQ40z50// cell1Voltage
    // from BQ40z50// cell2Voltage
    // from BQ40z50// cell3Voltage
    // from BQ40z50// cell4Voltage
    // from BQ40z50// packCurrent
    // from BQ40z50// packSOC
    // from BQ40z50// packTemp1
    // from BQ40z50// packTemp2

    return 0;
}

//*****************************************************************************
// See adc.h for details of how to use this function.
//*****************************************************************************
uint8_t* adc12Read
(
    uint8_t adc12Channel,
    uint8_t *vol
)
{
    uint8_t adc8[2] = {0x00, 0x00};
    uint16_t adc16 = {0x0000};

    ADC12CTL0 &= ~ADC12SC;
    ADC12CTL0 |= ADC12SC | ADC12ENC;
    ADC12CTL1 |= ADC12CONSEQ_1;
    while(!(ADC12BUSY));

    switch(adc12Channel)
    {
        case VREF_2V5_VSNS:         // ADC12 CH2 :: VREF_2V5_VSNS :: Gain 5120
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM2, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN45_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case PCBA_TEMP:             // ADC12 CH11 :: PCBA_TEMP :: Gain TBD
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM11, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN45_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.bmuPcbTemp_Msb = adc8[0];
            analogHkDataPckt.bmuPcbTemp_Lsb = adc8[1];
            break;
        case MCU_3V3_VSNS:          // ADC12 CH3 :: MCU_3V3_VSNS :: Gain 5120
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM3, adc8), VREF_5V, ADC12_RESOLUTION);
            //uartTransmitData(CN45_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case MCU_3V3_ISNS:          // ADC12 CH4 :: MCU_3V3_ISNS :: Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM4, adc8), VREF_CUR, ADC12_RESOLUTION);
            //uartTransmitData(CN45_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case DELIVERED_POWER_PACK1_VSNS:    // ADC12 CH12 :: CHARGER_PACK1_VSNS :: Gain 5120
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM12, adc8), VREF_BAT, ADC12_RESOLUTION);
            //uartTransmitData(CN45_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case DELIVERED_POWER_PACK1_ISNS:    // ADC12 CH13 :: CHARGER_PACK1_ISNS :: Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM13, adc8), VREF_CUR, ADC12_RESOLUTION);
            //uartTransmitData(CN45_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case DELIVERED_POWER_PACK2_VSNS:  // ADC12 CH14 :: CHARGER_PACK2_VSNS :: Gain 5120
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM14, adc8), VREF_BAT, ADC12_RESOLUTION);
            //uartTransmitData(CN45_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case DELIVERED_POWER_PACK2_ISNS:  // ADC12 CH15 :: CHARGER_PACK2_ISNS :: Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM15, adc8), VREF_CUR, ADC12_RESOLUTION);
            //uartTransmitData(CN45_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case DELIVERED_POWER_PACK3_VSNS:  // ADC12 CH18 :: CHARGER_PACK3_VSNS :: Gain 5120
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM18, adc8), VREF_BAT, ADC12_RESOLUTION);
            //uartTransmitData(CN45_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case DELIVERED_POWER_PACK3_ISNS:  // ADC12 CH19 :: CHARGER_PACK3_ISNS :: Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM19, adc8), VREF_CUR, ADC12_RESOLUTION);
            //uartTransmitData(CN45_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case HEATER_PACK1_VSNS:  // ADC12 CH5 :: GAUGE_PACK1_VSNS :: Gain 5120
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM5, adc8), VREF_5V, ADC12_RESOLUTION);
            //uartTransmitData(CN45_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.batHeater_voltage_Msb = adc8[0];
            analogHkDataPckt.batHeater_voltage_Lsb = adc8[1];
            break;
        case HEATER_PACK1_ISNS:  // ADC12 CH6 :: GAUGE_PACK1_ISNS :: Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM6, adc8), VREF_CUR, ADC12_RESOLUTION);
            //uartTransmitData(CN45_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.batHeater_current_Msb = adc8[0];
            analogHkDataPckt.batHeater_current_Lsb = adc8[1];
            break;
        case HEATER_PACK2_VSNS:  // ADC12 CH7 :: GAUGE_PACK2_VSNS :: Gain 5120
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM7, adc8), VREF_5V, ADC12_RESOLUTION);
            //uartTransmitData(CN45_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case HEATER_PACK2_ISNS:  // ADC12 CH8 :: GAUGE_PACK2_ISNS :: Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM8, adc8), VREF_CUR, ADC12_RESOLUTION);
            //uartTransmitData(CN45_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case HEATER_PACK3_VSNS:  // ADC12 CH9 :: GAUGE_PACK3_VSNS :: Gain 5120
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM9, adc8), VREF_5V, ADC12_RESOLUTION);
            //uartTransmitData(CN45_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case HEATER_PACK3_ISNS:  // ADC12 CH10 :: GAUGE_PACK3_ISNS :: Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM10, adc8), VREF_CUR, ADC12_RESOLUTION);
            //uartTransmitData(CN45_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        default:
            break;
    }

    ADC12CTL0 &= ~ADC12ENC;
    return vol;
}

//*****************************************************************************
// See adc.h for details of how to use this function.
//*****************************************************************************
uint16_t adcToMiliVolts(uint8_t* adcData, uint16_t vref, uint8_t adcResolution)
{
    uint16_t value1 = (adcData[1]) | (adcData[0] << 8);

    uint16_t value2 = ((uint32_t)value1*vref) >> adcResolution;

    return value2;
}

//*****************************************************************************
// See adc.h for details of how to use this function.
//*****************************************************************************
uint16_t adcToMiliAmperes(uint8_t* adcData, uint16_t vref, uint8_t adcResolution)
{
    uint16_t value1 = (adcData[1]) | (adcData[0] << 8);

    uint16_t value2 = ((uint32_t)value1*vref) >> adcResolution;

    return value2;
}
