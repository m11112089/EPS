/**
 * ************************************************************************
 * 
 * @file adc.c
 * @brief This file contains the implementation of adc measurements.
 * @details For the use of functions, please also see adc.h.
 * @author bensh / Wayne Lee
 * @date 2024-08-16 (Created: 2023-10-11)
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


// List of Includes
#include "source/adc.h"


// List of Variables
#pragma PERSISTENT( adcValue )
uint8_t adcValue[2] = {0x00, 0x00};

#pragma PERSISTENT( receiverBuffer )
uint8_t receiverBuffer[2] = {0x00};

#pragma PERSISTENT( adc8 )
uint8_t adc8[2] = {0x00, 0x00};

#pragma PERSISTENT( adc16 )
uint16_t adc16 = {0x0000};

/** Table of the typedef struct resistanceTable_t */
#pragma PERSISTENT( RT_table )
resistanceTable_t RT_table[] = {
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

#pragma PERSISTENT( TPS26602_10K )
currentAmplifier TPS26602_10K = {
  .gain2toExp = 1340, //gain = 1.30899864,
  ._2exponential = 10,
  .offset = -5,
  .failureThreshold = 28
};



// #pragma PERSISTENT( TPS26602_22K )
// currentAmplifier TPS22602_22K = {
//   .gain2toExp = 605,         // gain = 0.59067516,
//   ._2exponential = 10,
//   .offset = -5,
//   .failureThreshold = 52
// };


#pragma PERSISTENT( TPS26602_4K7 )
currentAmplifier TPS26602_4K7 = {
  .gain2toExp = 2747,           //gain = 2.6826
  ._2exponential = 10,
  .offset = 0,
  .failureThreshold = 52
};



#pragma PERSISTENT( MAX4173_10m )
currentAmplifier MAX4173_10m = {
  .gain2toExp = 1977, //gain = 1.93050408,
  ._2exponential = 10,
  .offset = -243, //-213,
  .failureThreshold = 119
};

// List of Functions
int getAllAdcData(void)
{
    //uint8_t adcValue[2];
    //I2C_Master_WriteReg(ADC128_0_ADDR, CONFIG_REG, startADC, sizeof(startADC));
    //adc128Read(CN22_VSYS_VSNS, adcValue);    //  @ channel#0 .:. Vsys Voltage             :: 0x2F7E == 12158 mV
    //adc128Read(CONV_12V_VSNS, adcValue);    //  @ channel#1 .:. 12V Converter Voltage    :: 0x1917 == 6423 mV
    //adc128Read(CONV_5V_VSNS, adcValue);    //  @ channel#2 .:. 5V Converter Voltage     :: 0x13C5 == 5061 mV
    //adc128Read(CONV_3V3_VSNS, adcValue);    //  @ channel#3 .:. 3V3 Converter Voltage    :: 0x3301 == 3301 mV
    //adc128Read(CONV_12V_ISNS, adcValue);    //  @ channel#4 .:. 12V Converter Current    :: 0x0226 == 550 mA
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
    adc128Read(CN38_5V_SW4_VSNS, adcValue);    //  @ channel#3 .:. 5V Switchable1 Voltage   :: 0x13C1 == 5057 mV
    adc128Read(CN30_3V3_SW1_VSNS, adcValue);    //  @ channel#4 .:. 3V3 Switchable1 Voltage  :: 0x0CE9 == 3305 mV
    adc128Read(CN30_3V3_SW2_VSNS, adcValue);    //  @ channel#5 .:. 3V3 Switchable1 Voltage  :: 0x0CE1 == 3297 mV
    adc128Read(CN30_3V3_SW3_VSNS, adcValue);    //  @ channel#6 .:. 3V3 Switchable1 Voltage  :: 0x0CE9 == 3305 mV
    adc128Read(CN37_3V3_SW4_VSNS, adcValue);    //  @ channel#7 .:. 3V3 Switchable1 Voltage  :: 0x0CE5 == 3301 mV
    //I2C_Master_WriteReg(ADC128_2_ADDR, CONFIG_REG, endADC, sizeof(endADC));

    adc12ReadAll();

//    //adc12Read(VREF_2V5_VSNS, adcValue);
//    adc12Read(CN22_VSYS_ISNS, adcValue);
//    adc12Read(CN26_VBAT_ISNS, adcValue);
//    adc12Read(CN31_VBAT_ISNS, adcValue);
//    //adc12Read(CONV_5V_ISNS, adcValue);
//    adc12Read(CN36_5V_ALW1_ISNS, adcValue);
//    adc12Read(CN31_5V_ALW2_ISNS, adcValue);
//    adc12Read(CN30_5V_SW1_ISNS, adcValue);
//    adc12Read(CN30_5V_SW2_ISNS, adcValue);
//
//    adc12Read(CN30_5V_SW3_ISNS, adcValue);
//    adc12Read(CN38_5V_SW4_ISNS, adcValue);
//    //adc12Read(CONV_3V3_ISNS, adcValue);
//    adc12Read(CN39_3V3_ALW1_ISNS, adcValue);
//    adc12Read(CN31_3V3_ALW2_ISNS, adcValue);
//    adc12Read(CN30_3V3_SW1_ISNS, adcValue);
//    adc12Read(CN30_3V3_SW2_ISNS, adcValue);
//    adc12Read(CN30_3V3_SW3_ISNS, adcValue);
//    adc12Read(CN37_3V3_SW4_ISNS, adcValue);
    return 0;
}

void adc12ReadAll(void)
{
    // start a sequence-of-channels conversion
    ADC12CTL0 &= ~ADC12ENC;
    ADC12CTL1 |= ADC12CONSEQ_1;
    ADC12CTL0 |= ADC12SC | ADC12ENC;
    while (ADC12CTL1 & ADC12BUSY); // wait for completion

    uint8_t adc8[2];
    uint16_t adc16;

    // CH4 :: CN26 VBAT ISNS
    adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM4, adc8), VREF_2V5, ADC12_RESOLUTION, TPS26602_4K7);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.CN26ALW1_VBAT_current_Msb = adc8[0];
    analogHkDataPckt.CN26ALW1_VBAT_current_Lsb = adc8[1];

    // CH5 :: CN31 VBAT ISNS
    adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM5, adc8), VREF_2V5, ADC12_RESOLUTION, TPS26602_4K7);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.CN31ALW2_VBAT_current_Msb = adc8[0];
    analogHkDataPckt.CN31ALW2_VBAT_current_Lsb = adc8[1];

    // CH7 :: CN36 5V ALW1
    adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM7, adc8), VREF_2V5, ADC12_RESOLUTION, MAX4173_10m);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.CN36ALW1_5V_current_Msb = adc8[0];
    analogHkDataPckt.CN36ALW1_5V_current_Lsb = adc8[1];

    // CH8 :: CN31 5V ALW2
    adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM8, adc8), VREF_2V5, ADC12_RESOLUTION, TPS26602_10K);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.CN31ALW2_5V_current_Msb = adc8[0];
    analogHkDataPckt.CN31ALW2_5V_current_Lsb = adc8[1];

    // CH9 :: CN30 SW1 5V
    // adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM9, adc8), VREF_2V5, ADC12_RESOLUTION, MAX4173_10m);
    // int16ToInt8(adc16, adc8);

    // CH10 :: CN39 ALW1 3V3
    adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM10, adc8), VREF_2V5, ADC12_RESOLUTION, MAX4173_10m);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.CN39ALW1_3V3_current_Msb = adc8[0];
    analogHkDataPckt.CN39ALW1_3V3_current_Lsb = adc8[1];

    // CH11 :: CN31 ALW2 3V3
    adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM11, adc8), VREF_2V5, ADC12_RESOLUTION, MAX4173_10m);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.CN31ALW2_3V3_current_Msb = adc8[0];
    analogHkDataPckt.CN31ALW2_3V3_current_Lsb = adc8[1];

    // CH12 :: CN30 SW1 3V3
    adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM12, adc8), VREF_2V5, ADC12_RESOLUTION, MAX4173_10m);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.CN30SW1_3V3_current_Msb = adc8[0];
    analogHkDataPckt.CN30SW1_3V3_current_Lsb = adc8[1];

    // CH13 :: CN30 SW2 3V3
    adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM13, adc8), VREF_2V5, ADC12_RESOLUTION, MAX4173_10m);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.CN30SW2_3V3_current_Msb = adc8[0];
    analogHkDataPckt.CN30SW2_3V3_current_Lsb = adc8[1];

    // CH14 :: CN30 SW3 3V3
    adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM14, adc8), VREF_2V5, ADC12_RESOLUTION, MAX4173_10m);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.CN30SW3_3V3_current_Msb = adc8[0];
    analogHkDataPckt.CN30SW3_3V3_current_Lsb = adc8[1];

    // CH15 :: CN37 SW4 3V3
    adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM15, adc8), VREF_2V5, ADC12_RESOLUTION, MAX4173_10m);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.CN37SW4_3V3_current_Msb = adc8[0];
    analogHkDataPckt.CN37SW4_3V3_current_Lsb = adc8[1];

    // CH16 :: CN30 SW1 5V
    adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM16, adc8), VREF_2V5, ADC12_RESOLUTION, TPS26602_10K);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.CN30SW1_5V_current_Msb = adc8[0];
    analogHkDataPckt.CN30SW1_5V_current_Lsb = adc8[1];

    // CH17 :: CN30 SW2 5V
    adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM17, adc8), VREF_2V5, ADC12_RESOLUTION, TPS26602_10K);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.CN30SW2_5V_current_Msb = adc8[0];
    analogHkDataPckt.CN30SW2_5V_current_Lsb = adc8[1];

    // CH18 :: CN30 SW3 5V
    adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM18, adc8), VREF_2V5, ADC12_RESOLUTION, TPS26602_10K);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.CN30SW3_5V_current_Msb = adc8[0];
    analogHkDataPckt.CN30SW3_5V_current_Lsb = adc8[1];

    // CH19 :: CN38 SW4 5V
    adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM19, adc8), VREF_2V5, ADC12_RESOLUTION, TPS26602_10K);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.CN38SW4_5V_current_Msb = adc8[0];
    analogHkDataPckt.CN38SW4_5V_current_Lsb = adc8[1];

    // Clear ENC
    ADC12CTL0 &= ~ADC12ENC;
}

uint8_t* adc12Read(
    adcMeasurements_t adc12Channel,
    uint8_t *vol
)
{
    //uint8_t adc8[2] = {0x00, 0x00};
    //uint16_t adc16 = {0x0000};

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
            //uartTransmitData(CN59_A3_uart, int16ToInt8(ADC12MEM3, adc8), sizeof(adc8));
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM3, adc8),
                                     VREF_2V5,
                                     ADC12_RESOLUTION,
                                     MAX4173_10m);
            // uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case CN26_VBAT_ISNS:  // ADC12 CH4 :: Gain 0.01*I*80
            //uartTransmitData(CN59_A3_uart, int16ToInt8(ADC12MEM4, adc8), sizeof(adc8));
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM4, adc8),
                                     VREF_2V5,
                                     ADC12_RESOLUTION,
                                     TPS26602_4K7);
            // uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN26ALW1_VBAT_current_Msb = adc8[0];
            analogHkDataPckt.CN26ALW1_VBAT_current_Lsb = adc8[1];
            break;
        case CN31_VBAT_ISNS:  // ADC12 CH5  :: Gain 0.01*I*80
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM5, adc8),
                                     VREF_2V5,
                                     ADC12_RESOLUTION,
                                     TPS26602_4K7);
            // uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN31ALW2_VBAT_current_Msb = adc8[0];
            analogHkDataPckt.CN31ALW2_VBAT_current_Lsb = adc8[1];
            break;
        case CONV_5V_ISNS:  // ADC12 CH6  :: Gain 0.01*I*80
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM6, adc8),
                                     VREF_2V5,
                                     ADC12_RESOLUTION,
                                     MAX4173_10m);
            // uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case CN36_5V_ALW1_ISNS:  // ADC12 CH7  :: Gain 0.01*I*80
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM7, adc8),
                                     VREF_2V5,
                                     ADC12_RESOLUTION,
                                     MAX4173_10m);
            // uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN36ALW1_5V_current_Msb = adc8[0];
            analogHkDataPckt.CN36ALW1_5V_current_Lsb = adc8[1];
            break;
        case CN31_5V_ALW2_ISNS:  // ADC12 CH8  :: Gain 0.01*I*80
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM8, adc8),
                                     VREF_2V5,
                                     ADC12_RESOLUTION,
                                     TPS26602_10K);
            // uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN31ALW2_5V_current_Msb = adc8[0];
            analogHkDataPckt.CN31ALW2_5V_current_Lsb = adc8[1];
            break;
        case CN30_5V_SW1_ISNS:  // ADC12 CH9  :: Gain 0.01*I*80
            //uartTransmitData(CN59_A3_uart, int16ToInt8(ADC12MEM16, adc8), sizeof(adc8));
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM16, adc8),
                                     VREF_2V5,
                                     ADC12_RESOLUTION,
                                     TPS26602_10K);
            // uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN30SW1_5V_current_Msb = adc8[0];
            analogHkDataPckt.CN30SW1_5V_current_Lsb = adc8[1];
            break;
        case CN30_5V_SW2_ISNS:  // ADC12 CH10  :: Gain 0.01*I*80
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM17, adc8),
                                     VREF_2V5,
                                     ADC12_RESOLUTION,
                                     TPS26602_10K);
            // uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN30SW2_5V_current_Msb = adc8[0];
            analogHkDataPckt.CN30SW2_5V_current_Lsb = adc8[1];
            break;
        case CN30_5V_SW3_ISNS:  // ADC12 CH11  :: Gain 0.01*I*80
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM18, adc8),
                                     VREF_2V5,
                                     ADC12_RESOLUTION,
                                     TPS26602_10K);
            // uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN30SW3_5V_current_Msb = adc8[0];
            analogHkDataPckt.CN30SW3_5V_current_Lsb = adc8[1];
            break;
        case CN38_5V_SW4_ISNS:  // ADC12 CH12  :: Gain 0.01*I*80
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM19, adc8),
                                     VREF_2V5,
                                     ADC12_RESOLUTION,
                                     TPS26602_10K);
            // uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN38SW4_5V_current_Msb = adc8[0];
            analogHkDataPckt.CN38SW4_5V_current_Lsb = adc8[1];
            break;
        case CONV_3V3_ISNS:  // ADC12 CH13  :: Gain 0.01*I*80
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM9, adc8),
                                     VREF_2V5,
                                     ADC12_RESOLUTION,
                                     MAX4173_10m);
            // uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            break;
        case CN39_3V3_ALW1_ISNS:  // ADC12 CH14  :: Gain 0.01*I*80
            //uartTransmitData(CN59_A3_uart, int16ToInt8(ADC12MEM10, adc8), sizeof(adc8));
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM10, adc8),
                                     VREF_2V5,
                                     ADC12_RESOLUTION,
                                     MAX4173_10m);
            // uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN39ALW1_3V3_current_Msb = adc8[0];
            analogHkDataPckt.CN39ALW1_3V3_current_Lsb = adc8[1];
            break;
        case CN31_3V3_ALW2_ISNS:  // ADC12 CH15  :: Gain 0.01*I*80
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM11, adc8),
                                     VREF_2V5,
                                     ADC12_RESOLUTION,
                                     MAX4173_10m);
            // uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN31ALW2_3V3_current_Msb = adc8[0];
            analogHkDataPckt.CN31ALW2_3V3_current_Lsb = adc8[1];
            break;
        case CN30_3V3_SW1_ISNS:  // ADC12 CH16  :: Gain 0.01*I*80
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM12, adc8),
                                     VREF_2V5,
                                     ADC12_RESOLUTION,
                                     MAX4173_10m);
            // uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN30SW1_3V3_current_Msb = adc8[0];
            analogHkDataPckt.CN30SW1_3V3_current_Lsb = adc8[1];
            break;
        case CN30_3V3_SW2_ISNS:  // ADC12 CH17  :: Gain 0.01*I*80
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM13, adc8),
                                     VREF_2V5,
                                     ADC12_RESOLUTION,
                                     MAX4173_10m);
            // uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN30SW2_3V3_current_Msb = adc8[0];
            analogHkDataPckt.CN30SW2_3V3_current_Lsb = adc8[1];
            break;
        case CN30_3V3_SW3_ISNS:  // ADC12 CH18  :: Gain 0.01*I*80
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM14, adc8),
                                     VREF_2V5,
                                     ADC12_RESOLUTION,
                                     MAX4173_10m);
            // uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.CN30SW3_3V3_current_Msb = adc8[0];
            analogHkDataPckt.CN30SW3_3V3_current_Lsb = adc8[1];
            break;
        case CN37_3V3_SW4_ISNS:  // ADC12 CH19  :: Gain 0.01*I*80
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM15, adc8),
                                     VREF_2V5,
                                     ADC12_RESOLUTION,
                                     MAX4173_10m);
            // uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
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

uint8_t* adc128Read(
    adcMeasurements_t adcChannel,
    uint8_t *vol
)
{
    static uint8_t transmitterBuffer;
    //static uint8_t receiverBuffer[2] = {0x00};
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
        case CN38_5V_SW4_VSNS:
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
        case CN37_3V3_SW4_VSNS:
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
            I2C_Master_ReadReg(ADC_B0_I2C, ADC128_0_ADDR, transmitterBuffer, 2);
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
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel5) {
                //uartTransmitData(CN59_A3_uart, receiverBuffer, 2);
                adc16 = adcToMiliAmperes(receiverBuffer,
                                         VREF_CUR,
                                         ADC128_RESOLUTION,
                                         TPS26602_10K);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN33SW1_12V_current_Msb = adc8[0];
                analogHkDataPckt.CN33SW1_12V_current_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel6) {
                // uartTransmitData(CN59_A3_uart, receiverBuffer, 2);
                adc16 = adcToMiliAmperes(receiverBuffer,
                                         VREF_CUR,
                                         ADC128_RESOLUTION,
                                         TPS26602_10K);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN35SW2_12V_current_Msb = adc8[0];
                analogHkDataPckt.CN35SW2_12V_current_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel7) {
                //adc16 = adcToMiliVolts(receiverBuffer, VREF_5V, ADC128_RESOLUTION);
                adc16 = adcToMiliVolts_12bits_RT(receiverBuffer, SYS_3V3, ADC128_RESOLUTION, RESISTOR_10_NK);//
//                adc16 += 273;
//                int16ToInt8(adc16*10, adc8);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.pduPcbTemp_Msb = adc8[0];
                analogHkDataPckt.pduPcbTemp_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            }
            //I2C_Master_WriteReg(ADC128_0_ADDR, CONFIG_REG, endADC, sizeof(endADC));
            break;
        case adc128_1:
            //I2C_Master_WriteReg(ADC128_1_ADDR, CONFIG_REG, startADC, sizeof(startADC));
            I2C_Master_ReadReg(ADC_B0_I2C, ADC128_1_ADDR, transmitterBuffer, 4);
            CopyArray(ReceiveBuf, receiverBuffer, sizeof(receiverBuffer));

            if (adc128Channel == adc128_channel0) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_BAT, ADC128_RESOLUTION);
                int16ToInt8(adc16, adc8);
                analogHkDataPckt.CN26ALW1_VBAT_voltage_Msb = adc8[0];
                analogHkDataPckt.CN26ALW1_VBAT_voltage_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            } else if (adc128Channel == adc128_channel1) {
                adc16 = adcToMiliVolts(receiverBuffer, VREF_BAT , ADC128_RESOLUTION);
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
                analogHkDataPckt.CN31ALW2_5V_voltage_Msb = adc8[0];
                analogHkDataPckt.CN31ALW2_5V_voltage_Lsb = adc8[1];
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
                analogHkDataPckt.CN31ALW2_3V3_voltage_Msb = adc8[0];
                analogHkDataPckt.CN31ALW2_3V3_voltage_Lsb = adc8[1];
                //uartTransmitData(CN59_A3_uart, int16ToInt8(adc16, adc8), sizeof(adc8));
            }
            //I2C_Master_WriteReg(ADC128_1_ADDR, CONFIG_REG, endADC, sizeof(endADC));
            break;
        case adc128_2:
            //I2C_Master_WriteReg(ADC128_2_ADDR, CONFIG_REG, startADC, sizeof(startADC));
            I2C_Master_ReadReg(ADC_B0_I2C, ADC128_2_ADDR, transmitterBuffer, 4);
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

uint16_t adcToMiliVolts(
    uint8_t* adcData,
    uint16_t vref,
    uint8_t adcResolution
)
{
    uint16_t value1 = (adcData[1]) | (adcData[0] << 8);

    uint16_t value2 = ((uint32_t)value1*vref) >> adcResolution;

    return value2;
}

uint16_t adcToMiliAmperes(
    uint8_t* adcData,
    uint16_t vref,
    uint8_t adcResolution,
    currentAmplifier amp
)
{
    uint16_t value1 = (adcData[1]) | (adcData[0] << 8);
    int32_t value2 = ((uint32_t)value1*vref) >> adcResolution;
    int32_t gainExp = amp.gain2toExp;
    

    if (value2 <= amp.failureThreshold) {
        value2 = 0;
    }else {
        value2 = ((gainExp * value2) >> amp._2exponential) + amp.offset;
    }
    if(value2 < 0){
        value2 = 0;
    }
     
    return ((uint16_t) value2);
}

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


uint16_t adcToMiliVolts_12bits_RT(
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

    // Temperature (dK)
    uint16_t closestTemp = findClosestTemperature(rt);

    return closestTemp;
}
