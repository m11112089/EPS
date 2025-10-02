/*
 * sendTelemetry.c
 *
 *  Created on: Nov 27, 2023
 *      Author: bensh
 */

//*****************************************************************************
// INCLUDES
//*****************************************************************************
#include <sendTelemetry.h>
#include "source/printk.h"


// Temporary variable for SOH interval
extern uint8_t soh_interval;

#pragma PERSISTENT( analogHkDataPckt )
analogHkData_t analogHkDataPckt = {0x00};
//#pragma PERSISTENT( digitalHkDataPckt )
//digitalHkData_t digitalHkDataPckt = {0x00};
#pragma PERSISTENT( pcuConfig )
configData_t pcuConfig = {0x00,
                          0x00,
                          DEFAULT_IN_CH_CONFIG_MSB,
                          DEFAULT_IN_CN_CONFIG_LSB,
                          DEFAULT_PWR_SRC_CONFIG,
                          DEFAULT_CHARGING_CONFIG};

// for the use of delay actions
#pragma PERSISTENT ( action_command )
callbackfunction_t action_command[TIMER_BUFFER_SIZE];
uint8_t free_action_command_index = 0;

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
void resetCmd(void)
{
    // Software reboot
    // PMM = Power Management Module
    // PMM Password | PMM Software Power-On Reset
    PMMCTL0 = PMMPW | PMMSWPOR;
}

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
uint8_t clearHkData(void)
{
    // Allocate the received data

    // Exe cmd
    initAnalogHk(&analogHkDataPckt);
    // No digital housekeeping data exists (currently)
    //initDigitalHk(&digitalHkDataPckt);

    return 0;
}

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
uint8_t restoreConfig
(
    void
)
{
    // Allocate the received data

    // Exe cmd
    pcuConfig.input_Channels_Msb = DEFAULT_IN_CH_CONFIG_MSB;
    pcuConfig.input_Channels_Lsb = DEFAULT_IN_CN_CONFIG_LSB;
    pcuConfig.powersource = DEFAULT_PWR_SRC_CONFIG;
    pcuConfig.chargerConfig = DEFAULT_CHARGING_CONFIG;

    // Prepare and send packet
    //printk("Restore Config\n");

    return 0;
}

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
typedef enum {
    SPX_CHANNEL = 0x00,
    SPY_CHANNEL = 0x40,
    SPZ_CHANNEL = 0x80,
} sp_channel_t;

typedef enum {
    SP_SWITCH_ON = 0x80,
    SP_SWITCH_OFF = 0x00,
} sp_switch_t;

uint8_t setInputChannel(void)
{
    // Set switch channel
    solarInputChannel_t channel;
    switch(packetBuffer.data[1]) {
        case SPX_CHANNEL:
            channel = INPUT_X_AXIS;
            break;
        case SPY_CHANNEL:
            channel = INPUT_Y_AXIS;
            break;
        case SPZ_CHANNEL:
            channel = INPUT_Z_AXIS;
            break;
        default:
            break;
    }

    // Set switch status
    inputEnable_t target_in_switch;
    switch (packetBuffer.data[2]) {
    case SP_SWITCH_OFF:
        target_in_switch = DISABLE_INPUT;
        break;
    case SP_SWITCH_ON:
        target_in_switch = ENABLE_INPUT;
        break;
    default:
        break;
    }

    // Do operation
    uint8_t delay_time = packetBuffer.data[3];
    if (delay_time == 0) { // no time delay
        powerInputSwitch(channel, target_in_switch);
    } else {
        // Find non-occupied action_command
        while (action_command[free_action_command_index].occupied == 1) {
            free_action_command_index++;
            if (free_action_command_index >= TIMER_BUFFER_SIZE) {
                free_action_command_index -= TIMER_BUFFER_SIZE;
            }
        }

        // Define callback function handler
        action_command[free_action_command_index].pfunc = powerInputSwitch;
        action_command[free_action_command_index].channel = channel;
        action_command[free_action_command_index].action = target_in_switch;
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


    // EN/DIS Solar Panel X+/X-
    /*if ( (packetBuffer.data[1] & (1 << 0)) == 0x01 ) {
        powerInputSwitch(INPUT_X_AXIS, DISABLE_INPUT);
        EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0xAA);
    } else {
        powerInputSwitch(INPUT_X_AXIS, ENABLE_INPUT);
        EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0xBB);
    }*/

    // Prepare and send packet
    //printk("Set IN Channel\n");

    return 0;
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

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
uint8_t setSohPeriod(void)
{
    soh_interval = packetBuffer.data[1];
    return 0;
}

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
uint8_t setChgConfig
(
    void
)
{
    // Exe cmd
    pcuConfig.input_Channels_Msb = packetBuffer.data[1];
    pcuConfig.input_Channels_Lsb = packetBuffer.data[2];
    pcuConfig.powersource = packetBuffer.data[3];
    pcuConfig.chargerConfig = packetBuffer.data[4]; // dose not used

#if DISPLAY_DEBUG_INFO == 1
    char hex[5];
    printk("\n Set Charging Config: ");
    uint8_to_hex_string(pcuConfig.input_Channels_Msb, hex); printk(hex); printk(" ");
    uint8_to_hex_string(pcuConfig.input_Channels_Lsb, hex); printk(hex); printk(" ");
    uint8_to_hex_string(pcuConfig.powersource, hex); printk(hex); printk(" ");
    uint8_to_hex_string(pcuConfig.chargerConfig, hex); printk(hex); printk("\n");

    // bit 15-14
    switch ((pcuConfig.input_Channels_Msb >> 6) & 0b11)
    {
        case (0b00) :
            printk("pcuConfig enable SPX power input controller (enable SPX channel)\n");
            break;
        case (0b01) :
            printk("pcuConfig disable SPX channel\n");
            break;
        case (0b10) :
            printk("pcuConfig enable SPX channel\n");
            break;
        default:
            printk("pcuConfig default enable SPX channel\n");
            break;
    }

    // bit 13-12
    switch ((pcuConfig.input_Channels_Msb >> 4) & 0b11)
    {
        case (0b00) :
            printk("pcuConfig enable SPY power input controller (enable SPY channel)\n");
            break;
        case (0b01) :
            printk("pcuConfig disable SPY channel\n");
            break;
        case (0b10) :
            printk("pcuConfig enable SPY channel\n");
            break;
        default:
            printk("pcuConfig default enable SPY channel\n");
            break;
    }

    // bit 11-10
    switch ((pcuConfig.input_Channels_Msb >> 2) & 0b11)
    {
        case (0b00) :
            printk("pcuConfig enable SPZ power input controller (enable SPZ channel)\n");
            break;
        case (0b01) :
            printk("pcuConfig disable SPZ channel\n");
            break;
        case (0b10) :
            printk("pcuConfig enable SPZ channel\n");
            break;
        default:
            printk("pcuConfig default enable SPZ channel\n");
            break;
    }
    // bit 9-0 is RSVD

    // bit 7
    switch ((pcuConfig.powersource >> 7) & 0b01)
    {
        case (0b00) :
            printk("pcuConfig enable To L-PDU (CN4)\n");
            break;
        case (0b01) :
            printk("pcuConfig (not working) disable To L-PDU (CN4)\n");
            break;
        default:
            printk("pcuConfig default enable To L-PDU (CN4)\n");
            break;
    }
    // bit 6
    switch ((pcuConfig.powersource >> 6) & 0b01)
    {
        case (0b00) :
            printk("pcuConfig To Ext Devices (CN3) switch ON\n");
            break;
        case (0b01) :
            printk("pcuConfig To Ext Devices (CN3) switch OFF\n");
            break;
        default:
            printk("pcuConfig default To Ext Devices (CN3) switch ON\n");
            break;
    }
    // bit 5-4
    switch ((pcuConfig.powersource >> 4) & 0b11)
    {
        case (0b00) :
            printk("pcuConfig enable auto-switch power path (switch to solar panels)\n");
            break;
        case (0b01) :
            printk("pcuConfig Power source switch to batteries\n");
            break;
        case (0b10) :
            printk("pcuConfig Power source switch to solar panels\n");
            break;
        default:
            printk("pcuConfig default Power source switch to solar panels\n");
            break;
    }
    // bit 3-0 is RSVD
#endif
    return 0;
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
    //analogHkDataPckt.checksum = packetBuffer.checksum;

    // Send pckt to PDU board
    sendData(CN48_A3_uart, (uint8_t*)&analogHkDataPckt, sizeof(analogHkDataPckt));
    // vTaskDelay(50);
    //printk("Send Analog ADC\n");

    #if DISPLAY_DEBUG_INFO == 1
        // Print the analog housekeeping data via the defined UART CONSOLE_PORT
        debug_print_analog_housekeeping();
    #endif
}

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
void sendConfigData
(
    void
)
{
    // Allocate the received data

    // Exe cmd

    // Prepare packet
    pcuConfig.pcktLen = CONFIG_DATA_PCKT_LEN;
    pcuConfig.cmdCode = GET_EPS_CONFIG;

    // Send pckt to PDU board
    sendData(CN48_A3_uart, (uint8_t*)&pcuConfig, sizeof(pcuConfig));

    //printk("Send PCU Config\n");
}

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


void WatchdogControl(void){

    uint8_t WD_state = packetBuffer.data[1];

    // Use bit6 and bit7 to decide the state of WD_EN
    uint8_t wd_enable = (WD_state & 0x20) >> 5;   // 0 or 1

    //PDU board
    //Set state of WD_EN
    GPIO_setAsOutputPin(GPIO_PORT_P5, GPIO_PIN7);
    if (wd_enable == 1) {
        // Enable Watchdog
        GPIO_setOutputHighOnPin(GPIO_PORT_P5, GPIO_PIN7);
    } else {
        // Disable Watchdog
        GPIO_setOutputLowOnPin(GPIO_PORT_P5, GPIO_PIN7);
    }

}


// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
uint8_t sendData_buffer[128] = {0};
void sendData
(
    uint8_t uartPort,
    uint8_t* pcktdata,
    uint8_t pcktLen
)
{
    uint8_t index;
    sendData_buffer[0] = 0x5A; // UART Header
    sendData_buffer[1] = 0xA5; // UART Header
    pcktdata[pcktLen-1] = 0x00;
    sendData_buffer[pcktLen+1] = 0x00;
    for (index = 0; index < pcktLen - 1; index++) {
        sendData_buffer[index+2] = pcktdata[index];
        sendData_buffer[pcktLen+1] ^= pcktdata[index];
    }

    uartTransmitData(uartPort, (uint8_t*)sendData_buffer, pcktLen+2);
}
