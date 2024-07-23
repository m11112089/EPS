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
uint8_t adcValue[2];
//uint8_t startADC[1] = {0x01};
uint8_t endADC[1] = {0x00};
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
    //I2C_Master_WriteReg(ADC128_0_ADDR, CONFIG_REG, startADC, sizeof(startADC));
    //wait_ms(500);   // This delay ensures that the ADC128 will perform all ADC conversions
    adc128Read(CN1_CN3_BCR_VSNS, adcValue); //  @ channel#0 .:. BCR_VSNS        :: 0x4210 ==  16912 mV
    adc128Read(CN1_CN3_BCR_ISNS, adcValue); //  @ channel#1 .:. BCR_ISNS        :: 0x02F0 ==  46 mA
    adc128Read(CN4_VBUS_VSNS, adcValue);    //  @ channel#2 .:. VBUS_VSNS       :: 0x4232 ==  16946 mV
    adc128Read(CN4_VBUS_ISNS, adcValue);    //  @ channel#3 .:. VBUS_ISNS       :: 0x02F0 ==  65 mA
    adc128Read(MCU_VSNS, adcValue);         //  @ channel#4 .:. MCU_VSNS        :: 0x0CEF ==  3311 mV
    adc128Read(MCU_ISNS, adcValue);         //  @ channel#5 .:. MCU_ISNS        :: 0x02F0 ==  63 mA
    adc128Read(VREF_ADC128_VSNS, adcValue); //  @ channel#6 .:. VREF_ADC128     :: 0x0604 ==  0 C
    adc128Read(PCBA_TEMP, adcValue);        //  @ channel#7 .:. PCBA Temp       :: 0x05E0 temp
    //I2C_Master_WriteReg(ADC128_0_ADDR, CONFIG_REG, endADC, sizeof(endADC));
    //wait_ms(500);

    adc12Read(VREF_2V5_VSNS, adcValue);     //  @ channelA2 .:. VREF_2V5        :: 0x09C2 ==  2498 mV

    adc12Read(SPX_VSNS, adcValue);          //  @ channelA3 .:. SPX_VSNS        :: 0x059C ==  1436 mV
    adc12Read(SPX_MPPT_VSNS, adcValue);     //  @ channelA4 .:. SPX_MPPT_VSNS   :: 0x0059 ==  89 mV
    adc12Read(SPX_BCR_VSNS, adcValue);      //  @ channelA5 .:. SPX_BCR_VSNS    :: 0x01C5 ==  453 mV
    adc12Read(SPX_ISNS, adcValue);          //  @ channelA6 .:. SPX_ISNS        :: 0x0002 ==  2 mA
    adc12Read(SPX_MPPT_ISNS, adcValue);     //  @ channelA7 .:. SPX_MPPT_ISNS   :: 0x0000 ==  0 mA
    //wait_ms(1000);

    adc12Read(SPY_VSNS, adcValue);          //  @ channelA8 .:. SPY_VSNS        :: 0x2F6D ==  12141 mV
    adc12Read(SPY_MPPT_VSNS, adcValue);     //  @ channelA9 .:. SPY_MPPT_VSNS   :: 0x4452 ==  17490 mV
    adc12Read(SPY_BCR_VSNS, adcValue);      //  @ channelA10.:. SPY_BCR_VSNS    :: 0x4496 ==  17558 mV
    adc12Read(SPY_ISNS, adcValue);          //  @ channelA11.:. SPY_ISNS        :: 0x0037 ==  55 mA
    adc12Read(SPY_MPPT_ISNS, adcValue);     //  @ channelA12.:. SPY_MPPT_ISNS   :: 0x0002 ==  2 mA
    //wait_ms(1000);

    adc12Read(SPZ_VSNS, adcValue);          //  @ channelA13.:. SPZ_VSNS        :: 0x05B8 ==  1464 mV
    adc12Read(SPZ_MPPT_VSNS, adcValue);     //  @ channelA14.:. SPZ_MPPT_VSNS   :: 0x0037 ==  55 mV
    adc12Read(SPZ_BCR_VSNS, adcValue);      //  @ channelA15.:. SPZ_BCR_VSNS    :: 0x019C ==  412 mV
    adc12Read(SPZ_ISNS, adcValue);          //  @ channelA16.:. SPZ_ISNS        :: 0x0002 ==  2 mA
    adc12Read(SPZ_MPPT_ISNS, adcValue);     //  @ channelA17.:. SPZ_MPPT_ISNS   :: 0x0000 ==  0 mA
    //wait_ms(1000);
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
        case VREF_2V5_VSNS:     // ADC12 CH2  :: Gain 1
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM2, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN48_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case SPX_VSNS:          // ADC12 CH3  :: SPX * Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM3, adc8), VREF_17V, ADC12_RESOLUTION);
            uartTransmitData(CN18_A0_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.spx_voltage_Msb = adc8[0];
            analogHkDataPckt.spx_voltage_Lsb = adc8[1];
            break;
        case SPX_MPPT_VSNS:     // ADC12 CH4  :: SPX_MPPT * Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM4, adc8), VREF_17V, ADC12_RESOLUTION);
            uartTransmitData(CN18_A0_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.mpptx_voltage_Msb = adc8[0];
            analogHkDataPckt.mpptx_voltage_Lsb = adc8[1];
            break;
        case SPX_BCR_VSNS:      // ADC12 CH5  :: SPX_BCR * Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM5, adc8), VREF_17V, ADC12_RESOLUTION);
            //uartTransmitData(CN48_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case SPX_ISNS:          // ADC12 CH6  :: Gain 0.01*I*50
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM6, adc8), VREF_CUR, ADC12_RESOLUTION);
            uartTransmitData(CN18_A0_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.spx_current_Msb = adc8[0];
            analogHkDataPckt.spx_current_Lsb = adc8[1];
            break;
        case SPX_MPPT_ISNS:     // ADC12 CH7  :: Gain 0.01*I*20
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM7, adc8), VREF_CUR, ADC12_RESOLUTION);
            uartTransmitData(CN18_A0_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.mpptx_current_Msb = adc8[0];
            analogHkDataPckt.mpptx_current_Lsb = adc8[1];
            break;
        case SPY_VSNS:          // ADC12 CH8  :: SPY * Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM8, adc8), VREF_17V, ADC12_RESOLUTION);
            uartTransmitData(CN18_A0_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.spy_voltage_Msb = adc8[0];
            analogHkDataPckt.spy_voltage_Lsb = adc8[1];
            break;
        case SPY_MPPT_VSNS:     // ADC12 CH9  :: SPY_MPPT * Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM9, adc8), VREF_17V, ADC12_RESOLUTION);
            uartTransmitData(CN18_A0_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.mppty_voltage_Msb = adc8[0];
            analogHkDataPckt.mppty_voltage_Lsb = adc8[1];
            break;
        case SPY_BCR_VSNS:      // ADC12 CH10  :: SPY_BCR * Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM10, adc8), VREF_17V, ADC12_RESOLUTION);
            //uartTransmitData(CN48_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case SPY_ISNS:          // ADC12 CH11  :: Gain 0.01*I*50
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM11, adc8), VREF_CUR, ADC12_RESOLUTION);
            uartTransmitData(CN18_A0_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.spy_current_Msb = adc8[0];
            analogHkDataPckt.spy_current_Lsb = adc8[1];
            break;
        case SPY_MPPT_ISNS:     // ADC12 CH12  :: Gain 0.01*I*20
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM12, adc8), VREF_CUR, ADC12_RESOLUTION);
            uartTransmitData(CN18_A0_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.mppty_current_Msb = adc8[0];
            analogHkDataPckt.mppty_current_Lsb = adc8[1];
            break;
        case SPZ_VSNS:          // ADC12 CH13  :: SPZ * Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM13, adc8), VREF_17V, ADC12_RESOLUTION);
            uartTransmitData(CN18_A0_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.spz_voltage_Msb = adc8[0];
            analogHkDataPckt.spz_voltage_Lsb = adc8[1];
            break;
        case SPZ_MPPT_VSNS:     // ADC12 CH14  :: SPZ_MPPT * Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM14, adc8), VREF_17V, ADC12_RESOLUTION);
            uartTransmitData(CN18_A0_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.mpptz_voltage_Msb = adc8[0];
            analogHkDataPckt.mpptz_voltage_Lsb = adc8[1];
            break;
        case SPZ_BCR_VSNS:      // ADC12 CH15  :: SPZ_BCR * Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM15, adc8), VREF_17V, ADC12_RESOLUTION);
            //uartTransmitData(CN48_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case SPZ_ISNS:          // ADC12 CH16  :: Gain 0.01*I*50
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM16, adc8), VREF_CUR, ADC12_RESOLUTION);
            uartTransmitData(CN18_A0_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.spz_current_Msb = adc8[0];
            analogHkDataPckt.spz_current_Lsb = adc8[1];
            break;
        case SPZ_MPPT_ISNS:     // ADC12 CH17  :: Gain 0.01*I*20
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM17, adc8), VREF_CUR, ADC12_RESOLUTION);
            uartTransmitData(CN18_A0_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.mpptz_current_Msb = adc8[0];
            analogHkDataPckt.mpptz_current_Lsb = adc8[1];
            break;
        default:
            break;
    }

    ADC12CTL0 &= ~ADC12ENC;
    return 0;
}

//*****************************************************************************
// See adc.h for details of how to use this function.
//*****************************************************************************
uint8_t* adc128Read
(
    uint8_t adcChannel,
    uint8_t *vol
)
{
    static uint8_t transmitterBuffer;
    static uint8_t receiverBuffer[2] = {0x00};
    static uint8_t adc128Device;
    static uint8_t adc128Channel;

    switch(adcChannel)
    {
        case CN1_CN3_BCR_VSNS:    // ADC0 CH0  :: Gain 57/10
            adc128Device = adc128_0; adc128Channel = adc128_channel0;
            transmitterBuffer = CHANNEL_READINGS_REG_0; break;
        case CN1_CN3_BCR_ISNS:     // ADC0 CH1  :: Gain 57/10
            adc128Device = adc128_0; adc128Channel = adc128_channel1;
            transmitterBuffer = CHANNEL_READINGS_REG_1; break;
        case CN4_VBUS_VSNS:      // ADC0 CH2  :: Gain 94/57
            adc128Device = adc128_0; adc128Channel = adc128_channel2;
            transmitterBuffer = CHANNEL_READINGS_REG_2; break;
        case CN4_VBUS_ISNS:     // ADC0 CH3  :: Gain 94/57
            adc128Device = adc128_0; adc128Channel = adc128_channel3;
            transmitterBuffer = CHANNEL_READINGS_REG_3; break;
        case MCU_VSNS:     // ADC0 CH4  :: Gain 0.01*I*80
            adc128Device = adc128_0; adc128Channel = adc128_channel4;
            transmitterBuffer = CHANNEL_READINGS_REG_4; break;
        case MCU_ISNS: // ADC0 CH5  :: Gain 0.01*I*80
            adc128Device = adc128_0; adc128Channel = adc128_channel5;
            transmitterBuffer = CHANNEL_READINGS_REG_5; break;
        case VREF_ADC128_VSNS: // ADC0 CH6  :: Gain 0.01*I*80
            adc128Device = adc128_0; adc128Channel = adc128_channel6;
            transmitterBuffer = CHANNEL_READINGS_REG_6; break;
        case PCBA_TEMP:         // ADC0 CH7  :: PCBA Temp
            adc128Device = adc128_0; adc128Channel = adc128_channel7;
            transmitterBuffer = CHANNEL_READINGS_REG_7; break;
    }

    uint8_t adc8[2] = {0x00, 0x00};
    uint16_t adc16 = {0x0000};

    switch(adc128Device) {
        case adc128_0:
            //I2C_Master_WriteReg(ADC128_0_ADDR, CONFIG_REG, startADC, sizeof(startADC));
            wait_ms(200);
            I2C_Master_ReadReg_with_timeout(ADC128_0_ADDR, transmitterBuffer, 4, 100);
            CopyArray(ReceiveBuf, receiverBuffer, sizeof(receiverBuffer));
            //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, receiverBuffer[0]);
            //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, receiverBuffer[1]);
            if (adc128Channel == adc128_channel0) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_17V, ADC128_RESOLUTION);
                //uartTransmitData(CN48_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel1) {
                adc16 = adcToMiliAmperes(receiverBuffer, VREF_CUR, ADC128_RESOLUTION);
                //uartTransmitData(CN48_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel2) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_17V, ADC128_RESOLUTION);
                //uartTransmitData(CN48_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel3) {
                adc16 = adcToMiliAmperes(receiverBuffer, VREF_CUR, ADC128_RESOLUTION);
                //uartTransmitData(CN48_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel4) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_3V3, ADC128_RESOLUTION);
                //uartTransmitData(CN48_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel5) {
                adc16 = adcToMiliAmperes(receiverBuffer, VREF_CUR, ADC128_RESOLUTION);
                //uartTransmitData(CN48_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel6) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_2V56, ADC128_RESOLUTION);
                //uartTransmitData(CN48_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel7) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_2V5, ADC128_RESOLUTION);
                //uartTransmitData(CN48_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            }
            //I2C_Master_WriteReg(ADC128_0_ADDR, CONFIG_REG, endADC, sizeof(endADC));
            break;
        default:
            break;
    }

    //uartTransmitData(CN48_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
    //CopyArray(ReceiveBuf, receiverBuffer, sizeof(receiverBuffer));
    //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, receiverBuffer[0]);
    //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, receiverBuffer[1]);

    int16ToInt8(adc16, receiverBuffer);
    return receiverBuffer;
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
