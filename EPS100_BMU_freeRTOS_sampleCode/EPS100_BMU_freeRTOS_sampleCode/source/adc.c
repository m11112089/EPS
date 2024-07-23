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
#pragma PERSISTENT( adcValue )
uint8_t adcValue[2] = {0x00};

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
    //uint8_t adcValue[2];
    //adc12Read(VREF_2V5_VSNS, adcValue);
    adc12Read(PCBA_TEMP, adcValue);
    //adc12Read(MCU_3V3_VSNS, adcValue);
    //adc12Read(MCU_3V3_ISNS, adcValue);

    //adc12Read(DELIVERED_POWER_PACK1_VSNS, adcValue);
    //adc12Read(DELIVERED_POWER_PACK1_ISNS, adcValue);
    //adc12Read(DELIVERED_POWER_PACK2_VSNS, adcValue);
    //adc12Read(DELIVERED_POWER_PACK2_ISNS, adcValue);
    //adc12Read(DELIVERED_POWER_PACK3_VSNS, adcValue);
    //adc12Read(DELIVERED_POWER_PACK3_ISNS, adcValue);

    adc12Read(HEATER_PACK1_VSNS, adcValue);
    adc12Read(HEATER_PACK1_ISNS, adcValue);
    adc12Read(HEATER_PACK2_VSNS, adcValue);
    adc12Read(HEATER_PACK2_ISNS, adcValue);
    adc12Read(HEATER_PACK3_VSNS, adcValue);
    adc12Read(HEATER_PACK3_ISNS, adcValue);

    // from BQ40z50// packVoltage
    vTaskDelay(200);
    analogHkDataPckt.pack3_voltage_Msb = batteryPackVoltage()[1];
    analogHkDataPckt.pack3_voltage_Lsb = batteryPackVoltage()[0];

    // from BQ40z50// cell1Voltage
    analogHkDataPckt.pack3Cell1_voltage_Msb = batteryCell1Voltage()[1];
    analogHkDataPckt.pack3Cell1_voltage_Lsb = batteryCell1Voltage()[0];

    // from BQ40z50// cell2Voltage
    analogHkDataPckt.pack3Cell2_voltage_Msb = batteryCell2Voltage()[1];
    analogHkDataPckt.pack3Cell2_voltage_Lsb = batteryCell2Voltage()[0];

    // from BQ40z50// cell3Voltage
    analogHkDataPckt.pack3Cell3_voltage_Msb = batteryCell3Voltage()[1];
    analogHkDataPckt.pack3Cell3_voltage_Lsb = batteryCell3Voltage()[0];

    // from BQ40z50// cell4Voltage
    analogHkDataPckt.pack3Cell4_voltage_Msb = batteryCell4Voltage()[1];
    analogHkDataPckt.pack3Cell4_voltage_Lsb = batteryCell4Voltage()[0];

    // from BQ40z50// packCurrent
    analogHkDataPckt.pack3_current_Msb = batteryPackCurrent()[1];
    analogHkDataPckt.pack3_current_Lsb = batteryPackCurrent()[0];

    // from BQ40z50// packTemp1
    analogHkDataPckt.pack3Temp1_Msb = batteryDAStatus2()[4];
    analogHkDataPckt.pack3Temp1_Lsb = batteryDAStatus2()[3];
    analogHkDataPckt.pack3Temp2_Msb = batteryDAStatus2()[8];
    analogHkDataPckt.pack3Temp2_Lsb = batteryDAStatus2()[7];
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
            break;
        case PCBA_TEMP:             // ADC12 CH11 :: PCBA_TEMP :: Gain TBD
            //adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM11, adc8), VREF_2V5, ADC12_RESOLUTION);
            adc16 = adcToMiliVolts_12bits_RT(receiverBuffer, SYS_3V3, ADC128_RESOLUTION, RESISTOR_10_NK);
            adc16 += 273;
            int16ToInt8(adc16*10, adc8);
            analogHkDataPckt.bmuPcbTemp_Msb = adc8[0];
            analogHkDataPckt.bmuPcbTemp_Lsb = adc8[1];
            break;
        case MCU_3V3_VSNS:          // ADC12 CH3 :: MCU_3V3_VSNS :: Gain 5120
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM3, adc8), VREF_5V, ADC12_RESOLUTION);
            break;
        case MCU_3V3_ISNS:          // ADC12 CH4 :: MCU_3V3_ISNS :: Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM4, adc8), VREF_CUR, ADC12_RESOLUTION);
            break;
        case DELIVERED_POWER_PACK1_VSNS:    // ADC12 CH12 :: CHARGER_PACK1_VSNS :: Gain 5120
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM12, adc8), VREF_BAT, ADC12_RESOLUTION);
            break;
        case DELIVERED_POWER_PACK1_ISNS:    // ADC12 CH13 :: CHARGER_PACK1_ISNS :: Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM13, adc8), VREF_CUR, ADC12_RESOLUTION);
            break;
        case DELIVERED_POWER_PACK2_VSNS:  // ADC12 CH14 :: CHARGER_PACK2_VSNS :: Gain 5120
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM14, adc8), VREF_BAT, ADC12_RESOLUTION);
            break;
        case DELIVERED_POWER_PACK2_ISNS:  // ADC12 CH15 :: CHARGER_PACK2_ISNS :: Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM15, adc8), VREF_CUR, ADC12_RESOLUTION);
            break;
        case DELIVERED_POWER_PACK3_VSNS:  // ADC12 CH18 :: CHARGER_PACK3_VSNS :: Gain 5120
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM18, adc8), VREF_BAT, ADC12_RESOLUTION);
            break;
        case DELIVERED_POWER_PACK3_ISNS:  // ADC12 CH19 :: CHARGER_PACK3_ISNS :: Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM19, adc8), VREF_CUR, ADC12_RESOLUTION);
            break;
        case HEATER_PACK1_VSNS:  // ADC12 CH5 :: GAUGE_PACK1_VSNS :: Gain 5120
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM5, adc8), VREF_5V, ADC12_RESOLUTION);
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.pack1Heater_voltage_Msb = adc8[0];
            analogHkDataPckt.pack1Heater_voltage_Lsb = adc8[1];
            break;
        case HEATER_PACK1_ISNS:  // ADC12 CH6 :: GAUGE_PACK1_ISNS :: Gain
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM6, adc8),
                                     VREF_CUR,
                                     ADC12_RESOLUTION,
                                     MAX4137_GAIN,
                                     MAX4137_DIV,
                                     MAX4137_ISNS_OFFSET);
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.pack1Heater_current_Msb = adc8[0];
            analogHkDataPckt.pack1Heater_current_Lsb = adc8[1];
            break;
        case HEATER_PACK2_VSNS:  // ADC12 CH7 :: GAUGE_PACK2_VSNS :: Gain 5120
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM7, adc8), VREF_5V, ADC12_RESOLUTION);
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.pack2Heater_voltage_Msb = adc8[0];
            analogHkDataPckt.pack2Heater_voltage_Lsb = adc8[1];
            break;
        case HEATER_PACK2_ISNS:  // ADC12 CH8 :: GAUGE_PACK2_ISNS :: Gain
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM8, adc8),
                                     VREF_CUR,
                                     ADC12_RESOLUTION,
                                     MAX4137_GAIN,
                                     MAX4137_DIV,
                                     MAX4137_ISNS_OFFSET);
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.pack2Heater_current_Msb = adc8[0];
            analogHkDataPckt.pack2Heater_current_Lsb = adc8[1];
            break;
        case HEATER_PACK3_VSNS:  // ADC12 CH9 :: GAUGE_PACK3_VSNS :: Gain 5120
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM9, adc8), VREF_5V, ADC12_RESOLUTION);
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.pack3Heater_voltage_Msb = adc8[0];
            analogHkDataPckt.pack3Heater_voltage_Lsb = adc8[1];
            break;
        case HEATER_PACK3_ISNS:  // ADC12 CH10 :: GAUGE_PACK3_ISNS :: Gain
            adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM10, adc8),
                                     VREF_CUR,
                                     ADC12_RESOLUTION,
                                     MAX4137_GAIN,
                                     MAX4137_DIV,
                                     MAX4137_ISNS_OFFSET);
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.pack3Heater_current_Msb = adc8[0];
            analogHkDataPckt.pack3Heater_current_Lsb = adc8[1];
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
uint16_t adcToMiliVolts
(
    uint8_t* adcData,
    uint16_t vref,
    uint8_t adcResolution
)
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
int8_t findClosestTemperature
(
    float targetResistance
)
{
    int8_t closestTemp = RT_table[0].Temp;
    // fabs() returns the absolute value
    float minDifference = fabs(targetResistance - RT_table[0].resistance);
    int i = 1;
    for ( i = 1; i < sizeof(RT_table) / sizeof(RT_table[0]); ++i) {
        float currentDifference = fabs(targetResistance - RT_table[i].resistance);
        if (currentDifference < minDifference) {
            minDifference = currentDifference;
            closestTemp = RT_table[i].Temp;
        }
    }

    return closestTemp;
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

    double rt, a;

    a = ((double)value12bits * (2560.0 / 4095.0) / (double)(vref/100));

    rt = rh * a / (100.0 - a);

    int8_t closestTemp = findClosestTemperature(rt);

    int16_t N_result = -100 ;
    N_result = closestTemp;

    return N_result;
}
