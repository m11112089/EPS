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

#pragma PERSISTENT( receiverBuffer )
uint8_t receiverBuffer[2] = {0x00};

#pragma PERSISTENT( adc8 )
uint8_t adc8[2] = {0x00, 0x00};

#pragma PERSISTENT( adc16 )
uint16_t adc16 = {0x0000};

#pragma PERSISTENT( RT_table )
resistanceTable_t RT_table[] =
{
    {-40,   203.96},
    {-39,   192.57},
    {-38,   181.94},
    {-37,   172.01},
    {-36,   162.71},
    {-35,   154.01},
    {-34,   145.84},
    {-33,   138.17},
    {-32,   130.95},
    {-31,   124.15},
    {-30,   117.74},
    {-29,   111.70},
    {-28,   105.99},
    {-27,   100.60},
    {-26,   95.503},
    {-25,   90.691},
    {-24,   86.144},
    {-23,   81.847},
    {-22,   77.785},
    {-21,   73.947},
    {-20,   70.320},
    {-19,   66.892},
    {-18,   63.653},
    {-17,   60.591},
    {-16,   57.696},
    {-15,   54.959},
    {-14,   52.371},
    {-13,   49.922},
    {-12,   47.606},
    {-11,   45.413},
    {-10,   43.336},
    {-9,    41.369},
    {-8,    39.505},
    {-7,    37.737},
    {-6,    36.061},
    {-5,    34.470},
    {-4,    32.959},
    {-3,    31.524},
    {-2,    30.160},
    {-1,    28.864},
    {0,     27.630},
    {1,     26.457},
    {2,     25.339},
    {3,     24.275},
    {4,     23.261},
    {5,     22.295},
    {6,     21.374},
    {7,     20.496},
    {8,     19.658},
    {9,     18.859},
    {10,    18.096},
    {11,    17.368},
    {12,    16.673},
    {13,    16.009},
    {14,    15.375},
    {15,    14.769},
    {16,    14.190},
    {17,    13.637},
    {18,    13.108},
    {19,    12.602},
    {20,    12.119},
    {21,    11.657},
    {22,    11.215},
    {23,    10.792},
    {24,    10.387},
    {25,    10.000},
    {26,    9.6294},
    {27,    9.2747},
    {28,    8.9351},
    {29,    8.6099},
    {30,    8.2983},
    {31,    7.9999},
    {32,    7.7139},
    {33,    7.4398},
    {34,    7.1771},
    {35,    6.9251},
    {36,    6.6834},
    {37,    6.4516},
    {38,    6.2292},
    {39,    6.0157},
    {40,    5.8107},
    {41,    5.6138},
    {42,    5.4248},
    {43,    5.2431},
    {44,    5.0685},
    {45,    4.9007},
    {46,    4.7394},
    {47,    4.5842},
    {48,    4.4349},
    {49,    4.2912},
    {50,    4.1529},
    {51,    4.0198},
    {52,    3.8916},
    {53,    3.7682},
    {54,    3.6492},
    {55,    3.5346},
    {56,    3.4241},
    {57,    3.3176},
    {58,    3.2150},
    {59,    3.1159},
    {60,    3.0204},
    {61,    2.9282},
    {62,    2.8393},
    {63,    2.7534},
    {64,    2.6706},
    {65,    2.5906},
    {66,    2.5133},
    {67,    2.4387},
    {68,    2.3666},
    {69,    2.2970},
    {70,    2.2298},
    {71,    2.1648},
    {72,    2.1019},
    {73,    2.0412},
    {74,    1.9825},
    {75,    1.9258},
    {76,    1.8709},
    {77,    1.8179},
    {78,    1.7666},
    {79,    1.7170},
    {80,    1.6690},
    {81,    1.6225},
    {82,    1.5776},
    {83,    1.5341},
    {84,    1.4921},
    {85,    1.4513},
    {86,    1.4119},
    {87,    1.3738},
    {88,    1.3369},
    {89,    1.3011},
    {90,    1.2665},
    {91,    1.2330},
    {92,    1.2006},
    {93,    1.1691},
    {94,    1.1387},
    {95,    1.1092},
    {96,    1.0806},
    {97,    1.0529},
    {98,    1.0260},
    {99,    1.0000},
    {100,   0.97480},
    {101,   0.95035},
    {102,   0.92665},
    {103,   0.90366},
    {104,   0.88137},
    {105,   0.85974},
    {106,   0.83876},
    {107,   0.81841},
    {108,   0.79866},
    {109,   0.77949},
    {110,   0.76088},
    {111,   0.74281},
    {112,   0.72527},
    {113,   0.70824},
    {114,   0.69169},
    {115,   0.67561},
    {116,   0.66000},
    {117,   0.64482},
    {118,   0.63006},
    {119,   0.61572},
    {120,   0.60178},
    {121,   0.58822},
    {122,   0.57503},
    {123,   0.56219},
    {124,   0.54971},
    {125,   0.53756},
};

//*****************************************************************************
// See adc.h for details of how to use this function.
//*****************************************************************************
int getAllAdcData(void)
{
    //I2C_Master_WriteReg(ADC128_0_ADDR, CONFIG_REG, startADC, sizeof(startADC));
    //wait_ms(500);   // This delay ensures that the ADC128 will perform all ADC conversions

    //adc128Read(CN1_CN3_BCR_VSNS, adcValue); //  @ channel#0 .:. BCR_VSNS        :: 0x4210 ==  16912 mV
    //adc128Read(CN1_CN3_BCR_ISNS, adcValue); //  @ channel#1 .:. BCR_ISNS        :: 0x02F0 ==  46 mA
    //adc128Read(CN4_VBUS_VSNS, adcValue);    //  @ channel#2 .:. VBUS_VSNS       :: 0x4232 ==  16946 mV
    //adc128Read(CN4_VBUS_ISNS, adcValue);    //  @ channel#3 .:. VBUS_ISNS       :: 0x02F0 ==  65 mA
    //adc128Read(MCU_VSNS, adcValue);         //  @ channel#4 .:. MCU_VSNS        :: 0x0CEF ==  3311 mV
    //adc128Read(MCU_ISNS, adcValue);         //  @ channel#5 .:. MCU_ISNS        :: 0x02F0 ==  63 mA
    //adc128Read(VREF_ADC128_VSNS, adcValue); //  @ channel#6 .:. VREF_ADC128     :: 0x0604 ==  0 C
    adc128Read(PCBA_TEMP, adcValue);        //  @ channel#7 .:. PCBA Temp       :: 0x05E0 temp

    //I2C_Master_WriteReg(ADC128_0_ADDR, CONFIG_REG, endADC, sizeof(endADC));
    //wait_ms(500);
    adc12_read_all();
    //adc12Read(VREF_2V5_VSNS, adcValue);     //  @ channelA2 .:. VREF_2V5        :: 0x09C2 ==  2498 mV
//    adc12Read(SPX_VSNS, adcValue);          //  @ channelA3 .:. SPX_VSNS        :: 0x059C ==  1436 mV
//    adc12Read(SPX_MPPT_VSNS, adcValue);     //  @ channelA4 .:. SPX_MPPT_VSNS   :: 0x0059 ==  89 mV
//    //adc12Read(SPX_BCR_VSNS, adcValue);      //  @ channelA5 .:. SPX_BCR_VSNS    :: 0x01C5 ==  453 mV
//    adc12Read(SPX_ISNS, adcValue);          //  @ channelA6 .:. SPX_ISNS        :: 0x0002 ==  2 mA
//    //adc12Read(SPX_MPPT_ISNS, adcValue);     //  @ channelA7 .:. SPX_MPPT_ISNS   :: 0x0000 ==  0 mA
//    adc12Read(SPY_VSNS, adcValue);          //  @ channelA8 .:. SPY_VSNS        :: 0x2F6D ==  12141 mV
//    adc12Read(SPY_MPPT_VSNS, adcValue);     //  @ channelA9 .:. SPY_MPPT_VSNS   :: 0x4452 ==  17490 mV
//    //adc12Read(SPY_BCR_VSNS, adcValue);      //  @ channelA10.:. SPY_BCR_VSNS    :: 0x4496 ==  17558 mV
//    adc12Read(SPY_ISNS, adcValue);          //  @ channelA11.:. SPY_ISNS        :: 0x0037 ==  55 mA
//    //adc12Read(SPY_MPPT_ISNS, adcValue);     //  @ channelA12.:. SPY_MPPT_ISNS   :: 0x0002 ==  2 mA
//    adc12Read(SPZ_VSNS, adcValue);          //  @ channelA13.:. SPZ_VSNS        :: 0x05B8 ==  1464 mV
//    adc12Read(SPZ_MPPT_VSNS, adcValue);     //  @ channelA14.:. SPZ_MPPT_VSNS   :: 0x0037 ==  55 mV
//    //adc12Read(SPZ_BCR_VSNS, adcValue);      //  @ channelA15.:. SPZ_BCR_VSNS    :: 0x019C ==  412 mV
//    adc12Read(SPZ_ISNS, adcValue);          //  @ channelA16.:. SPZ_ISNS        :: 0x0002 ==  2 mA
//    //adc12Read(SPZ_MPPT_ISNS, adcValue);     //  @ channelA17.:. SPZ_MPPT_ISNS   :: 0x0000 ==  0 mA

    return 0;
}

//*****************************************************************************
// See adc.h for details of how to use this function.
//*****************************************************************************
void adc12Read
(
    uint8_t adc12Channel,
    uint8_t *vol
)
{
    uint8_t adc8[2] = {0x00, 0x00};
    uint16_t adc16 = {0x0000};

//    ADC12CTL0 &= ~ADC12SC;
    ADC12CTL0 &= ~ADC12ENC;
    ADC12CTL1 |= ADC12CONSEQ_1;
    ADC12CTL0 |= ADC12SC | ADC12ENC;

//    while(!(ADC12BUSY));
    while (ADC12CTL1 & ADC12BUSY);

    switch(adc12Channel)
    {
        case VREF_2V5_VSNS:     // ADC12 CH2  :: Gain 1
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM2, adc8), VREF_2V5, ADC12_RESOLUTION);
            int16ToInt8(adc16, adc8);
            break;
        case SPX_VSNS:          // ADC12 CH3  :: SPX * Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM3, adc8), VREF_17V, ADC12_RESOLUTION);
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.spx_voltage_Msb = adc8[0];
            analogHkDataPckt.spx_voltage_Lsb = adc8[1];
            break;
        case SPX_MPPT_VSNS:     // ADC12 CH4  :: SPX_MPPT * Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM4, adc8), VREF_17V, ADC12_RESOLUTION);
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.mpptx_voltage_Msb = adc8[0];
            analogHkDataPckt.mpptx_voltage_Lsb = adc8[1];
            break;
        case SPX_BCR_VSNS:      // ADC12 CH5  :: SPX_BCR * Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM5, adc8), VREF_17V, ADC12_RESOLUTION);
            int16ToInt8(adc16, adc8);
            break;
        case SPX_ISNS:          // ADC12 CH6  :: Gain 0.01*I*50
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM6, adc8),
                                     VREF_CUR,
                                     ADC12_RESOLUTION,
                                     MAX4137_GAIN,
                                     MAX4137_DIV,
                                     MAX4137_ISNS_OFFSET);
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.spx_current_Msb = adc8[0];
            analogHkDataPckt.spx_current_Lsb = adc8[1];
            break;
        case SPX_MPPT_ISNS:     // ADC12 CH7  :: Gain 0.01*I*20
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM7, adc8),
                                     VREF_CUR,
                                     ADC12_RESOLUTION,
                                     MAX4137_GAIN,
                                     MAX4137_DIV,
                                     MAX4137_ISNS_OFFSET);
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.mpptx_current_Msb = adc8[0];
            analogHkDataPckt.mpptx_current_Lsb = adc8[1];
            break;
        case SPY_VSNS:          // ADC12 CH8  :: SPY * Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM8, adc8), VREF_17V, ADC12_RESOLUTION);
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.spy_voltage_Msb = adc8[0];
            analogHkDataPckt.spy_voltage_Lsb = adc8[1];
            break;
        case SPY_MPPT_VSNS:     // ADC12 CH9  :: SPY_MPPT * Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM9, adc8), VREF_17V, ADC12_RESOLUTION);
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.mppty_voltage_Msb = adc8[0];
            analogHkDataPckt.mppty_voltage_Lsb = adc8[1];
            break;
        case SPY_BCR_VSNS:      // ADC12 CH10  :: SPY_BCR * Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM10, adc8), VREF_17V, ADC12_RESOLUTION);
            int16ToInt8(adc16, adc8);
            break;
        case SPY_ISNS:          // ADC12 CH11  :: Gain 0.01*I*50
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM11, adc8),
                                     VREF_CUR,
                                     ADC12_RESOLUTION,
                                     MAX4137_GAIN,
                                     MAX4137_DIV,
                                     MAX4137_ISNS_OFFSET);
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.spy_current_Msb = adc8[0];
            analogHkDataPckt.spy_current_Lsb = adc8[1];
            break;
        case SPY_MPPT_ISNS:     // ADC12 CH12  :: Gain 0.01*I*20
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM12, adc8),
                                     VREF_CUR,
                                     ADC12_RESOLUTION,
                                     MAX4137_GAIN,
                                     MAX4137_DIV,
                                     MAX4137_ISNS_OFFSET);
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.mppty_current_Msb = adc8[0];
            analogHkDataPckt.mppty_current_Lsb = adc8[1];
            break;
        case SPZ_VSNS:          // ADC12 CH13  :: SPZ * Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM13, adc8), VREF_17V, ADC12_RESOLUTION);
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.spz_voltage_Msb = adc8[0];
            analogHkDataPckt.spz_voltage_Lsb = adc8[1];
            break;
        case SPZ_MPPT_VSNS:     // ADC12 CH14  :: SPZ_MPPT * Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM14, adc8), VREF_17V, ADC12_RESOLUTION);
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.mpptz_voltage_Msb = adc8[0];
            analogHkDataPckt.mpptz_voltage_Lsb = adc8[1];
            break;
        case SPZ_BCR_VSNS:      // ADC12 CH15  :: SPZ_BCR * Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM15, adc8), VREF_17V, ADC12_RESOLUTION);
            int16ToInt8(adc16, adc8);
            break;
        case SPZ_ISNS:          // ADC12 CH16  :: Gain 0.01*I*50
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM16, adc8),
                                     VREF_CUR,
                                     ADC12_RESOLUTION,
                                     MAX4137_GAIN,
                                     MAX4137_DIV,
                                     MAX4137_ISNS_OFFSET);
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.spz_current_Msb = adc8[0];
            analogHkDataPckt.spz_current_Lsb = adc8[1];
            break;
        case SPZ_MPPT_ISNS:     // ADC12 CH17  :: Gain 0.01*I*20
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM17, adc8),
                                     VREF_CUR,
                                     ADC12_RESOLUTION,
                                     MAX4137_GAIN,
                                     MAX4137_DIV,
                                     MAX4137_ISNS_OFFSET);
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.mpptz_current_Msb = adc8[0];
            analogHkDataPckt.mpptz_current_Lsb = adc8[1];
            break;
        default:
            break;
    }

    ADC12CTL0 &= ~ADC12ENC;

    vol[0] = adc8[0];
    vol[1] = adc8[1];
}

void adc12_read_all(void)
{
    // Enable sequence-of-channels
    ADC12CTL0 &= ~ADC12ENC;             // Disable ADC module
    ADC12CTL1 |= ADC12CONSEQ_1;         // Sequence-of-channels
    ADC12CTL0 |= ADC12ENC | ADC12SC;    // Start conversion

    // Wait for complete
    while (ADC12CTL1 & ADC12BUSY);

    uint8_t adc8[2];
    uint16_t adc16;

    // CH3 - SPX_VSNS
    adc16 = ((uint32_t) ADC12MEM3 * VREF_17V) >> ADC12_RESOLUTION;
    analogHkDataPckt.spx_voltage_Msb = (uint8_t)(adc16 >> 8);
    analogHkDataPckt.spx_voltage_Lsb = (uint8_t)(adc16 & 0x00FF);

    // CH4 - SPX_MPPT_VSNS
    adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM4, adc8), VREF_17V, ADC12_RESOLUTION);
    analogHkDataPckt.mpptx_voltage_Msb = (uint8_t)(adc16 >> 8);
    analogHkDataPckt.mpptx_voltage_Lsb = (uint8_t)(adc16 & 0x00FF);

    // CH6 - SPX_ISNS
    adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM6, adc8),
                             VREF_CUR, ADC12_RESOLUTION,
                             MAX4137_GAIN, MAX4137_DIV, MAX4137_ISNS_OFFSET);
    analogHkDataPckt.spx_current_Msb = (uint8_t)(adc16 >> 8);
    analogHkDataPckt.spx_current_Lsb = (uint8_t)(adc16 & 0x00FF);

    // CH8 - SPY_VSNS
    adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM8, adc8), VREF_17V, ADC12_RESOLUTION);
    analogHkDataPckt.spy_voltage_Msb = (uint8_t)(adc16 >> 8);
    analogHkDataPckt.spy_voltage_Lsb = (uint8_t)(adc16 & 0x00FF);

    // CH9 - SPY_MPPT_VSNS
    adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM9, adc8), VREF_17V, ADC12_RESOLUTION);
    analogHkDataPckt.mppty_voltage_Msb = (uint8_t)(adc16 >> 8);
    analogHkDataPckt.mppty_voltage_Lsb = (uint8_t)(adc16 & 0x00FF);

    // CH11 - SPY_ISNS
    adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM11, adc8),
                             VREF_CUR, ADC12_RESOLUTION,
                             MAX4137_GAIN, MAX4137_DIV, MAX4137_ISNS_OFFSET);
    analogHkDataPckt.spy_current_Msb = (uint8_t)(adc16 >> 8);
    analogHkDataPckt.spy_current_Lsb = (uint8_t)(adc16 & 0x00FF);

    // CH13 - SPZ_VSNS
    adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM13, adc8), VREF_17V, ADC12_RESOLUTION);
    analogHkDataPckt.spz_voltage_Msb = (uint8_t)(adc16 >> 8);
    analogHkDataPckt.spz_voltage_Lsb = (uint8_t)(adc16 & 0x00FF);

    // CH14 - SPZ_MPPT_VSNS
    adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM14, adc8), VREF_17V, ADC12_RESOLUTION);
    analogHkDataPckt.mpptz_voltage_Msb = (uint8_t)(adc16 >> 8);
    analogHkDataPckt.mpptz_voltage_Lsb = (uint8_t)(adc16 & 0x00FF);

    // CH16 - SPZ_ISNS
    adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM16, adc8),
                             VREF_CUR, ADC12_RESOLUTION,
                             MAX4137_GAIN, MAX4137_DIV, MAX4137_ISNS_OFFSET);
    analogHkDataPckt.spz_current_Msb = (uint8_t)(adc16 >> 8);
    analogHkDataPckt.spz_current_Lsb = (uint8_t)(adc16 & 0x00FF);

    // CH7, CH10, CH12, CH15, CH17 are not implemented currently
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
            // vTaskDelay(10);
            I2C_Master_ReadReg(ADC_B0_I2C, ADC128_0_ADDR, transmitterBuffer, 4);
            CopyArray(ReceiveBuf, receiverBuffer, sizeof(receiverBuffer));
            //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, receiverBuffer[0]);
            //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, receiverBuffer[1]);
            if (adc128Channel == adc128_channel0) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_17V, ADC128_RESOLUTION);
                //uartTransmitData(CN48_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel1) {
                adc16 = adcToMiliAmperes(receiverBuffer,
                                         VREF_CUR,
                                         ADC128_RESOLUTION,
                                         MAX4137_GAIN,
                                         MAX4137_DIV,
                                         MAX4137_ISNS_OFFSET);
                //uartTransmitData(CN48_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel2) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_17V, ADC128_RESOLUTION);
                //uartTransmitData(CN48_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel3) {
                adc16 = adcToMiliAmperes(receiverBuffer,
                                         VREF_CUR,
                                         ADC128_RESOLUTION,
                                         MAX4137_GAIN,
                                         MAX4137_DIV,
                                         MAX4137_ISNS_OFFSET);
                //uartTransmitData(CN48_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel4) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_3V3, ADC128_RESOLUTION);
                //uartTransmitData(CN48_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel5) {
                adc16 = adcToMiliAmperes(receiverBuffer,
                                         VREF_CUR,
                                         ADC128_RESOLUTION,
                                         MAX4137_GAIN,
                                         MAX4137_DIV,
                                         MAX4137_ISNS_OFFSET);
                //uartTransmitData(CN48_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel6) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_2V56, ADC128_RESOLUTION);
                //uartTransmitData(CN48_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel7) {
                // Make sure that the working mode of ADC128D818 is MODE 1 (Unit: dK = deci-Kelvin)
                adc16 = adcToMiliVolts_12bits_RT(receiverBuffer, SYS_3V3, ADC128_RESOLUTION, RESISTOR_10_NK);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.pcu_pcba_temp_Msb = adc8[0];
                analogHkDataPckt.pcu_pcba_temp_Lsb = adc8[1];
            }
            //I2C_Master_WriteReg(ADC128_0_ADDR, CONFIG_REG, endADC, sizeof(endADC));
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
uint16_t adcToMiliAmperes
(
    uint8_t* adcData,
    uint16_t vref,
    uint8_t adcResolution,
    uint16_t gain,
    uint16_t div,
    uint16_t offset
)
{
    uint16_t value1 = (adcData[1]) | (adcData[0] << 8);

    uint16_t value2 = ((uint32_t)value1*vref) >> adcResolution;

    if (value2 < offset) {
        value2 = 0;
    } else {
        value2 = (gain*(value2 - offset))/div;
    }

    return value2;
}


//*****************************************************************************
// See adc.h for details of how to use this function.
//*****************************************************************************
uint16_t findClosestTemperature(float rtResistance)
{
    // Find the nearest region of the given resistance
    int lowerIndex = -1, upperIndex = -1;
    int i = 0;
    for (i = 0; i < ((sizeof(RT_table) / sizeof(RT_table[0])) - 1); i++) {
        if (RT_table[i].resistance >= rtResistance && RT_table[i + 1].resistance <= rtResistance) {
            lowerIndex = i;
            upperIndex = i + 1;
            break;
        }
    }

    // TODO: Condition of out of table range

    // Get the temperature by interpolating the RT table (Unit: degree)
    float R1 = RT_table[lowerIndex].resistance;
    float R2 = RT_table[upperIndex].resistance;
    int8_t T1 = RT_table[lowerIndex].Temp;
    int8_t T2 = RT_table[upperIndex].Temp;
    float interpolatedTemp = T1 + (rtResistance - R1) * (T2 - T1) / (R2 - R1);

    // Convert the unit from Celsius to deci-Kelvin
    interpolatedTemp = (interpolatedTemp + 273.15) * 10;
    uint16_t dK = (uint16_t)interpolatedTemp;

    return dK;
}

//*****************************************************************************
// See adc.h for details of how to use this function.
//*****************************************************************************
uint16_t adcToMiliVolts_12bits_RT
(
    uint8_t* adcData,
    uint16_t vref,
    uint8_t adcResolution,
    uint32_t rh
)
{
    uint16_t value12bits = 0;
    uint16_t value16bits = (adcData[1]) | (adcData[0] << 8);

    value12bits = value16bits >> 4;

    float vadc=0.0, rt=0.0;

    // Voltage read from ADC
    // Vacd = (float)value12bits * (2560.0/4095.0); // Original arithmetics
    value12bits = (value12bits >> 3) * 5; // Approximate to 2560/4096 = 5 / (2^3)
    vadc = (float)value12bits;

    // Resistance (k ohm)
    rt = rh * vadc / (vref - vadc);

    uint16_t closestTemp = findClosestTemperature(rt);

    return closestTemp;
}
