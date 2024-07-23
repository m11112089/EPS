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
    //I2C_Master_WriteReg(ADC128_0_ADDR, CONFIG_REG, startADC, sizeof(startADC));
    adc128Read(CN22_VSYS_VSNS, adcValue);    //  @ channel#0 .:. Vsys Voltage             :: 0x2F7E == 12158 mV
    adc128Read(CONV_12V_VSNS, adcValue);    //  @ channel#1 .:. 12V Converter Voltage    :: 0x1917 == 6423 mV
    adc128Read(CONV_5V_VSNS, adcValue);    //  @ channel#2 .:. 5V Converter Voltage     :: 0x13C5 == 5061 mV
    adc128Read(CONV_3V3_VSNS, adcValue);    //  @ channel#3 .:. 3V3 Converter Voltage    :: 0x3301 == 3301 mV
    adc128Read(CONV_12V_ISNS, adcValue);    //  @ channel#4 .:. 12V Converter Current    :: 0x0226 == 550 mA
    adc128Read(CN33_SW1_12V_ISNS, adcValue);    //  @ channel#5 .:. 12V SW1 Current          :: 0x000A == 10 mA
    adc128Read(CN35_SW2_12V_ISNS, adcValue);    //  @ channel#6 .:. 12V SW2 Current          :: 0x000A == 10 mA
    adc128Read(PCBA_TEMP, adcValue);    //  @ channel#7 .:. PCBA Temperature         :: 0x028A temp
    //I2C_Master_WriteReg(ADC128_0_ADDR, CONFIG_REG, endADC, sizeof(endADC));

    //I2C_Master_WriteReg(ADC128_1_ADDR, CONFIG_REG, startADC, sizeof(startADC));
    adc128Read(CN26_VBAT_VSNS, adcValue);    //  @ channel#0 .:. BAT AlwaysON1 Voltage    :: 0x2F74 == 12148 mV
    adc128Read(CN31_VBAT_VSNS, adcValue);    //  @ channel#1 .:. BAT AlwaysON2 Voltage    :: 0x2F89 == 12169 mV
    adc128Read(CN33_SW1_12V_VSNS, adcValue);    //  @ channel#2 .:. 12V Switchable1 Voltage  :: 0x2D93 == 11667 mV
    adc128Read(CN35_SW2_12V_VSNS, adcValue);    //  @ channel#3 .:. 12V Switchable2 Voltage  :: 0x2D7D == 11645 mV
    adc128Read(CN36_5V_ALW1_VSNS, adcValue);    //  @ channel#4 .:. 5V AlwaysON1 Voltage     :: 0x13BD == 5053 mV
    adc128Read(CN31_5V_ALW2_VSNS, adcValue);    //  @ channel#5 .:. 5V AlwaysON2 Voltage     :: 0x13B8 == 5048 mV
    adc128Read(CN39_3V3_ALW1_VSNS, adcValue);    //  @ channel#6 .:. 3V3 AlwaysON1 Voltage    :: 0x0CE5 == 3301 mV
    adc128Read(CN31_3V3_ALW2_VSNS, adcValue);    //  @ channel#7 .:. 3V3 AlwaysON2 Voltage    :: 0x0CE9 == 3305 mV
    //I2C_Master_WriteReg(ADC128_1_ADDR, CONFIG_REG, endADC, sizeof(endADC));

    //I2C_Master_WriteReg(ADC128_2_ADDR, CONFIG_REG, startADC, sizeof(startADC));
    adc128Read(CN30_5V_SW1_VSNS, adcValue);    //  @ channel#0 .:. 5V Switchable1 Voltage   :: 0x13C2 == 5058 mV
    adc128Read(CN30_5V_SW2_VSNS, adcValue);    //  @ channel#1 .:. 5V Switchable1 Voltage   :: 0x13C6 == 5062 mV
    adc128Read(CN30_5V_SW3_VSNS, adcValue);    //  @ channel#2 .:. 5V Switchable1 Voltage   :: 0x5050 == 5050 mV
    adc128Read(CN37_5V_SW4_VSNS, adcValue);    //  @ channel#3 .:. 5V Switchable1 Voltage   :: 0x13C1 == 5057 mV
    adc128Read(CN30_3V3_SW1_VSNS, adcValue);    //  @ channel#4 .:. 3V3 Switchable1 Voltage  :: 0x0CE9 == 3305 mV
    adc128Read(CN30_3V3_SW2_VSNS, adcValue);    //  @ channel#5 .:. 3V3 Switchable1 Voltage  :: 0x0CE1 == 3297 mV
    adc128Read(CN30_3V3_SW3_VSNS, adcValue);    //  @ channel#6 .:. 3V3 Switchable1 Voltage  :: 0x0CE9 == 3305 mV
    adc128Read(CN38_3V3_SW4_VSNS, adcValue);    //  @ channel#7 .:. 3V3 Switchable1 Voltage  :: 0x0CE5 == 3301 mV
    //I2C_Master_WriteReg(ADC128_2_ADDR, CONFIG_REG, endADC, sizeof(endADC));

    adc12Read(VREF_2V5_VSNS, adcValue);
    adc12Read(CN22_VSYS_ISNS, adcValue);
    adc12Read(CN26_VBAT_ISNS, adcValue);
    adc12Read(CN31_VBAT_ISNS, adcValue);
    adc12Read(CONV_5V_ISNS, adcValue);
    adc12Read(CN36_5V_ALW1_ISNS, adcValue);
    adc12Read(CN31_5V_ALW2_ISNS, adcValue);
    adc12Read(CN30_5V_SW1_ISNS, adcValue);
    adc12Read(CN30_5V_SW2_ISNS, adcValue);
    wait_ms(1000);

    adc12Read(CN30_5V_SW3_ISNS, adcValue);
    adc12Read(CN37_5V_SW4_ISNS, adcValue);
    adc12Read(CONV_3V3_ISNS, adcValue);
    adc12Read(CN39_3V3_ALW1_ISNS, adcValue);
    adc12Read(CN31_3V3_ALW2_ISNS, adcValue);
    adc12Read(CN30_3V3_SW1_ISNS, adcValue);
    adc12Read(CN30_3V3_SW2_ISNS, adcValue);
    adc12Read(CN30_3V3_SW3_ISNS, adcValue);
    adc12Read(CN38_3V3_SW4_ISNS, adcValue);
    wait_ms(1000);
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
        case VREF_2V5_VSNS:  // ADC12 CH2  :: Gain 1
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM2, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case CN22_VSYS_ISNS:  // ADC12 CH3  :: Gain 0.01*I*80
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM3, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case CN26_VBAT_ISNS:  // ADC12 CH4 :: Gain 0.01*I*80
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM4, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN26ALW1_VBAT_current_Msb = adc8[0];
            analogHkDataPckt.CN26ALW1_VBAT_current_Lsb = adc8[1];
            break;
        case CN31_VBAT_ISNS:  // ADC12 CH5  :: Gain 0.01*I*80
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM5, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN31ALW2_VBAT_current_Msb = adc8[0];
            analogHkDataPckt.CN31ALW2_VBAT_current_Lsb = adc8[1];
            break;
        case CONV_5V_ISNS:  // ADC12 CH6  :: Gain 0.01*I*80
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM6, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case CN36_5V_ALW1_ISNS:  // ADC12 CH7  :: Gain 0.01*I*80
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM7, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN30ALW1_5V_current_Msb = adc8[0];
            analogHkDataPckt.CN30ALW1_5V_current_Lsb = adc8[1];
            break;
        case CN31_5V_ALW2_ISNS:  // ADC12 CH8  :: Gain 0.01*I*80
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM8, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN36ALW2_5V_current_Msb = adc8[0];
            analogHkDataPckt.CN36ALW2_5V_current_Lsb = adc8[1];
            break;
        case CN30_5V_SW1_ISNS:  // ADC12 CH9  :: Gain 0.01*I*80
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM9, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case CN30_5V_SW2_ISNS:  // ADC12 CH10  :: Gain 0.01*I*80
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM10, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case CN30_5V_SW3_ISNS:  // ADC12 CH11  :: Gain 0.01*I*80
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM11, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case CN37_5V_SW4_ISNS:  // ADC12 CH12  :: Gain 0.01*I*80
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM12, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case CONV_3V3_ISNS:  // ADC12 CH13  :: Gain 0.01*I*80
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM13, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case CN39_3V3_ALW1_ISNS:  // ADC12 CH14  :: Gain 0.01*I*80
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM14, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN30ALW1_3V3_current_Msb = adc8[0];
            analogHkDataPckt.CN30ALW1_3V3_current_Lsb = adc8[1];
            break;
        case CN31_3V3_ALW2_ISNS:  // ADC12 CH15  :: Gain 0.01*I*80
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM15, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN39ALW2_3V3_current_Msb = adc8[0];
            analogHkDataPckt.CN39ALW2_3V3_current_Lsb = adc8[1];
            break;
        case CN30_3V3_SW1_ISNS:  // ADC12 CH16  :: Gain 0.01*I*80
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM16, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN30SW1_3V3_current_Msb = adc8[0];
            analogHkDataPckt.CN30SW1_3V3_current_Lsb = adc8[1];
            break;
        case CN30_3V3_SW2_ISNS:  // ADC12 CH17  :: Gain 0.01*I*80
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM17, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN30SW2_3V3_current_Msb = adc8[0];
            analogHkDataPckt.CN30SW2_3V3_current_Lsb = adc8[1];
            break;
        case CN30_3V3_SW3_ISNS:  // ADC12 CH18  :: Gain 0.01*I*80
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM18, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN30SW3_3V3_current_Msb = adc8[0];
            analogHkDataPckt.CN30SW3_3V3_current_Lsb = adc8[1];
            break;
        case CN38_3V3_SW4_ISNS:  // ADC12 CH19  :: Gain 0.01*I*80
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM19, adc8), VREF_2V5, ADC12_RESOLUTION);
            //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN37SW4_3V3_current_Msb = adc8[0];
            analogHkDataPckt.CN37SW4_3V3_current_Lsb = adc8[1];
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
        case CN22_VSYS_VSNS:    // ADC0 CH0  :: Gain 57/10
            adc128Device = adc128_0; adc128Channel = adc128_channel0;
            transmitterBuffer = CHANNEL_READINGS_REG_0; break;
        case CONV_12V_VSNS:     // ADC0 CH1  :: Gain 57/10
            adc128Device = adc128_0; adc128Channel = adc128_channel1;
            transmitterBuffer = CHANNEL_READINGS_REG_1; break;
        case CONV_5V_VSNS:      // ADC0 CH2  :: Gain 94/57
            adc128Device = adc128_0; adc128Channel = adc128_channel2;
            transmitterBuffer = CHANNEL_READINGS_REG_2; break;
        case CONV_3V3_VSNS:     // ADC0 CH3  :: Gain 94/57
            adc128Device = adc128_0; adc128Channel = adc128_channel3;
            transmitterBuffer = CHANNEL_READINGS_REG_3; break;
        case CONV_12V_ISNS:     // ADC0 CH4  :: Gain 0.01*I*80
            adc128Device = adc128_0; adc128Channel = adc128_channel4;
            transmitterBuffer = CHANNEL_READINGS_REG_4; break;
        case CN33_SW1_12V_ISNS: // ADC0 CH5  :: Gain 0.01*I*80
            adc128Device = adc128_0; adc128Channel = adc128_channel5;
            transmitterBuffer = CHANNEL_READINGS_REG_5; break;
        case CN35_SW2_12V_ISNS: // ADC0 CH6  :: Gain 0.01*I*80
            adc128Device = adc128_0; adc128Channel = adc128_channel6;
            transmitterBuffer = CHANNEL_READINGS_REG_6; break;
        case PCBA_TEMP:         // ADC0 CH7  :: PCBA Temp
            adc128Device = adc128_0; adc128Channel = adc128_channel7;
            transmitterBuffer = CHANNEL_READINGS_REG_7; break;

        case CN26_VBAT_VSNS:    // ADC1 CH 0  :: Gain 57/10
            adc128Device = adc128_1; adc128Channel = adc128_channel0;
            transmitterBuffer = CHANNEL_READINGS_REG_0; break;
        case CN31_VBAT_VSNS:    // ADC1 CH 1  :: Gain 57/10
            adc128Device = adc128_1; adc128Channel = adc128_channel1;
            transmitterBuffer = CHANNEL_READINGS_REG_1; break;
        case CN33_SW1_12V_VSNS: // ADC1 CH 2  :: Gain 57/10
            adc128Device = adc128_1; adc128Channel = adc128_channel2;
            transmitterBuffer = CHANNEL_READINGS_REG_2; break;
        case CN35_SW2_12V_VSNS: // ADC1 CH 3  :: Gain 57/10
            adc128Device = adc128_1; adc128Channel = adc128_channel3;
            transmitterBuffer = CHANNEL_READINGS_REG_3; break;
        case CN36_5V_ALW1_VSNS: // ADC1 CH 4  :: Gain 94/47
            adc128Device = adc128_1; adc128Channel = adc128_channel4;
            transmitterBuffer = CHANNEL_READINGS_REG_4; break;
        case CN31_5V_ALW2_VSNS: // ADC1 CH 5  :: Gain 94/47
            adc128Device = adc128_1; adc128Channel = adc128_channel5;
            transmitterBuffer = CHANNEL_READINGS_REG_5; break;
        case CN39_3V3_ALW1_VSNS:// ADC1 CH 6  :: Gain 94/47
            adc128Device = adc128_1; adc128Channel = adc128_channel6;
            transmitterBuffer = CHANNEL_READINGS_REG_6; break;
        case CN31_3V3_ALW2_VSNS:// ADC1 CH 7  :: Gain 94/47
            adc128Device = adc128_1; adc128Channel = adc128_channel7;
            transmitterBuffer = CHANNEL_READINGS_REG_7; break;

        case CN30_5V_SW1_VSNS:
            adc128Device = adc128_2; adc128Channel = adc128_channel0;
            transmitterBuffer = CHANNEL_READINGS_REG_0; break;
        case CN30_5V_SW2_VSNS:
            adc128Device = adc128_2; adc128Channel = adc128_channel1;
            transmitterBuffer = CHANNEL_READINGS_REG_1; break;
        case CN30_5V_SW3_VSNS:
            adc128Device = adc128_2; adc128Channel = adc128_channel2;
            transmitterBuffer = CHANNEL_READINGS_REG_2; break;
        case CN37_5V_SW4_VSNS:
            adc128Device = adc128_2; adc128Channel = adc128_channel3;
            transmitterBuffer = CHANNEL_READINGS_REG_3; break;
        case CN30_3V3_SW1_VSNS:
            adc128Device = adc128_2; adc128Channel = adc128_channel4;
            transmitterBuffer = CHANNEL_READINGS_REG_4; break;
        case CN30_3V3_SW2_VSNS:
            adc128Device = adc128_2; adc128Channel = adc128_channel5;
            transmitterBuffer = CHANNEL_READINGS_REG_5; break;
        case CN30_3V3_SW3_VSNS:
            adc128Device = adc128_2; adc128Channel = adc128_channel6;
            transmitterBuffer = CHANNEL_READINGS_REG_6; break;
        case CN38_3V3_SW4_VSNS:
            adc128Device = adc128_2; adc128Channel = adc128_channel7;
            transmitterBuffer = CHANNEL_READINGS_REG_7; break;
    }

    uint8_t adc8[2] = {0x00, 0x00};
    uint16_t adc16 = {0x0000};
    //uint8_t startADC[1] = {0x01};
    //uint8_t endADC[1] = {0x00};

    switch(adc128Device) {
        case adc128_0:
            //I2C_Master_WriteReg(ADC128_0_ADDR, CONFIG_REG, startADC, sizeof(startADC));
            wait_ms(100);
            I2C_Master_ReadReg_with_timeout(ADC128_0_ADDR, transmitterBuffer, 4, 100);
            CopyArray(ReceiveBuf, receiverBuffer, sizeof(receiverBuffer));
            if (adc128Channel == adc128_channel0) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_12V, ADC128_RESOLUTION);
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel1) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_12V, ADC128_RESOLUTION);
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel2) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_5V, ADC128_RESOLUTION);
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel3) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_3V3, ADC128_RESOLUTION);
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel4) {
                adc16 = adcToMiliAmperes(receiverBuffer, VREF_CUR, ADC128_RESOLUTION);
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel5) {
                adc16 = adcToMiliAmperes(receiverBuffer, VREF_CUR, ADC128_RESOLUTION);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN33SW1_12V_current_Msb = adc8[0];
                analogHkDataPckt.CN33SW1_12V_current_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel6) {
                adc16 = adcToMiliAmperes(receiverBuffer, VREF_CUR, ADC128_RESOLUTION);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN35SW2_12V_current_Msb = adc8[0];
                analogHkDataPckt.CN35SW2_12V_current_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel7) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_5V, ADC128_RESOLUTION);
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            }
            //I2C_Master_WriteReg(ADC128_0_ADDR, CONFIG_REG, endADC, sizeof(endADC));
            break;
        case adc128_1:
            //I2C_Master_WriteReg(ADC128_1_ADDR, CONFIG_REG, startADC, sizeof(startADC));
            wait_ms(100);
            I2C_Master_ReadReg_with_timeout(ADC128_1_ADDR, transmitterBuffer, 4, 100);
            CopyArray(ReceiveBuf, receiverBuffer, sizeof(receiverBuffer));

            if (adc128Channel == adc128_channel0) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_12V, ADC128_RESOLUTION);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN26ALW1_VBAT_voltage_Msb = adc8[0];
                analogHkDataPckt.CN26ALW1_VBAT_voltage_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel1) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_12V, ADC128_RESOLUTION);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN31ALW2_VBAT_voltage_Msb = adc8[0];
                analogHkDataPckt.CN31ALW2_VBAT_voltage_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel2) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_12V, ADC128_RESOLUTION);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN33SW1_12V_voltage_Msb = adc8[0];
                analogHkDataPckt.CN33SW1_12V_voltage_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));

            } else if (adc128Channel == adc128_channel3) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_12V, ADC128_RESOLUTION);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN35SW2_12V_voltage_Msb = adc8[0];
                analogHkDataPckt.CN35SW2_12V_voltage_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel4) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_5V, ADC128_RESOLUTION);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN36ALW1_5V_voltage_Msb = adc8[0];
                analogHkDataPckt.CN36ALW1_5V_voltage_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel5) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_5V, ADC128_RESOLUTION);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN30ALW2_5V_voltage_Msb = adc8[0];
                analogHkDataPckt.CN30ALW2_5V_voltage_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel6) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_3V3, ADC128_RESOLUTION);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN39ALW1_3V3_voltage_Msb = adc8[0];
                analogHkDataPckt.CN39ALW1_3V3_voltage_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel7) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_3V3, ADC128_RESOLUTION);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN30ALW2_3V3_voltage_Msb = adc8[0];
                analogHkDataPckt.CN30ALW2_3V3_voltage_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            }
            //I2C_Master_WriteReg(ADC128_1_ADDR, CONFIG_REG, endADC, sizeof(endADC));
            break;
        case adc128_2:
            //I2C_Master_WriteReg(ADC128_2_ADDR, CONFIG_REG, startADC, sizeof(startADC));
            wait_ms(100);
            I2C_Master_ReadReg_with_timeout(ADC128_2_ADDR, transmitterBuffer, 4, 100);
            CopyArray(ReceiveBuf, receiverBuffer, sizeof(receiverBuffer));
            if (adc128Channel == adc128_channel0) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_5V, ADC128_RESOLUTION);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN30SW1_5V_voltage_Msb = adc8[0];
                analogHkDataPckt.CN30SW1_5V_voltage_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel1) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_5V, ADC128_RESOLUTION);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN30SW2_5V_voltage_Msb = adc8[0];
                analogHkDataPckt.CN30SW2_5V_voltage_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel2) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_5V, ADC128_RESOLUTION);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN30SW3_5V_voltage_Msb = adc8[0];
                analogHkDataPckt.CN30SW3_5V_voltage_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel3) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_5V, ADC128_RESOLUTION);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN38SW4_5V_voltage_Msb = adc8[0];
                analogHkDataPckt.CN38SW4_5V_voltage_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel4) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_3V3, ADC128_RESOLUTION);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN30SW1_3V3_voltage_Msb = adc8[0];
                analogHkDataPckt.CN30SW1_3V3_voltage_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel5) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_3V3, ADC128_RESOLUTION);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN30SW2_3V3_voltage_Msb = adc8[0];
                analogHkDataPckt.CN30SW2_3V3_voltage_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel6) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_3V3, ADC128_RESOLUTION);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN30SW3_3V3_voltage_Msb = adc8[0];
                analogHkDataPckt.CN30SW3_3V3_voltage_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel7) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_3V3, ADC128_RESOLUTION);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN37SW4_3V3_voltage_Msb = adc8[0];
                analogHkDataPckt.CN37SW4_3V3_voltage_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            }
            //I2C_Master_WriteReg(ADC128_2_ADDR, CONFIG_REG, endADC, sizeof(endADC));
            break;
        default:
            break;
    }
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
