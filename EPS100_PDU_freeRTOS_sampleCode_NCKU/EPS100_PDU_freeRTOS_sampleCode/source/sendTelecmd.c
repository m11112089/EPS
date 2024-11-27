/**
 * ************************************************************************
 * 
 * @file sendTelecmd.c
 * @brief This file contains the implementation of the UART debug utility.
 * @details For the use of functions, please also see sendTelecmd.h.
 * @author bensh / Wayne Lee
 * @date 2024-08-16 (Created: 2023-11-14)
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */
// List of Includes
#include "source/sendTelecmd.h"
#include "liscoDriver/msp430_uart.h"



// ****************************************************************************

#pragma PERSISTENT(restartCount)//For the restart count
uint8_t restartCount = 0;


#pragma PERSISTENT( analogHkDataPckt )
analogHkData_t analogHkDataPckt = {0x00};

#pragma PERSISTENT( digitalHkDataPckt )
digitalHkData_t digitalHkDataPckt = {0x00};

#pragma PERSISTENT( pduConfig )
configData_t pduConfig = {CONFIG_DATA_PCKT_LEN,                     /* packet length */
                          GET_EPS_CONFIG,                           /* execution code */
                          0x00, 0x00,                               /* input power configuration */
                          0x00,                                     /* power source configuration */
                          0x00,                                     /* charging algorithm configuration*/
                          0x00, 0x00,                               /* #1 charging current limit */
                          0x00, 0x00,                               /* #2 charging current limit */
                          0x00, 0x00,                               /* #3 charging current limit */
                          0x00,                                     /* heater control configuration */
                          0x00, 0x00,                               /* heater activation threshold temperature */
                          0x00, 0x00,                               /* heater activation threshold temperature */
                          DEFAULT_NRML_MODE_VOLT_THRESHOLD_MSB,     /* 0x3C */
                          DEFAULT_NRML_MODE_VOLT_THRESHOLD_LSB,     /* 0xF0 */
                          DEFAULT_SAFE_MODE_VOLT_THRESHOLD_MSB,     /* 0x35 */
                          DEFAULT_SAFE_MODE_VOLT_THRESHOLD_LSB,     /* 0x20 */
                          DEFAULT_CRTC_MODE_VOLT_THRESHOLD_MSB,     /* 0x2D */
                          DEFAULT_CRTC_MODE_VOLT_THRESHOLD_LSB,     /* 0x50 */
                          0x00, 0x00,                               /* reserved */
                          DEFAULT_FULL_MODE_CONFIG_MSB,             /* 0xFF */
                          DEFAULT_FULL_MODE_CONFIG_LSB,             /* 0xFF */
                          DEFAULT_NRML_MODE_CONFIG_MSB,             /* 0xFF */
                          DEFAULT_NRML_MODE_CONFIG_LSB,             /* 0xFF */
                          DEFAULT_SAFE_MODE_CONFIG_MSB,             /* 0x00 */
                          DEFAULT_SAFE_MODE_CONFIG_LSB,             /* 0x3C */
                          DEFAULT_CRTC_MODE_CONFIG_MSB,             /* 0x00 */
                          DEFAULT_CRTC_MODE_CONFIG_LSB,             /* 0x3C */
                          DEFAULT_INIT_MODE_CONFIG_MSB,             /* 0x00 */
                          DEFAULT_INIT_MODE_CONFIG_LSB,             /* 0x3C */
                         };

#pragma PERSISTENT( epsVersion )
epsVersion_t epsVersion = {EPS_VERSION_PCKT_LEN,
                           GET_EPS_VERSION,
                           0x01,
                           0x01,
                          };

#pragma PERSISTENT( enSwitch )
uint8_t enSwitch[2] = {0x00};

// Temporary variable for SOH interval
extern uint8_t soh_interval;

// for the use of delay actions
callbackfunction_t action_command[TIMER_BUFFER_SIZE];
uint8_t free_action_command_index = 0;

// List of Functions
void sendData(
    uart_Base_Address_t uartPort,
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

void resetCmd(void)
{
    // Prepare packet
    uint8_t rstCmdPckt[3] = {0x01, 0xA1, 0xA0};

    // Send cmd to PCU board (via CN41) and to BMU board (via CN58)
    sendData(CN41_A2_uart, (uint8_t*)&rstCmdPckt, sizeof(rstCmdPckt));
    sendData(CN58_A1_uart, (uint8_t*)&rstCmdPckt, sizeof(rstCmdPckt));

    // Record the last boot reason
    digitalHkDataPckt.lastBootReason = 0b11000000; // software reset command code (1100_0000)

    // Wait for the command to be sent to complete
    wait_ms(10);

    // Software reboot
    // PMM = Power Management Module
    // PMM Password | PMM Software Power-On Reset
    PMMCTL0 = PMMPW | PMMSWPOR;
    
}

void clearHkCmd(void)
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

void restoreConfig(void)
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

void setHeaterCmd(const uint8_t *buffer_value)
{
    // Prepare packet
    setHeaterCmd_t setHeaterPckt;
    setHeaterPckt.pcktLen = SET_HEATER_PCKT_LEN;
    setHeaterPckt.cmdCode = SET_BAT_HEATER;
    setHeaterPckt.targetHeater = buffer_value[0];
    setHeaterPckt.heaterState = buffer_value[1];
    setHeaterPckt.heaterDelay = buffer_value[2];
    setHeaterPckt.checksum = packetBuffer.checksum;

    // Send cmd to BMU board (via CN58)
    sendData(CN58_A1_uart, (uint8_t*)&setHeaterPckt, sizeof(setHeaterCmd_t));

    // Exe
    //printk("Set Heater Cmd\n");

    // Validation
    // TBD
}

void setInputCmd(const uint8_t *buffer_value)
{
    // Prepare packet
    setInputCmd_t setInputPckt;
    setInputPckt.pcktLen = SET_INPUT_PCKT_LEN;
    setInputPckt.cmdCode = SET_IN_CHANNEL;
    setInputPckt.targetInput = buffer_value[0];
    setInputPckt.inputState = buffer_value[1];
    setInputPckt.inputDelay = buffer_value[2];
    setInputPckt.checksum = 0x00;

    // Send cmd to PCU board (via CN41, checksum is calculated in the function)
    sendData(CN41_A2_uart, (uint8_t*)&setInputPckt, sizeof(setInputCmd_t));

    // Exe
    //printk("Set Input Cmd\n");

    // Validation
    // TBD
}

void setAllOutputCmd(void)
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

void setOutputCmd(const uint8_t *buffer_value)
{
    output_channel_bit_assign_t switch_index = (output_channel_bit_assign_t)buffer_value[0];
    uint8_t switch_onoff = buffer_value[1];
    uint8_t delay_time = buffer_value[2];

    // Determine port
    uint8_t port = 0;
    switch(switch_index) {
        case CN30_P48:
            port = CN30_3V3SW1;
            break;
        case CN30_P50:
            port = CN30_3V3SW2;
            break;
        case CN30_P52:
            port = CN30_3V3SW3;
            break;
        case CN37:
            port = CN37_3V3SW4;
            break;
        case CN30_P47:
            port = CN30_5VSW1;
            break;
        case CN30_P49:
            port = CN30_5VSW2;
            break;
        case CN30_P51:
            port = CN30_5VSW3;
            break;
        case CN38:
            port = CN38_5VSW4;
            break;
        case CN33:
            port = CN33_12VSW1;
            break;
        case CN35:
            port = CN35_12VSW2;
            break;
        case CN39:
            port = CN39_3V3;
            break;
        case CN31_P27P28:
            port = CN31_3V3;
            break;
        case CN36:
            port = CN36_5V;
            break;
        case CN31_P25P26:
            port = CN31_5V;
            break;
        case CN26:
            port = CN26_VBAT;
            break;
        case CN31_P45P46:
            port = CN31_VBAT;
            break;
        default:
            break;
    }

    // Determine action
    uint8_t action;
    if (switch_onoff == 0x80) {
        action = SWITCH_ON;
    } else if (switch_onoff == 0x00) {
        action = SWITCH_OFF;
    }

    // Start action
    if (delay_time == 0) {
        enableSwitchableOutput(port, action);
    } else {
        // Find non-occupied action_command
        while (action_command[free_action_command_index].occupied == 1) {
            free_action_command_index++;
            if (free_action_command_index >= TIMER_BUFFER_SIZE) {
                free_action_command_index -= TIMER_BUFFER_SIZE;
            }
        }

        // Define callback function handler
        if (switch_index > 0x90) {
            action_command[free_action_command_index].pfunc = enableAlwaysonOutput;
        } else {
            action_command[free_action_command_index].pfunc = enableSwitchableOutput;
        }
        action_command[free_action_command_index].channel = port;
        action_command[free_action_command_index].action = action;
        action_command[free_action_command_index].occupied = 1;

        // Create timer handler
        TimerHandle_t xTimer = xTimerCreate("OneShotTimer",                                      // name
                                            pdMS_TO_TICKS(1000*delay_time),                      // delay time
                                            pdFALSE,                                             // one shot
                                            (void *) &(action_command[free_action_command_index]), // feed the input struct
                                            timerCallback);                                      // callback function

        // Move to the next free index
        free_action_command_index++;
        if (free_action_command_index >= TIMER_BUFFER_SIZE) {
            free_action_command_index -= TIMER_BUFFER_SIZE;
        }

        // Run action
        if (xTimer != NULL) xTimerStart(xTimer, 0);
    }
}

void timerCallback(TimerHandle_t xTimer) {
    // Get parameter
    callbackfunction_t *command = (callbackfunction_t *)pvTimerGetTimerID(xTimer);
    // Do action
    if (command->pfunc != NULL) {
        command->pfunc(command->channel, command->action);
    }
    // Release the resource
    command->occupied = 0;
}

void setSohPeriod(const uint8_t *buffer_value)
{
    // Prepare packet
    setSohTimer_t setSohTimerPckt;
    setSohTimerPckt.pcktLen = SET_SOH_TIMER_LEN;
    setSohTimerPckt.cmdCode = SET_SOH_PERIOD;
    setSohTimerPckt.sohPeriod = buffer_value[0];
    setSohTimerPckt.checksum = 0x00;

    // Send cmd to PCU board (via CN41) and to BMU board (via CN58)
    sendData(CN41_A2_uart, (uint8_t*)&setSohTimerPckt, sizeof(setSohTimer_t));
    sendData(CN58_A1_uart, (uint8_t*)&setSohTimerPckt, sizeof(setSohTimer_t));

    // Configure timer for SOH
    soh_interval = buffer_value[0];

    // Prepare and send packet
    //printk("Set SOH Period\n");
}

void setHeaterConfig(const uint8_t *buffer_value)
{
    // Prepare packet
    heaterConfig_t heaterConfigPckt;
    heaterConfigPckt.pcktLen = HEATER_CONFIG_PCKT_LEN;
    heaterConfigPckt.cmdCode = SET_BAT_HEATER_CONFIG;
    heaterConfigPckt.heaterConfig = buffer_value[0];
    heaterConfigPckt.minTempHeaterActivation_Msb = buffer_value[1];
    heaterConfigPckt.minTempHeaterActivation_Lsb = buffer_value[2];
    heaterConfigPckt.maxTempHeaterDeactivation_Msb = buffer_value[3];
    heaterConfigPckt.maxTempHeaterDeactivation_Lsb = buffer_value[4];
    heaterConfigPckt.checksum = packetBuffer.checksum;

    // Send cmd to BMU board (via CN58)
    sendData(CN58_A1_uart, (uint8_t*)&heaterConfigPckt, sizeof(heaterConfig_t));

    // Exe
    //printk("Set Heater Config\n");
}

void setOperationalMode(void)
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

void setChargingConfig(const uint8_t *buffer_value)
{
    // Prepare packet
    chgConfig_t chgConfigPckt;
    chgConfigPckt.pcktLen = CHG_CONFIG_PCKT_LEN;
    chgConfigPckt.cmdCode = SET_CHG_CONFIG;
    chgConfigPckt.inChannel_Msb = buffer_value[0];
    chgConfigPckt.inChannel_Lsb = buffer_value[1];
    chgConfigPckt.powerSource = buffer_value[2];
    chgConfigPckt.chargerConfig = buffer_value[3];

    chgConfigPckt.charger1CurrentLim_Msb = buffer_value[4];
    chgConfigPckt.charger1CurrentLim_Lsb = buffer_value[5];
    chgConfigPckt.charger2CurrentLim_Msb = buffer_value[6];
    chgConfigPckt.charger2CurrentLim_Lsb = buffer_value[7];
    chgConfigPckt.charger3CurrentLim_Msb = buffer_value[8];
    chgConfigPckt.charger3CurrentLim_Lsb = buffer_value[9];

    // Send cmd to PCU board (via CN41) and to BMU board (via CN58)
    sendData(CN41_A2_uart, (uint8_t*)&chgConfigPckt, sizeof(chgConfig_t));
    sendData(CN58_A1_uart, (uint8_t*)&chgConfigPckt, sizeof(chgConfig_t));

    // Exe
    //printk("Set Heater Config\n");
}

void initAnalogHkPckt(analogHkData_t* analogHk)
{
    memset(analogHk, 0x00, sizeof(analogHkData_t));
}



void getAdcData(void)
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

    // Get all PDU ADC data and place them into analogHKDataPckt
    getAllAdcData();

    #if DISPLAY_DEBUG_INFO == 1
        // Print the analog housekeeping data via the defined UART CONSOLE_PORT
        debug_print_analog_housekeeping();
    #endif
}

void initDigitalHkPckt(digitalHkData_t* digitalHk)
{
    memset(digitalHk, 0x00, sizeof(digitalHkData_t));
}

void getDigitalHkdata(void)
{
    // Prepare the cmd packet (the checksum is weird)
    uint8_t getHkCmd[3] = {0x01, 0xE1, 0x00};

    // Send cmd to PCU board (via CN41) and to BMU board (via CN58)
    //sendData(CN41_A2_uart, (uint8_t*)&getHkCmd, sizeof(getHkCmd));
    sendData(CN58_A1_uart, (uint8_t*)&getHkCmd, sizeof(getHkCmd));

    // Prepare the soh packet
    digitalHkDataPckt.pcktLen = DIGITAL_HK_PCKT_LEN;
    digitalHkDataPckt.cmdCode = GET_DIGITAL_HK;
    digitalHkDataPckt.checksum = packetBuffer.checksum;

    vTaskDelay(100);
    // Send the data back to OBC or PC
    // sendData(CN59_A3_uart, (uint8_t*)&digitalHkDataPckt, sizeof(digitalHkData_t));

    // Before leaving this function, clean up all data.
    //initDigitalHkPckt(&digitalHkDataPckt);
}

void getConfigData(void)
{
    // Prepare the cmd packet (the checksum is weird)
    uint8_t getConfig[3] = {0x01, 0xE2, 0x00};

    // Send cmd to PCU board (via CN41) and to BMU board (via CN58)
    sendData(CN41_A2_uart, (uint8_t*)&getConfig, sizeof(getConfig));
    sendData(CN58_A1_uart, (uint8_t*)&getConfig, sizeof(getConfig));

    // Prepare packet
    pduConfig.pcktLen = CONFIG_DATA_PCKT_LEN;
    pduConfig.cmdCode = GET_EPS_CONFIG;

    vTaskDelay(100);

    // Send data to the dubug com port via RS-422
    // sendData(CN59_A3_uart, (uint8_t*)&pduConfig, sizeof(configData_t));
    // print
    //printk("Send EPS Config\n");
}

void getVersion(void)
{
    // Send version to OBC
    uint8_t epsVersion[5] = {0x03, 0xE3, 0x01, 0x01, 0xE0};
    // Send the version to debug UART port
    sendData(CN59_A3_uart, (uint8_t*)&epsVersion, sizeof(epsVersion));
}
