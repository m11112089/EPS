/*
 * sendTelemetry.c
 *
 *  Created on: Nov 27, 2023
 *      Author: bensh
 */

#include <sendTelemetry.h>

#pragma PERSISTENT( analogHkDataPckt )
analogHkData_t analogHkDataPckt = {0x00};
#pragma PERSISTENT( digitalHkDataPckt )
digitalHkData_t digitalHkDataPckt = {0x00};

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
void initAnalogHk
(
    analogHkData_t* analogHk
)
{
    memset(analogHk, 0x00, sizeof(analogHkData_t));
}

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
void initDigitalHk
(
    digitalHkData_t* digitalHk
)
{
    memset(digitalHk, 0x00, sizeof(digitalHkData_t));
}

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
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
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
void setInputChannelConfig
(
    void
)
{
    // Allocate the received data

    // Exe cmd
    // EN/DIS Solar Panel X+/X-
    if ( (packetBuffer.data[1] & (1 << 0)) == 0x01 ) {
        powerInputSwitch(INPUT_X_AXIS, DISABLE_INPUT);
        EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0xAA);
    } else {
        powerInputSwitch(INPUT_X_AXIS, ENABLE_INPUT);
        EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0xBB);
    }
    // EN/DIS Solar Panel Y+/Y-
    if ( (packetBuffer.data[1] & (1 << 1)) == 0x01 ) {
        powerInputSwitch(INPUT_Y_AXIS, DISABLE_INPUT);
        EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0xCC);
    } else {
        powerInputSwitch(INPUT_Y_AXIS, ENABLE_INPUT);
        EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0xDD);
    }
    // EN/DIS Solar Panel Z+/Z-
    if ( (packetBuffer.data[1] & (1 << 2)) == 0x01 ) {
        powerInputSwitch(INPUT_Z_AXIS, DISABLE_INPUT);
        EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0xEE);
    } else {
        powerInputSwitch(INPUT_Z_AXIS, ENABLE_INPUT);
        EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0xFF);
    }

    // Prepare packet
    inputChannel_t setInputChannelsdPckt;
    setInputChannelsdPckt.pcktLen = INPUT_CHANNELS_PCKT_LEN;
    setInputChannelsdPckt.cmdCode = SET_INPUT_CHANNELS;
    setInputChannelsdPckt.inputChannels = packetBuffer.data[1];
    setInputChannelsdPckt.checksum = packetBuffer.checksum;

    // Send pckt to PDU board
    sendCmd(CN48_A3_uart, (uint8_t*)&setInputChannelsdPckt, sizeof(setInputChannelsdPckt));
}

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
void setPowerPathConfig
(
    void
)
{
    // Allocate the received data
    digitalHkDataPckt.powersource = packetBuffer.data[1];

    // Exe cmd
    // Power source from panels/batteries
    if ( (packetBuffer.data[1] & (1 << 0)) == 0x01 ) {
        powerPathSelect(SWITCH_TO_PANELS);
        EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0xAA);
    } else {
        powerPathSelect(SWITCH_TO_BATTERIES);
        EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0xBB);
    }
    // EN/DIS CN4 Output power
    if ( (packetBuffer.data[1] & (1 << 1)) == 0x01 ) {
        powerOutputSwitch(CN4_TO_PDU, DISABLE_OUTPUT);
        EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0xCC);
    } else {
        powerOutputSwitch(CN4_TO_PDU, ENABLE_OUTPUT);
        EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0xDD);
    }
    // EN/DIS CN3 Output Power
    if ( (packetBuffer.data[1] & (1 << 2)) == 0x01 ) {
        powerOutputSwitch(CN3_TO_EXT_DEVICE, DISABLE_OUTPUT);
        EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0xEE);
    } else {
        powerOutputSwitch(CN3_TO_EXT_DEVICE, ENABLE_OUTPUT);
        EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0xFF);
    }

    // Prepare packet
    powerPath_t setPowerPathPckt;
    setPowerPathPckt.pcktLen = POWER_PATH_PCKT_LEN;
    setPowerPathPckt.cmdCode = SET_POWER_PATH;
    setPowerPathPckt.powerPath = packetBuffer.data[1];
    setPowerPathPckt.checksum = packetBuffer.checksum;

    // Send pckt to PDU board
    sendCmd(CN48_A3_uart, (uint8_t*)&setPowerPathPckt, sizeof(setPowerPathPckt));
}

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
void resetCmd
(
    void
)
{
    // Allocate the received data

    // Exe cmd

    // Prepare packet
    rstCmd_t rstCmdPckt;
    rstCmdPckt.pcktLen = RST_CMD_PCKT_LEN;
    rstCmdPckt.cmdCode = RST;
    rstCmdPckt.checksum = packetBuffer.checksum;

    // Send pckt to PDU board
    sendCmd(CN48_A3_uart, (uint8_t*)&rstCmdPckt, sizeof(rstCmdPckt));
}

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
void reInitDevicesCmd
(
    void
)
{
    // Allocate the received data

    // Exe cmd
    if (packetBuffer.data[1] & (1 << 0) == 1) {
        // Send ReInit to BQ25798 #1
    } else {    }
    if (packetBuffer.data[1] & (1 << 1) == 1) {
        // Send ReInit to BQ25798 #2
    } else {    }
    if (packetBuffer.data[1] & (1 << 2) == 1) {
        // Send ReInit to BQ25798 #3
    } else {    }
    if (packetBuffer.data[1] & (1 << 3) == 1) {
        // Send ReInit to BQ40Z50 #1
    } else {    }
    if (packetBuffer.data[1] & (1 << 4) == 1) {
        // Send ReInit to BQ40Z50 #2
    } else {    }
    if (packetBuffer.data[1] & (1 << 5) == 1) {
        // Send ReInit to BQ40Z50 #3
    } else {    }
    if (packetBuffer.data[1] & (1 << 6) == 1) {
        adc128Init(adc128_0);
    } else {    }
    if (packetBuffer.data[1] & (1 << 7) == 1) {
        // Send ReInit to PDU ADC128
    } else {    }

    // Prepare packet
    reInitDevices_t reInitDevicesPckt;
    reInitDevicesPckt.pcktLen = REINIT_DEVICES_PCKT_LEN;
    reInitDevicesPckt.cmdCode = RST_DEVICES;
    reInitDevicesPckt.devices = packetBuffer.data[1];
    reInitDevicesPckt.checksum = packetBuffer.checksum;

    // Send pckt to PDU board
    sendCmd(CN48_A3_uart, (uint8_t*)&reInitDevicesPckt, sizeof(reInitDevicesPckt));
}

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
void resetStatistics
(
    void
)
{
    // Allocate the received data

    // Exe cmd
    initAnalogHk(&analogHkDataPckt);
    initDigitalHk(&digitalHkDataPckt);

    // Prepare packet
    rstStat_t rstStatPckt;
    rstStatPckt.pcktLen = RST_STAT_PCKT_LEN;
    rstStatPckt.cmdCode = RST_COUNTERS;
    rstStatPckt.checksum = packetBuffer.checksum;

    // Send pckt to PDU board
    sendCmd(CN48_A3_uart, (uint8_t*)&rstStatPckt, sizeof(rstStatPckt));
}

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
void setMpptConfig
(
    void
)
{
    // Allocate the received data
    digitalHkDataPckt.mpptMode = packetBuffer.data[1];

    // Exe cmd
    // EN/DIS MPPT of Solar Panel X+/X-
    if ( (packetBuffer.data[1] & (1 << 0)) == 0x01 ) {
        mpptEnable(MPPT_X_AXIS, ENABLE_MPPT);
        EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0xAA);
    } else {
        powerPathSelect(SWITCH_TO_BATTERIES);
        mpptEnable(MPPT_X_AXIS, DISABLE_MPPT);
    }
    // EN/DIS MPPT of Solar Panel Y+/Y-
    if ( (packetBuffer.data[1] & (1 << 1)) == 0x01 ) {
        mpptEnable(MPPT_Y_AXIS, ENABLE_MPPT);
        EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0xCC);
    } else {
        powerOutputSwitch(CN4_TO_PDU, ENABLE_OUTPUT);
        mpptEnable(MPPT_Y_AXIS, DISABLE_MPPT);
    }
    // EN/DIS MPPT of Solar Panel Z+/Z-
    if ( (packetBuffer.data[1] & (1 << 2)) == 0x01 ) {
        mpptEnable(MPPT_Z_AXIS, ENABLE_MPPT);
        EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0xEE);
    } else {
        mpptEnable(MPPT_Z_AXIS, DISABLE_MPPT);
        EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0xFF);
    }

    // Prepare packet
    mpptMode_t setMpptPckt;
    setMpptPckt.pcktLen = MPPT_MODE_PCKT_LEN;
    setMpptPckt.cmdCode = SET_ALL_MPPT_CHANNELS;
    setMpptPckt.mpptMode = packetBuffer.data[1];
    setMpptPckt.checksum = packetBuffer.checksum;

    // Send pckt to PDU board
    sendCmd(CN48_A3_uart, (uint8_t*)&setMpptPckt, sizeof(setMpptPckt));
}

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
void sendAnalogHkData
(
    void
)
{
    // Allocate the received data

    // Exe cmd
    getAllAdcData();

    // Prepare packet
    analogHkDataPckt.pcktLen = ANALOG_HK_PCKT_LEN;
    analogHkDataPckt.cmdCode = GET_ANALOG_ADC;
    analogHkDataPckt.checksum = packetBuffer.checksum;

    // Send pckt to PDU board
    sendCmd(CN48_A3_uart, (uint8_t*)&analogHkDataPckt, sizeof(analogHkDataPckt));
    //sendCmd(CN19_A1_uart, (uint8_t*)&analogHkDataPckt, sizeof(analogHkDataPckt));
}

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
void sendDigitalHkdata
(
    void
)
{
    // Allocate the received data

    // Exe cmd

    // Prepare packet
    digitalHkDataPckt.pcktLen = DIGITAL_HK_PCKT_LEN;
    digitalHkDataPckt.cmdCode = GET_DIGITAL_HOUSEKEEPING;
    digitalHkDataPckt.checksum = packetBuffer.checksum;

    // Send pckt to PDU board
    sendCmd(CN48_A3_uart, (uint8_t*)&digitalHkDataPckt, sizeof(digitalHkDataPckt));
    //sendCmd(CN19_A1_uart, (uint8_t*)&digitalHkDataPckt, sizeof(digitalHkDataPckt));
}

