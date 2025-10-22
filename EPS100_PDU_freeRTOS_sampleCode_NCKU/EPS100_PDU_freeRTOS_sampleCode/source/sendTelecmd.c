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
#include "source/global.h"
#include "source/sendTelecmd.h"
#include "liscoDriver/msp430_uart.h"



// ****************************************************************************

#pragma PERSISTENT(restartCount)//For the restart count
uint8_t restartCount = 0;

#pragma PERSISTENT( soft_reset_flag )
uint8_t soft_reset_flag = 0;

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
                           0x02,
                           0x02,
                           0xE0};

#pragma PERSISTENT( enSwitch )
uint8_t enSwitch[2] = {0x00};

// Temporary variable for SOH interval
extern uint8_t soh_interval;

extern soh_status_t soh_status;

// for the use of delay actions
callbackfunction_t action_command[TIMER_BUFFER_SIZE];
uint8_t free_action_command_index = 0;

// List of Functions
uint8_t sendData_buffer[128] = {0};
void sendData(
    uart_BaseAddress_t uartPort,
    uint8_t* pcktData,
    uint8_t pcktLen
)
{
    uint8_t index;
    sendData_buffer[0] = 0x5A; // UART Header
    sendData_buffer[1] = 0xA5; // UART Header
    sendData_buffer[pcktLen+1] = 0x00;
    for (index = 0; index < pcktLen - 1; index++) {
        sendData_buffer[index+2] = pcktData[index];
        sendData_buffer[pcktLen+1] ^= pcktData[index];
    }
    uartTransmitData(uartPort, (uint8_t*)sendData_buffer, pcktLen+2);
}

void resetCmd(void)
{
    // Prepare packet
    uint8_t rstCmdPckt[3] = {0x01, 0xA1, 0xA0};

    // Record the last boot reason
    digitalHkDataPckt.lastBootReason = 0b11000000; // software reset command code (1100_0000)

    // disable TCTM from OBC
    i2c_disable(CN40_B1_I2C);

    // Send cmd to PCU board (via CN41) and to BMU board (via CN58)
    sendData(CN41_A2_UART, (uint8_t*)&rstCmdPckt, sizeof(rstCmdPckt));
    sendData(CN58_A1_UART, (uint8_t*)&rstCmdPckt, sizeof(rstCmdPckt));

    // Wait for the command to be sent to complete
    wait_ms(10);

    // Software reboot
    // PMM = Power Management Module
    // PMM Password | PMM Software Power-On Reset
    // PMMCTL0 = PMMPW | PMMSWPOR; // No longer used since PCU will power off
}

void clearHkCmd(void)
{
    // Prepare packet
    uint8_t clearHkCmdPckt[3] = {0x01, 0xB0, 0xB1};

    // Send cmd to PCU board (via CN41) and to BMU board (via CN58)
    sendData(CN41_A2_UART, (uint8_t*)&clearHkCmdPckt, sizeof(clearHkCmdPckt));
    sendData(CN58_A1_UART, (uint8_t*)&clearHkCmdPckt, sizeof(clearHkCmdPckt));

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
    sendData(CN41_A2_UART, (uint8_t*)&restoreConfig, sizeof(restoreConfig));
    sendData(CN58_A1_UART, (uint8_t*)&restoreConfig, sizeof(restoreConfig));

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
    sendData(CN58_A1_UART, (uint8_t*)&setHeaterPckt, sizeof(setHeaterCmd_t));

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
    sendData(CN41_A2_UART, (uint8_t*)&setInputPckt, sizeof(setInputCmd_t));

    // Exe
    //printk("Set Input Cmd\n");

    // Validation
    // TBD
}

void setAllOutputCmd(const uint8_t *buffer_value)
{
    // Set output from RX data
    uint8_t output_MSB = buffer_value[0];
    uint8_t output_LSB = buffer_value[1];


    // Set mask
    if (pduConfig.outputChannelController == 0x00) {
        enSwitch[0] = 0xFF;
        enSwitch[1] = 0xFF;
    } else {
        switch (digitalHkDataPckt.epsMode) {
            case FULL_MODE:
                enSwitch[0] = pduConfig.fullModeOutputConfig_Msb;
                enSwitch[1] = pduConfig.fullModeOutputConfig_Lsb;
                break;
            case NORMAL_MODE:
                enSwitch[0] = pduConfig.nrmlModeOutputConfig_Msb;
                enSwitch[1] = pduConfig.nrmlModeOutputConfig_Lsb;
                break;
            case SAFE_MODE:
                enSwitch[0] = pduConfig.safeModeOutputConfig_Msb;
                enSwitch[1] = pduConfig.safeModeOutputConfig_Lsb;
                break;
            case CRITICAL_MODE:
                enSwitch[0] = pduConfig.ctrcModeOutputConfig_Msb;
                enSwitch[1] = pduConfig.ctrcModeOutputConfig_Lsb;
                break;
            case INIT_MODE:
                enSwitch[0] = pduConfig.initModeOutputConfig_Msb;
                enSwitch[1] = pduConfig.initModeOutputConfig_Lsb;
                break;
            default:
                enSwitch[0] = 0;
                enSwitch[1] = 0;
                break;
        }
    }

    // 3V3 Switches
    PROCESS_SWITCH(output_MSB, enSwitch[0], 7, enableSwitchableOutput, CN30_3V3SW1); // (CN30.48)
    PROCESS_SWITCH(output_MSB, enSwitch[0], 6, enableSwitchableOutput, CN30_3V3SW2); // (CN30.50)
    PROCESS_SWITCH(output_MSB, enSwitch[0], 5, enableSwitchableOutput, CN30_3V3SW3); // (CN30.52)
    PROCESS_SWITCH(output_MSB, enSwitch[0], 4, enableSwitchableOutput, CN37_3V3SW4); // (CN37)

    // 5V Switches
    PROCESS_SWITCH(output_MSB, enSwitch[0], 3, enableSwitchableOutput, CN30_5VSW1); // (CN30.47)
    PROCESS_SWITCH(output_MSB, enSwitch[0], 2, enableSwitchableOutput, CN30_5VSW2); // (CN30.49)
    PROCESS_SWITCH(output_MSB, enSwitch[0], 1, enableSwitchableOutput, CN30_5VSW3); // (CN30.51)
    PROCESS_SWITCH(output_MSB, enSwitch[0], 0, enableSwitchableOutput, CN38_5VSW4); // (CN38)

    // 12V Switches
    PROCESS_SWITCH(output_LSB, enSwitch[1], 7, enableSwitchableOutput, CN33_12VSW1); // (CN33)
    PROCESS_SWITCH(output_LSB, enSwitch[1], 6, enableSwitchableOutput, CN35_12VSW2); // (CN35)

    // 3V3 Always-on
    PROCESS_SWITCH(output_LSB, enSwitch[1], 5, enableAlwaysonOutput, CN39_3V3); // (CN39)
    PROCESS_SWITCH(output_LSB, enSwitch[1], 4, enableAlwaysonOutput, CN31_3V3); // (CN31.27/28)

    // 5V Always-on
    PROCESS_SWITCH(output_LSB, enSwitch[1], 3, enableAlwaysonOutput, CN36_5V); // (CN39)
    PROCESS_SWITCH(output_LSB, enSwitch[1], 2, enableAlwaysonOutput, CN31_5V); // (CN31.25/26)

    // Unregulated Always-on
    PROCESS_SWITCH(output_LSB, enSwitch[1], 1, enableAlwaysonOutput, CN26_VBAT); // (CN26)
    PROCESS_SWITCH(output_LSB, enSwitch[1], 0, enableAlwaysonOutput, CN31_VBAT); // (CN31.45/46)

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
    sendData(CN41_A2_UART, (uint8_t*)&setSohTimerPckt, sizeof(setSohTimer_t));
    sendData(CN58_A1_UART, (uint8_t*)&setSohTimerPckt, sizeof(setSohTimer_t));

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
    sendData(CN58_A1_UART, (uint8_t*)&heaterConfigPckt, sizeof(heaterConfig_t));

    // Exe
    //printk("Set Heater Config\n");
}

void setOperationalMode(const uint8_t *buffer_value)
{
    // Update PDU configuration
    pduConfig.nrmlModeVoltageThreshold_Msb = buffer_value[0];
    pduConfig.nrmlModeVoltageThreshold_Lsb = buffer_value[1];
    pduConfig.safeModeVoltageThreshold_Msb = buffer_value[2];
    pduConfig.safeModeVoltageThreshold_Lsb = buffer_value[3];
    pduConfig.crtcModeVoltageThreshold_Msb = buffer_value[4];
    pduConfig.crtcModeVoltageThreshold_Lsb = buffer_value[5];

    pduConfig.outputChannelController = buffer_value[7];
    pduConfig.fullModeOutputConfig_Msb = buffer_value[8];
    pduConfig.fullModeOutputConfig_Lsb = buffer_value[9];
    pduConfig.nrmlModeOutputConfig_Msb = buffer_value[10];
    pduConfig.nrmlModeOutputConfig_Lsb = buffer_value[11];
    pduConfig.safeModeOutputConfig_Msb = buffer_value[12];
    pduConfig.safeModeOutputConfig_Lsb = buffer_value[13];
    pduConfig.ctrcModeOutputConfig_Msb = buffer_value[14];
    pduConfig.ctrcModeOutputConfig_Lsb = buffer_value[15];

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
    sendData(CN41_A2_UART, (uint8_t*)&chgConfigPckt, sizeof(chgConfig_t));
    sendData(CN58_A1_UART, (uint8_t*)&chgConfigPckt, sizeof(chgConfig_t));

    // Exe
    //printk("Set Heater Config\n");
}

void initAnalogHkPckt(analogHkData_t* analogHk)
{
    memset(analogHk, 0x00, sizeof(analogHkData_t));
    analogHk->pcktLen = 155;
    analogHk->cmdCode = 0xE0;
}



void getAdcData(void)
{
    // Prepare the cmd packet
    uint8_t getAdcCmd[3] = {0x01, 0xE0, 0x00};

    // Send cmd to PCU and BMU boards
    sendData(CN41_A2_UART, (uint8_t*)&getAdcCmd, sizeof(getAdcCmd));
    sendData(CN58_A1_UART, (uint8_t*)&getAdcCmd, sizeof(getAdcCmd));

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
    digitalHk->pcktLen = 74;
    digitalHk->cmdCode = 0xE1;
}

void getDigitalHkdata(void)
{
    // Prepare the cmd packet (the checksum is weird)
    uint8_t getHkCmd[3] = {0x01, 0xE1, 0x00};

    // Send cmd to PCU board (via CN41) and to BMU board (via CN58)
    //sendData(CN41_A2_uart, (uint8_t*)&getHkCmd, sizeof(getHkCmd));
    sendData(CN58_A1_UART, (uint8_t*)&getHkCmd, sizeof(getHkCmd));

    // Prepare the soh packet
    digitalHkDataPckt.pcktLen = DIGITAL_HK_PCKT_LEN;
    digitalHkDataPckt.cmdCode = GET_DIGITAL_HK;
    digitalHkDataPckt.checksum = packetBuffer.checksum;

    vTaskDelay(100);
    // Send the data back to OBC or PC
    // sendData(CN59_A3_uart, (uint8_t*)&digitalHkDataPckt, sizeof(digitalHkData_t));

    // Before leaving this function, clean up all data.
    //initDigitalHkPckt(&digitalHkDataPckt);
    #if DISPLAY_DEBUG_INFO == 1
        debug_print_digital_housekeeping();
    #endif
}

void getConfigData(void)
{
    // Prepare the cmd packet (the checksum is weird)
    uint8_t getConfig[3] = {0x01, 0xE2, 0x00};

    // Send cmd to PCU board (via CN41) and to BMU board (via CN58)
    sendData(CN41_A2_UART, (uint8_t*)&getConfig, sizeof(getConfig));
    sendData(CN58_A1_UART, (uint8_t*)&getConfig, sizeof(getConfig));

    // Prepare packet
    pduConfig.pcktLen = CONFIG_DATA_PCKT_LEN;
    pduConfig.cmdCode = GET_EPS_CONFIG;

    vTaskDelay(100);

    // Send data to the dubug com port via RS-422
    // sendData(CN59_A3_uart, (uint8_t*)&pduConfig, sizeof(configData_t));
    // print
    //printk("Send EPS Config\n");
    #if DISPLAY_DEBUG_INFO == 1
        debug_print_config();
    #endif

}

void getVersion(void)
{
    // Send version to OBC
    // uint8_t epsVersion[5] = {0x03, 0xE3, 0x01, 0x01, 0xE0};
    // Send the version to debug UART port
    sendData(CN59_A3_UART, (uint8_t*)&epsVersion, sizeof(epsVersion));
}


// This function should be carefully called because the protection does not implemented.
void setOutputWorkHorse(void) {
  // to monitor whether the eps mode is recently changed, if yes reset the mask.
  static uint8_t prevEpsMode = 0x80; // 0x80 is the initial mode

  // Initialization
  uint8_t outputChannel[2] = {0x00, 0x00};

  if (prevEpsMode != soh_status.op_mode) {
    outputChannel[0] = 0xFF;
    outputChannel[1] = 0xFF;
    prevEpsMode = digitalHkDataPckt.epsMode;

    // The function will turn on all channels that is allowed in the current mode
    setOutputCmd(outputChannel);
  }
}

//Enable watchdog
void WatchdogControl(const uint8_t *buffer_value){
    uint8_t watchdogPckt[4] = {0x02, 0xF1, 0x00, 0xF3};

    watchdogPckt[2] = buffer_value[0];

    sendData(CN41_A2_UART, (uint8_t*)&watchdogPckt, sizeof(watchdogPckt));


    uint8_t WD_state = buffer_value[0];

    // Use bit6 and bit7 to decide the state of WD_EN
    uint8_t wd_enable = (WD_state & 0x40) >> 6;   // 0 or 1

    //PDU board

    if (wd_enable == 1) {
        // Enable Watchdog
        GPIO_setOutputHighOnPin(GPIO_PORT_P2, GPIO_PIN2);
    } else {
        // Disable Watchdog
        GPIO_setOutputLowOnPin(GPIO_PORT_P2, GPIO_PIN2);

    }

}
