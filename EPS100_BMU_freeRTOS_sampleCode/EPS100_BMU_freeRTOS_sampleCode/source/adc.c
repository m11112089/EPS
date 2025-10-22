/*
 * adc.c
 *
 *  Created on: Oct 11, 2023
 *      Author: bensh
 */

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include "source/adc.h"
#include "source/global.h"
#include "liscoDriver/msp430_uart.h"
#include "liscoDriver/msp430_i2c.h"
#include "taskI2cManager.h"
#include "bq40z50.h"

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
extern SemaphoreHandle_t sem_e0;
int getAllAdcData(void)
{
    if (sem_e0 == NULL)
    {
        // Return error code -1 if semaphore is not initialized
        return -1;
    }

    volatile i2c_status_t s1_v, s1_v1, s1_v2, s1_v3, s1_v4, s1_i, s1_t;
    volatile i2c_status_t s2_v, s2_v1, s2_v2, s2_v3, s2_v4, s2_i, s2_t;
    volatile i2c_status_t s3_v, s3_v1, s3_v2, s3_v3, s3_v4, s3_i, s3_t;
    //uint8_t adcValue[2];
    //adc12Read(VREF_2V5_VSNS, adcValue);
    
    // No longer used, replaced by adc12ReadAll()
    adc12Read(PCBA_TEMP, adcValue);
    //adc12Read(MCU_3V3_VSNS, adcValue);
    //adc12Read(MCU_3V3_ISNS, adcValue);

    //adc12Read(DELIVERED_POWER_PACK1_VSNS, adcValue);
    //adc12Read(DELIVERED_POWER_PACK1_ISNS, adcValue);
    //adc12Read(DELIVERED_POWER_PACK2_VSNS, adcValue);
    //adc12Read(DELIVERED_POWER_PACK2_ISNS, adcValue);
    //adc12Read(DELIVERED_POWER_PACK3_VSNS, adcValue);
    //adc12Read(DELIVERED_POWER_PACK3_ISNS, adcValue);

    // No longer used, replaced by adc12ReadAll()
    // adc12Read(HEATER_PACK1_VSNS, adcValue);
    // adc12Read(HEATER_PACK1_ISNS, adcValue);
    // adc12Read(HEATER_PACK2_VSNS, adcValue);
    // adc12Read(HEATER_PACK2_ISNS, adcValue);
    // adc12Read(HEATER_PACK3_VSNS, adcValue);
    // adc12Read(HEATER_PACK3_ISNS, adcValue);

    // Read all ADC channels from MSP430 ADC12
    adc12ReadAll();

    // Initialize 21 asynchronous transactions in one time and wait for completion
    uint8_t pack1_voltage[2] = {0};
    uint8_t pack2_voltage[2] = {0};
    uint8_t pack3_voltage[2] = {0};
    i2c_read_async(CN28_B0_I2C, BQ40Z50_ADDRESS, PACK_VOLTAGE, pack1_voltage, 
        sizeof(pack1_voltage), sem_e0, &s1_v
    );
    i2c_read_async(CN32_B1_I2C, BQ40Z50_ADDRESS, PACK_VOLTAGE, pack2_voltage, 
        sizeof(pack2_voltage), sem_e0, &s2_v
    );
    i2c_read_async(CN42_B2_I2C, BQ40Z50_ADDRESS, PACK_VOLTAGE, pack3_voltage, 
        sizeof(pack3_voltage), sem_e0, &s3_v
    );


    uint8_t pack1Cell1_voltage[2] = {0};
    uint8_t pack2Cell1_voltage[2] = {0};
    uint8_t pack3Cell1_voltage[2] = {0};
    i2c_read_async(CN28_B0_I2C, BQ40Z50_ADDRESS, CELL_VOLTAGE1, pack1Cell1_voltage,
        sizeof(pack1Cell1_voltage), sem_e0, &s1_v1
    );
    i2c_read_async(CN32_B1_I2C, BQ40Z50_ADDRESS, CELL_VOLTAGE1, pack2Cell1_voltage,
        sizeof(pack2Cell1_voltage), sem_e0, &s2_v1
    );
    i2c_read_async(CN42_B2_I2C, BQ40Z50_ADDRESS, CELL_VOLTAGE1, pack3Cell1_voltage,
        sizeof(pack3Cell1_voltage), sem_e0, &s3_v1
    );


    uint8_t pack1Cell2_voltage[2] = {0};
    uint8_t pack2Cell2_voltage[2] = {0};
    uint8_t pack3Cell2_voltage[2] = {0};
    i2c_read_async(CN28_B0_I2C, BQ40Z50_ADDRESS, CELL_VOLTAGE2, pack1Cell2_voltage,
        sizeof(pack1Cell2_voltage), sem_e0, &s1_v2
    );
    i2c_read_async(CN32_B1_I2C, BQ40Z50_ADDRESS, CELL_VOLTAGE2, pack2Cell2_voltage,
        sizeof(pack2Cell2_voltage), sem_e0, &s2_v2
    );
    i2c_read_async(CN42_B2_I2C, BQ40Z50_ADDRESS, CELL_VOLTAGE2, pack3Cell2_voltage,
        sizeof(pack3Cell2_voltage), sem_e0, &s3_v2
    );


    uint8_t pack1Cell3_voltage[2] = {0};
    uint8_t pack2Cell3_voltage[2] = {0};
    uint8_t pack3Cell3_voltage[2] = {0};
    i2c_read_async(CN28_B0_I2C, BQ40Z50_ADDRESS, CELL_VOLTAGE3, pack1Cell3_voltage,
        sizeof(pack1Cell3_voltage), sem_e0, &s1_v3
    );
    i2c_read_async(CN32_B1_I2C, BQ40Z50_ADDRESS, CELL_VOLTAGE3, pack2Cell3_voltage,
        sizeof(pack2Cell3_voltage), sem_e0, &s2_v3
    );
    i2c_read_async(CN42_B2_I2C, BQ40Z50_ADDRESS, CELL_VOLTAGE3, pack3Cell3_voltage,
        sizeof(pack3Cell3_voltage), sem_e0, &s3_v3
    );


    uint8_t pack1Cell4_voltage[2] = {0};
    uint8_t pack2Cell4_voltage[2] = {0};
    uint8_t pack3Cell4_voltage[2] = {0};
    i2c_read_async(CN28_B0_I2C, BQ40Z50_ADDRESS, CELL_VOLTAGE4, pack1Cell4_voltage,
        sizeof(pack1Cell4_voltage), sem_e0, &s1_v4
    );
    i2c_read_async(CN32_B1_I2C, BQ40Z50_ADDRESS, CELL_VOLTAGE4, pack2Cell4_voltage,
        sizeof(pack2Cell4_voltage), sem_e0, &s2_v4
    );
    i2c_read_async(CN42_B2_I2C, BQ40Z50_ADDRESS, CELL_VOLTAGE4, pack3Cell4_voltage,
        sizeof(pack3Cell4_voltage), sem_e0, &s3_v4
    );


    uint8_t pack1_current[2] = {0};
    uint8_t pack2_current[2] = {0};
    uint8_t pack3_current[2] = {0};
    i2c_read_async(CN28_B0_I2C, BQ40Z50_ADDRESS, CURRENT, pack1_current,
        sizeof(pack1_current), sem_e0, &s1_i
    );
    i2c_read_async(CN32_B1_I2C, BQ40Z50_ADDRESS, CURRENT, pack2_current,
        sizeof(pack2_current), sem_e0, &s2_i
    );
    i2c_read_async(CN42_B2_I2C, BQ40Z50_ADDRESS, CURRENT, pack3_current,
        sizeof(pack3_current), sem_e0, &s3_i
    );

    uint8_t pack1Temp[17] = {0};
    uint8_t pack2Temp[17] = {0};
    uint8_t pack3Temp[17] = {0};
    i2c_read_async(CN28_B0_I2C, BQ40Z50_ADDRESS, DA_STATUS2, pack1Temp,
        sizeof(pack1Temp), sem_e0, &s1_t
    );
    i2c_read_async(CN32_B1_I2C, BQ40Z50_ADDRESS, DA_STATUS2, pack2Temp,
        sizeof(pack2Temp), sem_e0, &s2_t
    );
    i2c_read_async(CN42_B2_I2C, BQ40Z50_ADDRESS, DA_STATUS2, pack3Temp,
        sizeof(pack3Temp), sem_e0, &s3_t
    );

    // Wait for all asynchronous transactions to complete (21 semaphores)
    size_t i;
    for (i = 0; i < 21; i++) 
        xSemaphoreTake(sem_e0, portMAX_DELAY);

    // BPU1 package voltage
    // uint8_t *pack1_voltage = NULL;
    // pack1_voltage = batteryPackVoltage(CN28_B0_I2C);
    analogHkDataPckt.pack1_voltage_Msb = pack1_voltage[1];
    analogHkDataPckt.pack1_voltage_Lsb = pack1_voltage[0];
    // BPU1 cell1 voltage
    // uint8_t *pack1Cell1_voltage = NULL;
    // pack1Cell1_voltage = batteryCell1Voltage(CN28_B0_I2C);
    analogHkDataPckt.pack1Cell1_voltage_Msb = pack1Cell1_voltage[1];
    analogHkDataPckt.pack1Cell1_voltage_Lsb = pack1Cell1_voltage[0];
    // BPU1 cell2 voltage
    // uint8_t *pack1Cell2_voltage = NULL;
    // pack1Cell2_voltage = batteryCell2Voltage(CN28_B0_I2C);
    analogHkDataPckt.pack1Cell2_voltage_Msb = pack1Cell2_voltage[1];
    analogHkDataPckt.pack1Cell2_voltage_Lsb = pack1Cell2_voltage[0];
    // BPU1 cell3 voltage
    // uint8_t *pack1Cell3_voltage = NULL;
    // pack1Cell3_voltage = batteryCell3Voltage(CN28_B0_I2C);
    analogHkDataPckt.pack1Cell3_voltage_Msb = pack1Cell3_voltage[1];
    analogHkDataPckt.pack1Cell3_voltage_Lsb = pack1Cell3_voltage[0];
    // BPU1 cell4 voltage
    // uint8_t *pack1Cell4_voltage = NULL;
    // pack1Cell4_voltage = batteryCell4Voltage(CN28_B0_I2C);
    analogHkDataPckt.pack1Cell4_voltage_Msb = pack1Cell4_voltage[1];
    analogHkDataPckt.pack1Cell4_voltage_Lsb = pack1Cell4_voltage[0];
    // BPU1 package current
    // uint8_t *pack1_current = NULL;
    // pack1_current = batteryPackCurrent(CN28_B0_I2C);
    analogHkDataPckt.pack1_current_Msb = pack1_current[1];
    analogHkDataPckt.pack1_current_Lsb = pack1_current[0];
    // BPU1 package temperature
    // uint8_t *pack1Temp = NULL;
    // pack1Temp = batteryDAStatus2(CN28_B0_I2C);
    analogHkDataPckt.pack1Temp1_Msb = pack1Temp[4];
    analogHkDataPckt.pack1Temp1_Lsb = pack1Temp[3];
    analogHkDataPckt.pack1Temp2_Msb = pack1Temp[8];
    analogHkDataPckt.pack1Temp2_Lsb = pack1Temp[7];


    // BPU2 package voltage
    // uint8_t *pack2_voltage = NULL;
    // pack2_voltage = batteryPackVoltage(CN32_B1_I2C);
    analogHkDataPckt.pack2_voltage_Msb = pack2_voltage[1];
    analogHkDataPckt.pack2_voltage_Lsb = pack2_voltage[0];
    // BPU2 cell1 voltage
    // uint8_t *pack2Cell1_voltage = NULL;
    // pack2Cell1_voltage = batteryCell1Voltage(CN32_B1_I2C);
    analogHkDataPckt.pack2Cell1_voltage_Msb = pack2Cell1_voltage[1];
    analogHkDataPckt.pack2Cell1_voltage_Lsb = pack2Cell1_voltage[0];
    // BPU2 cell2 voltage
    // uint8_t *pack2Cell2_voltage = NULL;
    // pack2Cell2_voltage = batteryCell2Voltage(CN32_B1_I2C);
    analogHkDataPckt.pack2Cell2_voltage_Msb = pack2Cell2_voltage[1];
    analogHkDataPckt.pack2Cell2_voltage_Lsb = pack2Cell2_voltage[0];
    // BPU2 cell3 voltage
    // uint8_t *pack2Cell3_voltage = NULL;
    // pack2Cell3_voltage = batteryCell3Voltage(CN32_B1_I2C);
    analogHkDataPckt.pack2Cell3_voltage_Msb = pack2Cell3_voltage[1];
    analogHkDataPckt.pack2Cell3_voltage_Lsb = pack2Cell3_voltage[0];
    // BPU2 cell4 voltage
    // uint8_t *pack2Cell4_voltage = NULL;
    // pack2Cell4_voltage = batteryCell4Voltage(CN32_B1_I2C);
    analogHkDataPckt.pack2Cell4_voltage_Msb = pack2Cell4_voltage[1];
    analogHkDataPckt.pack2Cell4_voltage_Lsb = pack2Cell4_voltage[0];
    // BPU2 package current
    // uint8_t *pack2_current = NULL;
    // pack2_current = batteryPackCurrent(CN32_B1_I2C);
    analogHkDataPckt.pack2_current_Msb = pack2_current[1];
    analogHkDataPckt.pack2_current_Lsb = pack2_current[0];
    // BPU2 package temperature
    // uint8_t *pack2Temp = NULL;
    // pack2Temp = batteryDAStatus2(CN32_B1_I2C);
    analogHkDataPckt.pack2Temp1_Msb = pack2Temp[4];
    analogHkDataPckt.pack2Temp1_Lsb = pack2Temp[3];
    analogHkDataPckt.pack2Temp2_Msb = pack2Temp[8];
    analogHkDataPckt.pack2Temp2_Lsb = pack2Temp[7];


    // BPU3 package voltage
    // uint8_t *pack3_voltage = NULL;
    // pack3_voltage = batteryPackVoltage(CN42_B2_I2C);
    analogHkDataPckt.pack3_voltage_Msb = pack3_voltage[1];
    analogHkDataPckt.pack3_voltage_Lsb = pack3_voltage[0];
    // BPU3 cell1 voltage
    // uint8_t *pack3Cell1_voltage = NULL;
    // pack3Cell1_voltage = batteryCell1Voltage(CN42_B2_I2C);
    analogHkDataPckt.pack3Cell1_voltage_Msb = pack3Cell1_voltage[1];
    analogHkDataPckt.pack3Cell1_voltage_Lsb = pack3Cell1_voltage[0];
    // BPU3 cell2 voltage
    // uint8_t *pack3Cell2_voltage = NULL;
    // pack3Cell2_voltage = batteryCell2Voltage(CN42_B2_I2C);
    analogHkDataPckt.pack3Cell2_voltage_Msb = pack3Cell2_voltage[1];
    analogHkDataPckt.pack3Cell2_voltage_Lsb = pack3Cell2_voltage[0];
    // BPU3 cell3 voltage
    // uint8_t *pack3Cell3_voltage = NULL;
    // pack3Cell3_voltage = batteryCell3Voltage(CN42_B2_I2C);
    analogHkDataPckt.pack3Cell3_voltage_Msb = pack3Cell3_voltage[1];
    analogHkDataPckt.pack3Cell3_voltage_Lsb = pack3Cell3_voltage[0];
    // BPU3 cell4 voltage
    // uint8_t *pack3Cell4_voltage = NULL;
    // pack3Cell4_voltage = batteryCell4Voltage(CN42_B2_I2C);
    analogHkDataPckt.pack3Cell4_voltage_Msb = pack3Cell4_voltage[1];
    analogHkDataPckt.pack3Cell4_voltage_Lsb = pack3Cell4_voltage[0];
    // BPU3 package current
    // uint8_t *pack3_current = NULL;
    // pack3_current = batteryPackCurrent(CN42_B2_I2C);
    analogHkDataPckt.pack3_current_Msb = pack3_current[1];
    analogHkDataPckt.pack3_current_Lsb = pack3_current[0];
    // BPU3 package temperature
    // uint8_t *pack3Temp = NULL;
    // pack3Temp = batteryDAStatus2(CN42_B2_I2C);
    analogHkDataPckt.pack3Temp1_Msb = pack3Temp[4];
    analogHkDataPckt.pack3Temp1_Lsb = pack3Temp[3];
    analogHkDataPckt.pack3Temp2_Msb = pack3Temp[8];
    analogHkDataPckt.pack3Temp2_Lsb = pack3Temp[7];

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

    adc16 = adcToMiliVolts_12bits_RT(int16ToInt8(ADC12MEM11, adc8), SYS_3V3, ADC12_RESOLUTION, RESISTOR_10_NK);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.bmuPcbTemp_Msb = adc8[0];
    analogHkDataPckt.bmuPcbTemp_Lsb = adc8[1];

    adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM5, adc8), VREF_5V, ADC12_RESOLUTION);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.pack1Heater_voltage_Msb = adc8[0];
    analogHkDataPckt.pack1Heater_voltage_Lsb = adc8[1];

    adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM6, adc8),
                             VREF_CUR,
                             ADC12_RESOLUTION,
                             MAX4137_GAIN,
                             MAX4137_DIV,
                             MAX4137_ISNS_OFFSET);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.pack1Heater_current_Msb = adc8[0];
    analogHkDataPckt.pack1Heater_current_Lsb = adc8[1];

    adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM7, adc8), VREF_5V, ADC12_RESOLUTION);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.pack2Heater_voltage_Msb = adc8[0];
    analogHkDataPckt.pack2Heater_voltage_Lsb = adc8[1];

    adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM8, adc8),
                             VREF_CUR,
                             ADC12_RESOLUTION,
                             MAX4137_GAIN,
                             MAX4137_DIV,
                             MAX4137_ISNS_OFFSET_2);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.pack2Heater_current_Msb = adc8[0];
    analogHkDataPckt.pack2Heater_current_Lsb = adc8[1];

    adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM9, adc8), VREF_5V, ADC12_RESOLUTION);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.pack3Heater_voltage_Msb = adc8[0];
    analogHkDataPckt.pack3Heater_voltage_Lsb = adc8[1];

    adc16 = adcToMiliAmperes(int16ToInt8(ADC12MEM10, adc8),
                             VREF_CUR,
                             ADC12_RESOLUTION,
                             MAX4137_GAIN,
                             MAX4137_DIV,
                             MAX4137_ISNS_OFFSET_3);
    int16ToInt8(adc16, adc8);
    analogHkDataPckt.pack3Heater_current_Msb = adc8[0];
    analogHkDataPckt.pack3Heater_current_Lsb = adc8[1];

    ADC12CTL0 &= ~ADC12ENC;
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
            // Get the temperature (dK, deci-Kelvin) from the RT table
            adc16 = adcToMiliVolts_12bits_RT(int16ToInt8(ADC12MEM11, adc8), SYS_3V3, ADC12_RESOLUTION, RESISTOR_10_NK);
            //adc16 += 273;
            int16ToInt8(adc16, adc8);
            analogHkDataPckt.bmuPcbTemp_Msb = adc8[0];
            analogHkDataPckt.bmuPcbTemp_Lsb = adc8[1];
            break;
        case MCU_3V3_VSNS:          // ADC12 CH3 :: MCU_3V3_VSNS :: Gain 5120
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM3, adc8), VREF_5V, ADC12_RESOLUTION); // Check the circuit is VREF_5V or not
            break;
        case MCU_3V3_ISNS:          // ADC12 CH4 :: MCU_3V3_ISNS :: Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM4, adc8), VREF_CUR, ADC12_RESOLUTION); // Check the circuit is VREF_CUR or not
            break;
        case DELIVERED_POWER_PACK1_VSNS:    // ADC12 CH12 :: CHARGER_PACK1_VSNS :: Gain 5120
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM12, adc8), VREF_BAT, ADC12_RESOLUTION);
            break;
        case DELIVERED_POWER_PACK1_ISNS:    // ADC12 CH13 :: CHARGER_PACK1_ISNS :: Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM13, adc8), VREF_CUR, ADC12_RESOLUTION); // Check the circuit is VREF_CUR or not
            break;
        case DELIVERED_POWER_PACK2_VSNS:  // ADC12 CH14 :: CHARGER_PACK2_VSNS :: Gain 5120
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM14, adc8), VREF_BAT, ADC12_RESOLUTION);
            break;
        case DELIVERED_POWER_PACK2_ISNS:  // ADC12 CH15 :: CHARGER_PACK2_ISNS :: Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM15, adc8), VREF_CUR, ADC12_RESOLUTION); // Check the circuit is VREF_CUR or not
            break;
        case DELIVERED_POWER_PACK3_VSNS:  // ADC12 CH18 :: CHARGER_PACK3_VSNS :: Gain 5120
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM18, adc8), VREF_BAT, ADC12_RESOLUTION);
            break;
        case DELIVERED_POWER_PACK3_ISNS:  // ADC12 CH19 :: CHARGER_PACK3_ISNS :: Gain
            adc16 = adcToMiliVolts(int16ToInt8(ADC12MEM19, adc8), VREF_CUR, ADC12_RESOLUTION); // Check the circuit is VREF_CUR or not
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
                                     MAX4137_ISNS_OFFSET_2);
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
                                     MAX4137_ISNS_OFFSET_3);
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
#define CUTOFF 80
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

    value2 = (value2 < CUTOFF) ? 0 : value2;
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
    // int8_t T2 = RT_table[upperIndex].Temp;

    // !!! BEWARE OF STACK OVERFLOW !!!
    // Original formula and convert the unit from Celsius to deci-Kelvin
    // float interpolatedTemp = T1 + (rtResistance - R1) * (T2 - T1) / (R2 - R1) * 10 + 2732;
    uint16_t T1m10 = T1 * 10 + 2732;
    float interpolatedTemp = 10 * (rtResistance - R1);
    interpolatedTemp /= (R2 - R1);

    uint16_t dK = (uint16_t)(interpolatedTemp + T1m10);

    return dK;
}

//*****************************************************************************
// See adc.h for details of how to use this function.
//*****************************************************************************
uint16_t adcToMiliVolts_12bits_RT(
    uint8_t* adcData,
    uint16_t vref,
    uint8_t adcResolution,
    uint32_t rh
)
{
    uint32_t value12bits = 0;
    uint16_t value16bits = (adcData[1]) | (adcData[0] << 8);

    value12bits = value16bits;//>> 4; // Acquired by ADC12 in MSP430Fr5994

    float vadc=0.0, rt=0.0;

    // Voltage read from ADC
    // Vacd = (float)value12bits * (2500.0/4095.0); // Original arithmetics
    value12bits = (value12bits * 625) >> 10; // Approximate to 2500/4096 = 625 / (2^10)
    vadc = (float)value12bits;

    // Resistance (k ohm)
    rt = rh * vadc / (vref - vadc);

    uint16_t closestTemp = findClosestTemperature(rt);

    return closestTemp;
}
