/*
 * sendTelecmd.c
 *
 *  Created on: Nov 14, 2023
 *      Author: bensh
 */

// ****************************************************************************
// List of Includes
// ****************************************************************************
#include <sendTelecmd.h>

#pragma PERSISTENT( analogHkDataPckt )
analogHkData_t analogHkDataPckt = {0x00};
#pragma PERSISTENT( digitalHkDataPckt )
digitalHkData_t digitalHkDataPckt = {0x00};

#pragma PERSISTENT( enSwitch )
uint8_t enSwitch[2] = {0x00};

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
    // Allocate the received data
    digitalHkDataPckt.heaterMode = packetBuffer.data[1];
    digitalHkDataPckt.minTempHeaterActivation_Msb = packetBuffer.data[2];
    digitalHkDataPckt.minTempHeaterActivation_Lsb = packetBuffer.data[3];
    digitalHkDataPckt.maxTempHeaterDeactivation_Msb = packetBuffer.data[4];
    digitalHkDataPckt.maxTempHeaterDeactivation_Lsb = packetBuffer.data[5];

    // Prepare packet
    heaterConfig_t heaterConfigPckt;
    heaterConfigPckt.pcktLen = HEATER_CONFIG_PCKT_LEN;
    heaterConfigPckt.cmdCode = SET_HEATER_AUTO;
    heaterConfigPckt.heaterCtrl = packetBuffer.data[1];
    heaterConfigPckt.heaterUt_Msb = packetBuffer.data[2];
    heaterConfigPckt.heaterUt_Lsb = packetBuffer.data[3];
    heaterConfigPckt.heaterOt_Msb = packetBuffer.data[4];
    heaterConfigPckt.heaterOt_Lsb = packetBuffer.data[5];
    heaterConfigPckt.checksum = packetBuffer.checksum;

    // Send cmd to BMU board
    sendCmd(CN58_A1_uart, (uint8_t*)&heaterConfigPckt, sizeof(heaterConfigPckt));

    // Echo back the received cmd
    sendCmd(CN59_A3_uart, (uint8_t*)&heaterConfigPckt, sizeof(heaterConfigPckt));
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void setBatVoltageThreshold
(
    void
)
{
    // Prepare packet
    batVoltage_t setBatVoltageThresholdPckt;
    setBatVoltageThresholdPckt.pcktLen = BAT_VOLTAGE_PCKT_LEN;
    setBatVoltageThresholdPckt.cmdCode = SET_BAT_VOLTAGE_THRESHOLD;
    setBatVoltageThresholdPckt.fullMode_Msb = packetBuffer.data[1];
    setBatVoltageThresholdPckt.fullMode_Lsb = packetBuffer.data[2];
    setBatVoltageThresholdPckt.normalMode_Msb = packetBuffer.data[3];
    setBatVoltageThresholdPckt.normalMode_Lsb = packetBuffer.data[4];
    setBatVoltageThresholdPckt.safeMode_Msb = packetBuffer.data[5];
    setBatVoltageThresholdPckt.safeMode_Lsb = packetBuffer.data[6];
    setBatVoltageThresholdPckt.criticalMode_Msb = packetBuffer.data[7];
    setBatVoltageThresholdPckt.criticalMode_Lsb = packetBuffer.data[8];
    setBatVoltageThresholdPckt.checksum = packetBuffer.checksum;

    // Send cmd to BMU board
    sendCmd(CN58_A1_uart, (uint8_t*)&setBatVoltageThresholdPckt, sizeof(setBatVoltageThresholdPckt));

    // Echo back the received cmd
    sendCmd(CN59_A3_uart, (uint8_t*)&setBatVoltageThresholdPckt, sizeof(setBatVoltageThresholdPckt));
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void setInputChannelConfig
(
    void
)
{
    // Prepare packet
    inputChannel_t setInputChannelsdPckt;
    setInputChannelsdPckt.pcktLen = INPUT_CHANNELS_PCKT_LEN;
    setInputChannelsdPckt.cmdCode = SET_INPUT_CHANNELS;
    setInputChannelsdPckt.inputChannels = packetBuffer.data[1];
    setInputChannelsdPckt.checksum = packetBuffer.checksum;

    // Send cmd to PCU board
    sendCmd(CN41_A2_uart, (uint8_t*)&setInputChannelsdPckt, sizeof(setInputChannelsdPckt));

    // Echo back the received cmd
    sendCmd(CN59_A3_uart, (uint8_t*)&setInputChannelsdPckt, sizeof(setInputChannelsdPckt));
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void setPowerPathConfig
(
    void
)
{
    // Allocate the received data
    digitalHkDataPckt.powersource = packetBuffer.data[1];

    // Prepare packet
    powerPath_t setPowerPathPckt;
    setPowerPathPckt.pcktLen = POWER_PATH_PCKT_LEN;
    setPowerPathPckt.cmdCode = SET_POWER_PATH;
    setPowerPathPckt.powerPath = packetBuffer.data[1];
    setPowerPathPckt.checksum = packetBuffer.checksum;

    // Send cmd to PCU board
    sendCmd(CN41_A2_uart, (uint8_t*)&setPowerPathPckt, sizeof(setPowerPathPckt));

    // Echo back the received cmd
    sendCmd(CN59_A3_uart, (uint8_t*)&setPowerPathPckt, sizeof(setPowerPathPckt));
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void resetCmd
(
    void
)
{
    // Prepare packet
    rstCmd_t rstCmdPckt;
    rstCmdPckt.pcktLen = RST_CMD_PCKT_LEN;
    rstCmdPckt.cmdCode = RST;
    rstCmdPckt.checksum = packetBuffer.checksum;

    // Send cmd to PCU board
    sendCmd(CN41_A2_uart, (uint8_t*)&rstCmdPckt, sizeof(rstCmdPckt));
    // Send cmd to BMU board
    sendCmd(CN58_A1_uart, (uint8_t*)&rstCmdPckt, sizeof(rstCmdPckt));

    // Echo back the received cmd
    sendCmd(CN59_A3_uart, (uint8_t*)&rstCmdPckt, sizeof(rstCmdPckt));
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void reInitDevicesCmd
(
    void
)
{
    // Prepare packet
    reInitDevices_t reInitDevicesPckt;
    reInitDevicesPckt.pcktLen = REINIT_DEVICES_PCKT_LEN;
    reInitDevicesPckt.cmdCode = RST_DEVICES;
    reInitDevicesPckt.devices = packetBuffer.data[1];
    reInitDevicesPckt.checksum = packetBuffer.checksum;

    // Send cmd to PCU board
    sendCmd(CN41_A2_uart, (uint8_t*)&reInitDevicesPckt, sizeof(reInitDevicesPckt));
    // Send cmd to BMU board
    sendCmd(CN58_A1_uart, (uint8_t*)&reInitDevicesPckt, sizeof(reInitDevicesPckt));

    // Do something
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
        // Send ReInit to PCU ADC128
    } else {    }
    if (packetBuffer.data[1] & (1 << 7) == 1) {
        adc128Init(adc128_0);
        adc128Init(adc128_1);
        adc128Init(adc128_2);
    } else {    }

    // Echo back the received cmd
    sendCmd(CN59_A3_uart, (uint8_t*)&reInitDevicesPckt, sizeof(reInitDevicesPckt));
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void resetStatistics
(
    void
)
{
    // Prepare packet
    rstStat_t rstStatPckt;
    rstStatPckt.pcktLen = RST_STAT_PCKT_LEN;
    rstStatPckt.cmdCode = RST_COUNTERS;
    rstStatPckt.checksum = packetBuffer.checksum;

    // Send cmd to PCU board
    sendCmd(CN41_A2_uart, (uint8_t*)&rstStatPckt, sizeof(rstStatPckt));
    // Send cmd to BMU board
    sendCmd(CN58_A1_uart, (uint8_t*)&rstStatPckt, sizeof(rstStatPckt));

    // Do something
    initAnalogHkPckt(&analogHkDataPckt);
    initDigitalHkPckt(&digitalHkDataPckt);

    // Echo back the received cmd
    sendCmd(CN59_A3_uart, (uint8_t*)&rstStatPckt, sizeof(rstStatPckt));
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
    setMpptPckt.cmdCode = SET_ALL_MPPT_CHANNELS;
    setMpptPckt.mpptMode = packetBuffer.data[1];
    setMpptPckt.checksum = packetBuffer.checksum;

    // Send cmd to PCU board
    sendCmd(CN41_A2_uart, (uint8_t*)&setMpptPckt, sizeof(setMpptPckt));

    // Echo back the received cmd
    sendCmd(CN59_A3_uart, (uint8_t*)&setMpptPckt, sizeof(setMpptPckt));
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void setSwitchableChannel
(
    void
)
{
    // First, check the battery state to determine the outputs is
    // allowed or not to switch
    if (digitalHkDataPckt.epsMode == BAT_FULL_MODE) {
        enSwitch[0] = digitalHkDataPckt.fullModeEnabledOutputs_Msb;
        enSwitch[1] = digitalHkDataPckt.fullModeEnabledOutputs_Lsb;
    } else if (digitalHkDataPckt.epsMode == BAT_NORMAL_MODE) {
        enSwitch[0] = digitalHkDataPckt.normalModeEnabledOutputs_Msb;
        enSwitch[1] = digitalHkDataPckt.normalModeEnabledOutputs_Lsb;
    } else if (digitalHkDataPckt.epsMode == BAT_SAFE_MODE) {
        enSwitch[0] = digitalHkDataPckt.safeModeEnabledOutputs_Msb;
        enSwitch[1] = digitalHkDataPckt.safeModeEnabledOutputs_Lsb;
    } else if (digitalHkDataPckt.epsMode == BAT_SAFE_CRITICAL) {
        enSwitch[0] = digitalHkDataPckt.criticalModeEnabledOutputs_Msb;
        enSwitch[1] = digitalHkDataPckt.criticalModeEnabledOutputs_Lsb;
    }

    // EN/DIS 3V3 SW1 (CN30, 48)
    if ( ((packetBuffer.data[1] & (1 << 0))&&(enSwitch[0] & (1 << 0))) == 0x01 ) {
        enableSwitchableOutput(CN30_3V3SW1, SWITCH_ON);
        //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0x00);
    } else {
        enableSwitchableOutput(CN30_3V3SW1, SWITCH_OFF);
        //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0x01);
    }

    // EN/DIS 3V3 SW2 (CN30, 50)
    if ( ((packetBuffer.data[1] & (1 << 1))&&(enSwitch[0] & (1 << 1))) == 0x01 ) {
        enableSwitchableOutput(CN30_3V3SW2, SWITCH_ON);
        //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0x10);
    } else {
        enableSwitchableOutput(CN30_3V3SW2, SWITCH_OFF);
        //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0x11);
    }

    // EN/DIS 3V3 SW3 (CN30, 52)
    if ( ((packetBuffer.data[1] & (1 << 2))&&(enSwitch[0] & (1 << 2))) == 0x01 ) {
        enableSwitchableOutput(CN30_3V3SW3, SWITCH_ON); //UCA3TXBUF = 0xAA;
        //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0x20);
    } else {
        enableSwitchableOutput(CN30_3V3SW3, SWITCH_OFF); //UCA3TXBUF = 0xBB;
        //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0x21);
    }
    // EN/DIS 3V3 SW4 (CN37)
    if ( ((packetBuffer.data[1] & (1 << 3))&&(enSwitch[0] & (1 << 3))) == 0x01 ) {
        enableSwitchableOutput(CN37_3V3SW4, SWITCH_ON); //UCA3TXBUF = 0xAA;
        //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0x30);
    } else {
        enableSwitchableOutput(CN37_3V3SW4, SWITCH_OFF); //UCA3TXBUF = 0xBB;
        //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0x31);
    }
    // EN/DIS 5V SW1 (CN30, 47)
    if ( ((packetBuffer.data[1] & (1 << 4))&&(enSwitch[0] & (1 << 4))) == 0x01 ) {
        enableSwitchableOutput(CN30_5VSW1, SWITCH_ON); //UCA3TXBUF = 0xAA;
        //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0x40);
    } else {
        enableSwitchableOutput(CN30_5VSW1, SWITCH_OFF); //UCA3TXBUF = 0xBB;
        //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0x41);
    }
    // EN/DIS 5V SW2 (CN30, 49)
    if ( ((packetBuffer.data[1] & (1 << 5))&&(enSwitch[0] & (1 << 5))) == 0x01 ) {
        enableSwitchableOutput(CN30_5VSW2, SWITCH_ON); //UCA3TXBUF = 0xAA;
        //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0x50);
    } else {
        enableSwitchableOutput(CN30_5VSW2, SWITCH_OFF); //UCA3TXBUF = 0xBB;
        //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0x51);
    }
    // EN/DIS 5V SW3 (CN30, 51)
    if ( ((packetBuffer.data[1] & (1 << 6))&&(enSwitch[0] & (1 << 6))) == 0x01 ) {
        enableSwitchableOutput(CN30_5VSW3, SWITCH_ON); //UCA3TXBUF = 0xAA;
        //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0x60);
    } else {
        enableSwitchableOutput(CN30_5VSW3, SWITCH_OFF); //UCA3TXBUF = 0xBB;
        //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0x61);
    }
    // EN/DIS 5V SW4 (CN38)
    if ( ((packetBuffer.data[1] & (1 << 7))&&(enSwitch[0] & (1 << 7))) == 0x01 ) {
        enableSwitchableOutput(CN38_5VSW4, SWITCH_ON); //UCA3TXBUF = 0xAA;
        //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0x70);
    } else {
        enableSwitchableOutput(CN38_5VSW4, SWITCH_OFF); //UCA3TXBUF = 0xBB;
        //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0x71);
    }
    // EN/DIS 12V SW1 (CN33)
    if ( ((packetBuffer.data[2] & (1 << 0))&&(enSwitch[1] & (1 << 0))) == 0x01 ) {
        enableSwitchableOutput(CN33_12VSW1, SWITCH_ON); //UCA3TXBUF = 0xAA;
        //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0x80);
    } else {
        enableSwitchableOutput(CN33_12VSW1, SWITCH_OFF); //UCA3TXBUF = 0xBB;
        //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0x81);
    }
    // EN/DIS 12V SW2 (CN35)
    if ( ((packetBuffer.data[2] & (1 << 1))&&(enSwitch[1] & (1 << 1))) == 0x01 ) {
        enableSwitchableOutput(CN35_12VSW2, SWITCH_ON); //UCA3TXBUF = 0xAA;
        //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0x90);
    } else {
        enableSwitchableOutput(CN35_12VSW2, SWITCH_OFF); //UCA3TXBUF = 0xBB;
        //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0x91);
    }

    // Prepare packet
    setSwitchableChannel_t setSwitchableChannelPckt;
    setSwitchableChannelPckt.pcktLen = OUTPUT_CHANNEL_PCKT_LEN;
    setSwitchableChannelPckt.cmdCode = SET_OUTPUT_CHANNELS;
    setSwitchableChannelPckt.OutputChannel_Msb = packetBuffer.data[1];
    setSwitchableChannelPckt.OutputChannel_Lsb = packetBuffer.data[2];
    setSwitchableChannelPckt.checksum = packetBuffer.checksum;

    // Echo back the received cmd
    sendCmd(CN59_A3_uart, (uint8_t*)&setSwitchableChannelPckt, sizeof(setSwitchableChannelPckt));
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void setAlwaysonChannel
(
    void
)
{
    // EN/DIS 3V3 ALW1 (CN39)
    if (packetBuffer.data[1] & (1 << 0) == 1) {
        enableAlwaysonOutput(CN39_3V3, SWITCH_ON);
    } else {
        enableAlwaysonOutput(CN39_3V3, SWITCH_OFF);
    }
    // EN/DIS 3V3 ALW2 (CN31)
    if (packetBuffer.data[1] & (1 << 1) == 1) {
        enableAlwaysonOutput(CN31_3V3, SWITCH_ON);
    } else {
        enableAlwaysonOutput(CN31_3V3, SWITCH_OFF);
    }
    // EN/DIS 5V ALW1 (CN36)
    if (packetBuffer.data[1] & (1 << 2) == 1) {
        enableAlwaysonOutput(CN36_5V, SWITCH_ON);
    } else {
        enableAlwaysonOutput(CN36_5V, SWITCH_OFF);
    }
    // EN/DIS 5V ALW2 (CN31)
    if (packetBuffer.data[1] & (1 << 3) == 1) {
        enableAlwaysonOutput(CN31_5V, SWITCH_ON);
    } else {
        enableAlwaysonOutput(CN31_5V, SWITCH_OFF);
    }
    // // EN/DIS 12V SW1 (CN33/CN35)
    if (packetBuffer.data[1] & (1 << 4) == 1) {
        enableAlwaysonOutput(CN33CN35_12V, SWITCH_ON);
    } else {
        enableAlwaysonOutput(CN33CN35_12V, SWITCH_OFF);
    }
    // EN/DIS VBAT ALW (CN26)
    if (packetBuffer.data[1] & (1 << 5) == 1) {
        enableAlwaysonOutput(CN26_VBAT, SWITCH_ON);
    } else {
        enableAlwaysonOutput(CN26_VBAT, SWITCH_OFF);
    }
    // EN/DIS VBAT ALW (CN31)
    if (packetBuffer.data[1] & (1 << 6) == 1) {
        enableAlwaysonOutput(CN31_VBAT, SWITCH_ON);
    } else {
        enableAlwaysonOutput(CN31_VBAT, SWITCH_OFF);
    }

    // Prepare packet
    setAlwaysonChannel_t setAlwaysonChannelPckt;
    setAlwaysonChannelPckt.pcktLen = OUTPUT_CHANNEL_PCKT_LEN;
    setAlwaysonChannelPckt.cmdCode = SET_BUS_CHANNELS;
    setAlwaysonChannelPckt.AlwaysonChannel = packetBuffer.data[1];
    setAlwaysonChannelPckt.checksum = packetBuffer.checksum;

    // Echo back the received cmd
    sendCmd(CN59_A3_uart, (uint8_t*)&setAlwaysonChannelPckt, sizeof(setAlwaysonChannelPckt));
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void setOutputFullModeConfig
(
    void
)
{
    // Allocate the received data
    digitalHkDataPckt.fullModeEnabledOutputs_Msb = packetBuffer.data[1];
    digitalHkDataPckt.fullModeEnabledOutputs_Lsb = packetBuffer.data[2];

    // Prepare packet
    outputFullMode_t setOutputFullModePckt;
    setOutputFullModePckt.pcktLen = OUTPUT_FULL_MODE_PCKT_LEN;
    setOutputFullModePckt.cmdCode = FULL_OUTPUT_STATES;
    setOutputFullModePckt.outputFullMode_Msb = packetBuffer.data[1];
    setOutputFullModePckt.outputFullMode_Lsb = packetBuffer.data[2];
    setOutputFullModePckt.checksum = packetBuffer.checksum;

    // Echo back the received cmd
    sendCmd(CN59_A3_uart, (uint8_t*)&setOutputFullModePckt, sizeof(setOutputFullModePckt));
};

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void setOutputNormalModeConfig
(
    void
)
{
    // Allocate the received data
    digitalHkDataPckt.normalModeEnabledOutputs_Msb = packetBuffer.data[1];
    digitalHkDataPckt.normalModeEnabledOutputs_Lsb = packetBuffer.data[2];

    // Prepare packet
    outputNormalMode_t setOutputNormalModePckt;
    setOutputNormalModePckt.pcktLen = OUTPUT_NORMAL_MODE_PCKT_LEN;
    setOutputNormalModePckt.cmdCode = NORMAL_OUTPUT_STATES;
    setOutputNormalModePckt.OutputNormalMode_Msb = packetBuffer.data[1];
    setOutputNormalModePckt.OutputNormalMode_Lsb = packetBuffer.data[2];
    setOutputNormalModePckt.checksum = packetBuffer.checksum;

    // Echo back the received cmd
    sendCmd(CN59_A3_uart, (uint8_t*)&setOutputNormalModePckt, sizeof(setOutputNormalModePckt));
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void setOutputSafeModeConfig
(
    void
)
{
    // Allocate the received data
    digitalHkDataPckt.safeModeEnabledOutputs_Msb = packetBuffer.data[1];
    digitalHkDataPckt.safeModeEnabledOutputs_Lsb = packetBuffer.data[2];

    // Prepare packet
    outputSafeMode_t setOutputSafeModePckt;
    setOutputSafeModePckt.pcktLen = OUTPUT_SAFE_MODE_PCKT_LEN;
    setOutputSafeModePckt.cmdCode = SAFE_OUTPUT_STATES;
    setOutputSafeModePckt.OutputSafeMode_Msb = packetBuffer.data[1];
    setOutputSafeModePckt.OutputSafeMode_Lsb = packetBuffer.data[2];
    setOutputSafeModePckt.checksum = packetBuffer.checksum;

    // Echo back the received cmd
    sendCmd(CN59_A3_uart, (uint8_t*)&setOutputSafeModePckt, sizeof(setOutputSafeModePckt));
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void setOutputCriticalModeConfig
(
    void
)
{
    // Allocate the received data
    digitalHkDataPckt.criticalModeEnabledOutputs_Msb = packetBuffer.data[1];
    digitalHkDataPckt.criticalModeEnabledOutputs_Lsb = packetBuffer.data[2];

    // Prepare packet
    outputCriticalMode_t setOutputCriticalModePckt;
    setOutputCriticalModePckt.pcktLen = OUTPUT_CRITICAL_MODE_PCKT_LEN;
    setOutputCriticalModePckt.cmdCode = CRITICAL_OUTPUT_STATES;
    setOutputCriticalModePckt.OutputCriticalMode_Msb = packetBuffer.data[1];
    setOutputCriticalModePckt.OutputCriticalMode_Lsb = packetBuffer.data[2];
    setOutputCriticalModePckt.checksum = packetBuffer.checksum;

    // Echo back the received cmd
    sendCmd(CN59_A3_uart, (uint8_t*)&setOutputCriticalModePckt, sizeof(setOutputCriticalModePckt));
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
    // Prepare the cmd packet
    uint8_t getAdcCmd[3] = {0x01, 0xE0, 0x00};
    // Send cmd to PCU board
    sendCmd(CN41_A2_uart, (uint8_t*)&getAdcCmd, sizeof(getAdcCmd));
    // Send cmd to BMU board
    sendCmd(CN58_A1_uart, (uint8_t*)&getAdcCmd, sizeof(getAdcCmd));

    // Prepare the soh packet
    analogHkDataPckt.pcktLen = ANALOG_HK_PCKT_LEN;
    analogHkDataPckt.cmdCode = GET_ANALOG_ADC;
    analogHkDataPckt.checksum = packetBuffer.checksum;

    // Do something
    getAllAdcData();
    // Get all PCU SOH data packet, and place them into PDU SOH data packet.
    //memcpy(&analogHkDataPckt.spx_voltage_Msb, &pcuPacketBuffer.data[1], 24);
    // Get all BMUU SOH data packet, and place them into PDU SOH data packet.
    // memcpy

    // Send the data back to OBC or PC
    sendCmd(CN59_A3_uart, (uint8_t*)&analogHkDataPckt, sizeof(analogHkData_t));
    //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, sizeof(analogHkData_t));

    wait_ms(1500);
    // Before leaving this function, clean up all data.
    //initAnalogHkPckt(&analogHkDataPckt);
    //initPcuPacket(&pcuPacketBuffer);

    I2C_Slave_ProcessAsohCmd();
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
    // Prepare the cmd packet
    uint8_t getHkCmd[3] = {0x01, 0xE1, 0x00};
    // Send cmd to PCU board
    sendCmd(CN41_A2_uart, (uint8_t*)&getHkCmd, sizeof(getHkCmd));
    // Send cmd to BMU board
    sendCmd(CN58_A1_uart, (uint8_t*)&getHkCmd, sizeof(getHkCmd));

    // Prepare the soh packet
    digitalHkDataPckt.pcktLen = DIGITAL_HK_PCKT_LEN;
    digitalHkDataPckt.cmdCode = GET_DIGITAL_HOUSEKEEPING;
    digitalHkDataPckt.checksum = packetBuffer.checksum;

    // Do something
    // memcpy
    // memcpy

    wait_ms(1000);
    // Send the data back to OBC or PC
    sendCmd(CN59_A3_uart, (uint8_t*)&digitalHkDataPckt, sizeof(digitalHkDataPckt));

    // Before leaving this function, clean up all data.
    //initDigitalHkPckt(&digitalHkDataPckt);
}
