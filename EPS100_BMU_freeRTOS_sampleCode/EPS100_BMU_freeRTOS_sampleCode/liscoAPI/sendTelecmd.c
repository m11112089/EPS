/*
 * sendTelecmd.c
 *
 *  Created on: Nov 14, 2023
 *      Author: bensh
 */

#include <sendTelecmd.h>

//*****************************************************************************
// List of Variables
//*****************************************************************************
#pragma PERSISTENT( analogHkDataPckt )
analogHkData_t analogHkDataPckt = {0x00};
#pragma PERSISTENT( digitalHkDataPckt )
digitalHkData_t digitalHkDataPckt = {0x00};

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void sendCmd
(
    uint8_t uartPort,
    uint8_t* pcktdata,
    uint8_t pcktLen
)
{
    uint8_t index;
    pcktdata[pcktLen-1] = 0x00;
    for (index = 0; index < pcktLen - 1; index++) {
        pcktdata[pcktLen-1] ^= pcktdata[index];
    }
    uartTransmitData(uartPort, (uint8_t*)pcktdata, pcktLen);
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void setHeaterConfig
(
    void
)
{
    // Allocate the received data :: Heater Mode
    memcpy(&digitalHkDataPckt.heaterMode, &packetBuffer.data[1], 1);
    // Allocate the received data :: Heater Act/Deact temp threshold
    memcpy(&digitalHkDataPckt.minTempHeaterActivation_Msb, &packetBuffer.data[2], 4);

    // Prepare packet
    heaterConfig_t heaterConfigPckt;
    heaterConfigPckt.pcktLen = HEATER_CONFIG_PCKT_LEN;
    memcpy(&heaterConfigPckt.cmdCode, &packetBuffer.data[0], 6);
    heaterConfigPckt.checksum = packetBuffer.checksum;

    // Echo back the received cmd
    //sendCmd(CN45_A3_uart, (uint8_t*)&heaterConfigPckt, sizeof(heaterConfigPckt));
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void setBatVoltageThreshold
(
    void
)
{
    // Allocate the received data :: Battery voltages threshold
    memcpy(&digitalHkDataPckt.fullModeEnabledOutputs_Msb, &packetBuffer.data[1], 8);

    // Prepare packet
    batVoltage_t setBatVoltageThresholdPckt;
    setBatVoltageThresholdPckt.pcktLen = BAT_VOLTAGE_PCKT_LEN;
    memcpy(&setBatVoltageThresholdPckt.cmdCode, &packetBuffer.data[0], 9);
    //setBatVoltageThresholdPckt.cmdCode = SET_BAT_VOLTAGE_THRESHOLD;
    //setBatVoltageThresholdPckt.fullMode_Msb = packetBuffer.data[1];
    //setBatVoltageThresholdPckt.fullMode_Lsb = packetBuffer.data[2];
    //setBatVoltageThresholdPckt.normalMode_Msb = packetBuffer.data[3];
    //setBatVoltageThresholdPckt.normalMode_Lsb = packetBuffer.data[4];
    //setBatVoltageThresholdPckt.safeMode_Msb = packetBuffer.data[5];
    //setBatVoltageThresholdPckt.safeMode_Lsb = packetBuffer.data[6];
    //setBatVoltageThresholdPckt.criticalMode_Msb = packetBuffer.data[7];
    //setBatVoltageThresholdPckt.criticalMode_Lsb = packetBuffer.data[8];
    setBatVoltageThresholdPckt.checksum = packetBuffer.checksum;

    // Echo back the received cmd
    sendCmd(CN45_A3_uart, (uint8_t*)&setBatVoltageThresholdPckt, sizeof(setBatVoltageThresholdPckt));
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void resetCmd
(
    void
)
{
    PMMCTL0 = PMMPW | PMMSWPOR;
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void reInitDevicesCmd
(
    void
)
{
    // Do something
    if (packetBuffer.data[1] & (1 << 0) == 1) {
        // Send ReInit to BQ25798 #1
        initBatCharger(BQ25798_1);
    } else {    }
    if (packetBuffer.data[1] & (1 << 1) == 1) {
        // Send ReInit to BQ25798 #2
        initBatCharger(BQ25798_2);
    } else {    }
    if (packetBuffer.data[1] & (1 << 2) == 1) {
        // Send ReInit to BQ25798 #3
        initBatCharger(BQ25798_3);
    } else {    }
    if (packetBuffer.data[1] & (1 << 3) == 1) {
        // Send ReInit to BQ40Z50 #1
        initBatMonitor(CN28_BQ40Z50_1);
    } else {    }
    if (packetBuffer.data[1] & (1 << 4) == 1) {
        // Send ReInit to BQ40Z50 #2
        initBatMonitor(CN32_BQ40Z50_2);
    } else {    }
    if (packetBuffer.data[1] & (1 << 5) == 1) {
        // Send ReInit to BQ40Z50 #3
        initBatMonitor(CN42_BQ40Z50_3);
    } else {    }
    if (packetBuffer.data[1] & (1 << 6) == 1) {
        // Send ReInit to PCU ADC128
    } else {    }
    if (packetBuffer.data[1] & (1 << 7) == 1) {
        // Send ReInit to PDU ADC128
    } else {    }

    // Prepare packet
    reInitDevices_t reInitDevicesPckt;
    reInitDevicesPckt.pcktLen = REINIT_DEVICES_PCKT_LEN;
    memcpy(&reInitDevicesPckt.cmdCode, &packetBuffer.data[0], 2);
    //reInitDevicesPckt.cmdCode = RST_DEVICES;
    //reInitDevicesPckt.devices = packetBuffer.data[1];
    reInitDevicesPckt.checksum = packetBuffer.checksum;

    // Echo back the received cmd
    sendCmd(CN45_A3_uart, (uint8_t*)&reInitDevicesPckt, sizeof(reInitDevicesPckt));
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void resetStatistics
(
    void
)
{
    // Do something
    initAnalogHkPckt(&analogHkDataPckt);
    initDigitalHkPckt(&digitalHkDataPckt);

    // Prepare packet
    rstStat_t rstStatPckt;
    rstStatPckt.pcktLen = RST_STAT_PCKT_LEN;
    memcpy(&rstStatPckt.cmdCode, &packetBuffer.data[0], 1);
    //rstStatPckt.cmdCode = RST_COUNTERS;
    rstStatPckt.checksum = packetBuffer.checksum;

    // Echo back the received cmd
    sendCmd(CN45_A3_uart, (uint8_t*)&rstStatPckt, sizeof(rstStatPckt));
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void setMpptConfig
(
    void
)
{
    // Allocate the received data
    digitalHkDataPckt.mpptMode = packetBuffer.data[1];

    // Prepare packet
    mpptMode_t setMpptPckt;
    setMpptPckt.pcktLen = MPPT_MODE_PCKT_LEN;
    memcpy(&setMpptPckt.cmdCode, &packetBuffer.data[0], 2);
    //setMpptPckt.cmdCode = SET_ALL_MPPT_CHANNELS;
    //setMpptPckt.mpptMode = packetBuffer.data[1];
    setMpptPckt.checksum = packetBuffer.checksum;

    // Echo back the received cmd
    sendCmd(CN45_A3_uart, (uint8_t*)&setMpptPckt, sizeof(setMpptPckt));
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void initAnalogHkPckt
(
    analogHkData_t* analogHk
)
{
    memset(analogHk, 0x00, sizeof(analogHkData_t));
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void getAdcData
(
    void
)
{
    // Prepare the soh packet
    analogHkDataPckt.pcktLen = ANALOG_HK_PCKT_LEN;
    analogHkDataPckt.cmdCode = GET_ANALOG_ADC;
    analogHkDataPckt.checksum = packetBuffer.checksum;

    // Do something
    getAllAdcData();

    // Send the data back to OBC or PC
    sendCmd(CN45_A3_uart, (uint8_t*)&analogHkDataPckt, sizeof(analogHkData_t));
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void initDigitalHkPckt
(
    digitalHkData_t* digitalHk
)
{
    memset(digitalHk, 0x00, sizeof(digitalHkData_t));
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void sendDigitalHkdata
(
    void
)
{
    // Prepare the soh packet
    digitalHkDataPckt.pcktLen = DIGITAL_HK_PCKT_LEN;
    digitalHkDataPckt.cmdCode = GET_DIGITAL_HOUSEKEEPING;
    //digitalHkDataPckt.nCycles_Msb :: get from BQ40z50
    //digitalHkDataPckt.nCycles_Lsb :: get from BQ40z50
    //digitalHkDataPckt.chargingMode :: get from BQ25798
    //digitalHkDataPckt.maxBatTemp1_Msb :: get from BQ40z50
    //digitalHkDataPckt.maxBatTemp1_Lsb :: get from BQ40z50
    //digitalHkDataPckt.maxBatTemp2_Msb :: get from BQ40z50
    //digitalHkDataPckt.maxBatTemp2_Lsb :: get from BQ40z50
    //digitalHkDataPckt.minBatTemp1_Msb :: get from BQ40z50
    //digitalHkDataPckt.minBatTemp1_Lsb :: get from BQ40z50
    //digitalHkDataPckt.minBatTemp2_Msb :: get from BQ40z50
    //digitalHkDataPckt.minBatTemp2_Lsb :: get from BQ40z50
    //digitalHkDataPckt.minTempHeaterActivation_Msb :: get from BQ40z50
    //digitalHkDataPckt.minTempHeaterActivation_Lsb :: get from BQ40z50
    //digitalHkDataPckt.maxTempHeaterDeactivation_Msb :: get from BQ40z50
    //digitalHkDataPckt.maxTempHeaterDeactivation_Lsb :: get from BQ40z50
    digitalHkDataPckt.checksum = packetBuffer.checksum;

    // Send the data back to OBC or PC
    sendCmd(CN45_A3_uart, (uint8_t*)&digitalHkDataPckt, sizeof(digitalHkDataPckt));
}
