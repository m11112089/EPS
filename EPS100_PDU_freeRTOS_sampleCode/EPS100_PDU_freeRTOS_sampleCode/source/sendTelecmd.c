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

#pragma PERSISTENT( pduConfig )
configData_t pduConfig = {CONFIG_DATA_PCKT_LEN,
                          GET_EPS_CONFIG,
                          0x00, 0x00, 0x00, 0x00,
                          0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                          DEFAULT_NRML_MODE_VOLT_THRESHOLD_MSB,
                          DEFAULT_NRML_MODE_VOLT_THRESHOLD_LSB,
                          DEFAULT_SAFE_MODE_VOLT_THRESHOLD_MSB,
                          DEFAULT_SAFE_MODE_VOLT_THRESHOLD_LSB,
                          DEFAULT_CRTC_MODE_VOLT_THRESHOLD_MSB,
                          DEFAULT_CRTC_MODE_VOLT_THRESHOLD_LSB,
                          0x00,
                          0x00,
                          DEFAULT_FULL_MODE_CONFIG_MSB,
                          DEFAULT_FULL_MODE_CONFIG_LSB,
                          DEFAULT_NRML_MODE_CONFIG_MSB,
                          DEFAULT_NRML_MODE_CONFIG_LSB,
                          DEFAULT_SAFE_MODE_CONFIG_MSB,
                          DEFAULT_SAFE_MODE_CONFIG_LSB,
                          DEFAULT_CRTC_MODE_CONFIG_MSB,
                          DEFAULT_CRTC_MODE_CONFIG_LSB,
                          DEFAULT_INIT_MODE_CONFIG_MSB,
                          DEFAULT_INIT_MODE_CONFIG_LSB,
                         };

#pragma PERSISTENT( epsVersion )
epsVersion_t epsVersion = {EPS_VERSION_PCKT_LEN,
                           GET_EPS_VERSION,
                           0x01,
                           0x01,
                          };

#pragma PERSISTENT( enSwitch )
uint8_t enSwitch[2] = {0x00};

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
uint8_t sendData
(
    uint8_t uartPort,
    uint8_t* pcktData,
    uint8_t pcktLen
)
{
    uint8_t index;
    pcktData[pcktLen-1] = 0x00;  // Ensure that the initial checksum value is 0
    for (index = 0; index < pcktLen - 1; index++) {
        pcktData[pcktLen-1] ^= pcktData[index];
    }
    uartTransmitData(uartPort, (uint8_t*)pcktData, pcktLen);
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
    uint8_t rstCmdPckt[3] = {0x01, 0xA1, 0xA0};

    // Send cmd to PCU board (via CN41) and to BMU board (via CN58)
    sendData(CN41_A2_uart, (uint8_t*)&rstCmdPckt, sizeof(rstCmdPckt));
    sendData(CN58_A1_uart, (uint8_t*)&rstCmdPckt, sizeof(rstCmdPckt));

    // Exe
    //PMMCTL0 = PMMPW | PMMSWPOR;
    //printk("RST Cmd\n");

    // Validation
    // TBD
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void clearHkCmd
(
    void
)
{
    // Prepare packet
    uint8_t clearHkCmdPckt[3] = {0x01, 0xB0, 0xB1};

    // Send cmd to PCU board (via CN41) and to BMU board (via CN58)
    sendData(CN41_A2_uart, (uint8_t*)&clearHkCmdPckt, sizeof(clearHkCmdPckt));
    sendData(CN58_A1_uart, (uint8_t*)&clearHkCmdPckt, sizeof(clearHkCmdPckt));

    // Exe
    initAnalogHkPckt(&analogHkDataPckt);
    initDigitalHkPckt(&digitalHkDataPckt);
    //printk("Clear HK Cmd\n");

    // Validation
    // TBD
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void restoreConfig
(
    void
)
{
    // Prepare the cmd packet
    uint8_t restoreConfig[3] = {0x01, 0xB1, 0xB0};

    // Send cmd to PCU board (via CN41) and to BMU board (via CN58)
    sendData(CN41_A2_uart, (uint8_t*)&restoreConfig, sizeof(restoreConfig));
    sendData(CN58_A1_uart, (uint8_t*)&restoreConfig, sizeof(restoreConfig));

    // Exe
    pduConfig.nrmlModeVoltageThreshold_Msb = DEFAULT_NRML_MODE_VOLT_THRESHOLD_MSB;
    pduConfig.nrmlModeVoltageThreshold_Lsb = DEFAULT_NRML_MODE_VOLT_THRESHOLD_LSB;
    pduConfig.safeModeVoltageThreshold_Msb = DEFAULT_SAFE_MODE_VOLT_THRESHOLD_MSB;
    pduConfig.safeModeVoltageThreshold_Lsb = DEFAULT_SAFE_MODE_VOLT_THRESHOLD_LSB;
    pduConfig.crtcModeVoltageThreshold_Msb = DEFAULT_CRTC_MODE_VOLT_THRESHOLD_MSB;
    pduConfig.crtcModeVoltageThreshold_Lsb = DEFAULT_CRTC_MODE_VOLT_THRESHOLD_LSB;

    pduConfig.fullModeOutputConfig_Msb = DEFAULT_FULL_MODE_CONFIG_MSB;
    pduConfig.fullModeOutputConfig_Lsb = DEFAULT_FULL_MODE_CONFIG_LSB;
    pduConfig.nrmlModeOutputConfig_Msb = DEFAULT_NRML_MODE_CONFIG_MSB;
    pduConfig.nrmlModeOutputConfig_Lsb = DEFAULT_NRML_MODE_CONFIG_LSB;
    pduConfig.safeModeOutputConfig_Msb = DEFAULT_SAFE_MODE_CONFIG_MSB;
    pduConfig.safeModeOutputConfig_Lsb = DEFAULT_SAFE_MODE_CONFIG_LSB;
    pduConfig.ctrcModeOutputConfig_Msb = DEFAULT_CRTC_MODE_CONFIG_MSB;
    pduConfig.ctrcModeOutputConfig_Lsb = DEFAULT_CRTC_MODE_CONFIG_LSB;
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void setHeaterCmd
(
    void
)
{
    // Prepare packet
    setHeaterCmd_t setHeaterPckt;
    setHeaterPckt.pcktLen = SET_HEATER_PCKT_LEN;
    setHeaterPckt.cmdCode = SET_BAT_HEATER;
    setHeaterPckt.targetHeater = packetBuffer.data[1];
    setHeaterPckt.heaterState = packetBuffer.data[2];
    setHeaterPckt.heaterDelay = packetBuffer.data[3];
    setHeaterPckt.checksum = packetBuffer.checksum;

    // Send cmd to BMU board (via CN58)
    sendData(CN59_A3_uart, (uint8_t*)&setHeaterPckt, sizeof(setHeaterCmd_t));

    // Exe
    //printk("Set Heater Cmd\n");

    // Validation
    // TBD
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void setInputCmd
(
    void
)
{
    // Prepare packet
    setInputCmd_t setInputPckt;
    setInputPckt.pcktLen = SET_HEATER_PCKT_LEN;
    setInputPckt.cmdCode = SET_BAT_HEATER;
    setInputPckt.targetInput = packetBuffer.data[1];
    setInputPckt.inputState = packetBuffer.data[2];
    setInputPckt.inputDelay = packetBuffer.data[3];
    setInputPckt.checksum = packetBuffer.checksum;

    // Send cmd to PCU board (via CN41)
    sendData(CN41_A2_uart, (uint8_t*)&setInputPckt, sizeof(setInputCmd_t));

    // Exe
    //printk("Set Input Cmd\n");

    // Validation
    // TBD
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void setAllOutputCmd
(
    void
)
{
    // Check the battery state to determine the outputs is allowed to switch.
    if (digitalHkDataPckt.epsMode == FULL_MODE) {
        enSwitch[0] = pduConfig.fullModeOutputConfig_Msb;
        enSwitch[1] = pduConfig.fullModeOutputConfig_Lsb;
    } else if (digitalHkDataPckt.epsMode == NORMAL_MODE) {
        enSwitch[0] = pduConfig.nrmlModeOutputConfig_Msb;
        enSwitch[1] = pduConfig.nrmlModeOutputConfig_Lsb;
    } else if (digitalHkDataPckt.epsMode == SAFE_MODE) {
        enSwitch[0] = pduConfig.safeModeOutputConfig_Msb;
        enSwitch[1] = pduConfig.safeModeOutputConfig_Lsb;
    } else if (digitalHkDataPckt.epsMode == CRITICAL_MODE) {
        enSwitch[0] = pduConfig.ctrcModeOutputConfig_Msb;
        enSwitch[1] = pduConfig.ctrcModeOutputConfig_Lsb;
    } else if (digitalHkDataPckt.epsMode == INIT_MODE) {
        enSwitch[0] = pduConfig.initModeOutputConfig_Msb;
        enSwitch[1] = pduConfig.initModeOutputConfig_Lsb;
    }

    // EN/DIS 3V3 SW1 (CN30.48)
    if ( ((packetBuffer.data[1] & (1 << 7))&&(enSwitch[0] & (1 << 7))) == 0x01 ) {
        enableSwitchableOutput(CN30_3V3SW1, SWITCH_ON);
    } else {
        enableSwitchableOutput(CN30_3V3SW1, SWITCH_OFF);
    }
    // EN/DIS 3V3 SW2 (CN30.50)
    if ( ((packetBuffer.data[1] & (1 << 6))&&(enSwitch[0] & (1 << 6))) == 0x01 ) {
        enableSwitchableOutput(CN30_3V3SW2, SWITCH_ON);
    } else {
        enableSwitchableOutput(CN30_3V3SW2, SWITCH_OFF);
    }
    // EN/DIS 3V3 SW3 (CN30.52)
    if ( ((packetBuffer.data[1] & (1 << 5))&&(enSwitch[0] & (1 << 5))) == 0x01 ) {
        enableSwitchableOutput(CN30_3V3SW3, SWITCH_ON);
    } else {
        enableSwitchableOutput(CN30_3V3SW3, SWITCH_OFF);
    }
    // EN/DIS 3V3 SW4 (CN37)
    if ( ((packetBuffer.data[1] & (1 << 4))&&(enSwitch[0] & (1 << 4))) == 0x01 ) {
        enableSwitchableOutput(CN37_3V3SW4, SWITCH_ON);
    } else {
        enableSwitchableOutput(CN37_3V3SW4, SWITCH_OFF);
    }
    // EN/DIS 5V SW1 (CN30.47)
    if ( ((packetBuffer.data[1] & (1 << 3))&&(enSwitch[0] & (1 << 3))) == 0x01 ) {
        enableSwitchableOutput(CN30_5VSW1, SWITCH_ON);
    } else {
        enableSwitchableOutput(CN30_5VSW1, SWITCH_OFF);
    }
    // EN/DIS 5V SW2 (CN30.49)
    if ( ((packetBuffer.data[1] & (1 << 2))&&(enSwitch[0] & (1 << 2))) == 0x01 ) {
        enableSwitchableOutput(CN30_5VSW2, SWITCH_ON);
    } else {
        enableSwitchableOutput(CN30_5VSW2, SWITCH_OFF);
    }
    // EN/DIS 5V SW3 (CN30.51)
    if ( ((packetBuffer.data[1] & (1 << 1))&&(enSwitch[0] & (1 << 1))) == 0x01 ) {
        enableSwitchableOutput(CN30_5VSW3, SWITCH_ON);
    } else {
        enableSwitchableOutput(CN30_5VSW3, SWITCH_OFF);
    }
    // EN/DIS 5V SW4 (CN38)
    if ( ((packetBuffer.data[1] & (1 << 0))&&(enSwitch[0] & (1 << 0))) == 0x01 ) {
        enableSwitchableOutput(CN38_5VSW4, SWITCH_ON);
    } else {
        enableSwitchableOutput(CN38_5VSW4, SWITCH_OFF);
    }
    // EN/DIS 12V SW1 (CN33)
    if ( ((packetBuffer.data[2] & (1 << 7))&&(enSwitch[1] & (1 << 7))) == 0x01 ) {
        enableSwitchableOutput(CN33_12VSW1, SWITCH_ON);
    } else {
        enableSwitchableOutput(CN33_12VSW1, SWITCH_OFF);
    }
    // EN/DIS 12V SW2 (CN35)
    if ( ((packetBuffer.data[2] & (1 << 6))&&(enSwitch[1] & (1 << 6))) == 0x01 ) {
        enableSwitchableOutput(CN35_12VSW2, SWITCH_ON);
    } else {
        enableSwitchableOutput(CN35_12VSW2, SWITCH_OFF);
    }
    // EN/DIS 3V3 Alw1 (CN39)
    if ( ((packetBuffer.data[2] & (1 << 5))&&(enSwitch[1] & (1 << 5))) == 0x01 ) {
        enableAlwaysonOutput(CN39_3V3, SWITCH_ON);
    } else {
        enableAlwaysonOutput(CN39_3V3, SWITCH_OFF);
    }
    // EN/DIS 3V3 Alw2 (CN31.27/28)
    if ( ((packetBuffer.data[2] & (1 << 4))&&(enSwitch[1] & (1 << 4))) == 0x01 ) {
        enableAlwaysonOutput(CN31_3V3, SWITCH_ON);
    } else {
        enableAlwaysonOutput(CN31_3V3, SWITCH_OFF);
    }
    // EN/DIS 5V Alw1 (CN36)
    if ( ((packetBuffer.data[2] & (1 << 3))&&(enSwitch[1] & (1 << 3))) == 0x01 ) {
        enableAlwaysonOutput(CN36_5V, SWITCH_ON);
    } else {
        enableAlwaysonOutput(CN36_5V, SWITCH_OFF);
    }
    // EN/DIS 5V Alw2 (CN31.25/26)
    if ( ((packetBuffer.data[2] & (1 << 2))&&(enSwitch[1] & (1 << 2))) == 0x01 ) {
        enableAlwaysonOutput(CN31_5V, SWITCH_ON);
    } else {
        enableAlwaysonOutput(CN31_5V, SWITCH_OFF);
    }
    // EN/DIS Unreg Alw1 (CN26)
    if ( ((packetBuffer.data[2] & (1 << 1))&&(enSwitch[1] & (1 << 1))) == 0x01 ) {
        enableAlwaysonOutput(CN26_VBAT, SWITCH_ON);
    } else {
        enableAlwaysonOutput(CN26_VBAT, SWITCH_OFF);
    }
    // EN/DIS Unreg Alw2 (CN31.45/46)
    if ( ((packetBuffer.data[2] & (1 << 0))&&(enSwitch[1] & (1 << 0))) == 0x01 ) {
        enableAlwaysonOutput(CN31_VBAT, SWITCH_ON);
    } else {
        enableAlwaysonOutput(CN31_VBAT, SWITCH_OFF);
    }
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void setOutputCmd
(
    void
)
{
    //printk("Set target output channels\n");
}

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
void setSohPeriod
(
    void
)
{
    // Prepare packet
    setSohTimer_t setSohTimerPckt;
    setSohTimerPckt.pcktLen = SET_SOH_TIMER_LEN;
    setSohTimerPckt.cmdCode = SET_SOH_PERIOD;
    setSohTimerPckt.sohPeriod = packetBuffer.data[1];
    setSohTimerPckt.checksum = packetBuffer.checksum;

    // Send cmd to PCU board (via CN41) and to BMU board (via CN58)
    sendData(CN41_A2_uart, (uint8_t*)&setSohTimerPckt, sizeof(setSohTimer_t));
    sendData(CN58_A1_uart, (uint8_t*)&setSohTimerPckt, sizeof(setSohTimer_t));

    // Configure timer for SOH
    // TBD

    // Prepare and send packet
    //printk("Set SOH Period\n");
}

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
void setHeaterConfig
(
    void
)
{
    // Prepare packet
    heaterConfig_t heaterConfigPckt;
    heaterConfigPckt.pcktLen = HEATER_CONFIG_PCKT_LEN;
    heaterConfigPckt.cmdCode = SET_BAT_HEATER_CONFIG;
    heaterConfigPckt.heaterConfig = packetBuffer.data[1];
    heaterConfigPckt.minTempHeaterActivation_Msb = packetBuffer.data[2];
    heaterConfigPckt.minTempHeaterActivation_Lsb = packetBuffer.data[3];
    heaterConfigPckt.maxTempHeaterDeactivation_Msb = packetBuffer.data[4];
    heaterConfigPckt.maxTempHeaterDeactivation_Lsb = packetBuffer.data[5];
    heaterConfigPckt.checksum = packetBuffer.checksum;

    // Send cmd to BMU board (via CN58)
    sendData(CN58_A1_uart, (uint8_t*)&heaterConfigPckt, sizeof(heaterConfig_t));

    // Exe
    //printk("Set Heater Config\n");
}

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
void setOperationalMode
(
    void
)
{
    // Update PDU configuration
    pduConfig.nrmlModeVoltageThreshold_Msb = packetBuffer.data[1];
    pduConfig.nrmlModeVoltageThreshold_Lsb = packetBuffer.data[2];
    pduConfig.safeModeVoltageThreshold_Msb = packetBuffer.data[3];
    pduConfig.safeModeVoltageThreshold_Lsb = packetBuffer.data[4];
    pduConfig.crtcModeVoltageThreshold_Msb = packetBuffer.data[5];
    pduConfig.crtcModeVoltageThreshold_Lsb = packetBuffer.data[6];

    pduConfig.fullModeOutputConfig_Msb = packetBuffer.data[9];
    pduConfig.fullModeOutputConfig_Lsb = packetBuffer.data[10];
    pduConfig.nrmlModeOutputConfig_Msb = packetBuffer.data[11];
    pduConfig.nrmlModeOutputConfig_Lsb = packetBuffer.data[12];
    pduConfig.safeModeOutputConfig_Msb = packetBuffer.data[13];
    pduConfig.safeModeOutputConfig_Lsb = packetBuffer.data[14];
    pduConfig.ctrcModeOutputConfig_Msb = packetBuffer.data[15];
    pduConfig.ctrcModeOutputConfig_Lsb = packetBuffer.data[16];

    // Exe
    //printk("Set op modes \n");
}

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
void setChargingConfig
(
    void
)
{
    // Prepare packet
    chgConfig_t chgConfigPckt;
    chgConfigPckt.pcktLen = CHG_CONFIG_PCKT_LEN;
    chgConfigPckt.cmdCode = SET_CHG_CONFIG;
    chgConfigPckt.inChannel_Msb = packetBuffer.data[1];
    chgConfigPckt.inChannel_Lsb = packetBuffer.data[2];
    chgConfigPckt.powerSource = packetBuffer.data[3];
    chgConfigPckt.chargerConfig = packetBuffer.data[4];

    chgConfigPckt.charger1CurrentLim_Msb = packetBuffer.data[5];
    chgConfigPckt.charger1CurrentLim_Lsb = packetBuffer.data[6];
    chgConfigPckt.charger2CurrentLim_Msb = packetBuffer.data[7];
    chgConfigPckt.charger2CurrentLim_Lsb = packetBuffer.data[8];
    chgConfigPckt.charger3CurrentLim_Msb = packetBuffer.data[9];
    chgConfigPckt.charger3CurrentLim_Lsb = packetBuffer.data[10];

    // Send cmd to BMU board (via CN58)
    sendData(CN58_A1_uart, (uint8_t*)&chgConfigPckt, sizeof(chgConfig_t));

    // Exe
    //printk("Set Heater Config\n");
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
    // Send cmd to PCU and BMU boards
    sendData(CN41_A2_uart, (uint8_t*)&getAdcCmd, sizeof(getAdcCmd));
    sendData(CN58_A1_uart, (uint8_t*)&getAdcCmd, sizeof(getAdcCmd));

    // Prepare the soh packet
    analogHkDataPckt.pcktLen = ANALOG_HK_PCKT_LEN;
    analogHkDataPckt.cmdCode = GET_ANALOG_ADC;
    analogHkDataPckt.checksum = packetBuffer.checksum;

    // Do something

    //getAllAdcData();

    // Get all PCU SOH data packet, and place them into PDU SOH data packet.
    //memcpy(&analogHkDataPckt.spx_voltage_Msb, &pcuPacketBuffer.data[1], 24);

    // print
    //printk("Send adc\n");

    vTaskDelay(50);

    //if ( xSohSem != NULL) {
    //    if ( xSemaphoreTake( xSohSem, portMAX_DELAY ) == pdTRUE) {
            // Send the data back to OBC or PC
            sendData(CN59_A3_uart, (uint8_t*)&analogHkDataPckt, sizeof(analogHkData_t));
    //        xSemaphoreGive( xSohSem);
    //    }
    //}

    // Before leaving this function, clean up all data.
    //initAnalogHkPckt(&analogHkDataPckt);
    //initPcuPacket(&pcuPacketBuffer);

    //I2C_Slave_ProcessAsohCmd();

    //printk("OK\n");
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
void getDigitalHkdata
(
    void
)
{
    // Prepare the cmd packet
    uint8_t getHkCmd[3] = {0x01, 0xE1, 0x00};

    // Send cmd to PCU board (via CN41) and to BMU board (via CN58)
    //sendData(CN41_A2_uart, (uint8_t*)&getHkCmd, sizeof(getHkCmd));
    sendData(CN58_A1_uart, (uint8_t*)&getHkCmd, sizeof(getHkCmd));

    // Prepare the soh packet
    digitalHkDataPckt.pcktLen = DIGITAL_HK_PCKT_LEN;
    digitalHkDataPckt.cmdCode = GET_DIGITAL_HK;
    digitalHkDataPckt.checksum = packetBuffer.checksum;

    vTaskDelay(500);
    // Send the data back to OBC or PC
    sendData(CN59_A3_uart, (uint8_t*)&digitalHkDataPckt, sizeof(digitalHkData_t));

    // Before leaving this function, clean up all data.
    //initDigitalHkPckt(&digitalHkDataPckt);
}

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
void getConfigData
(
    void
)
{
    // Prepare the cmd packet
    uint8_t getConfig[3] = {0x01, 0xE2, 0x00};

    // Send cmd to PCU board (via CN41) and to BMU board (via CN58)
    sendData(CN41_A2_uart, (uint8_t*)&getConfig, sizeof(getConfig));
    sendData(CN58_A1_uart, (uint8_t*)&getConfig, sizeof(getConfig));

    // Prepare packet
    pduConfig.pcktLen = CONFIG_DATA_PCKT_LEN;
    pduConfig.cmdCode = GET_EPS_CONFIG;

    vTaskDelay(500);

    sendData(CN59_A3_uart, (uint8_t*)&pduConfig, sizeof(configData_t));
    // print
    //printk("Send EPS Config\n");
}

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
void getVersion
(
    void
)
{
    // Send version to OBC
    uint8_t epsVersion[5] = {0x03, 0xE3, 0x01, 0x01, 0xE0};
    sendData(CN59_A3_uart, (uint8_t*)&epsVersion, sizeof(epsVersion));

    // print
    //printk("Send EPS version\n");
}
