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
    //PMMCTL0 = PMMPW | PMMSWPOR;

    // Prepare and send packet
    //printk("Reset cmd\n");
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
    SPY_CHANNEL = 0x20,
    SPZ_CHANNEL = 0x40,
} sp_channel_t;

typedef enum {
    SP_SWITCH_ON = 0x00,
    SP_SWITCH_OFF = 0x01,
} sp_switch_t;

uint8_t setInputChannel
(
    void
)
{
    // Allocate the received data

    // Exe cmd
    uint8_t target_in_switch;
    if ( (packetBuffer.data[2] & (1 << 7)) == 0x00 )
    {
        target_in_switch = SP_SWITCH_OFF;
        //printk("switch OFF\n");
    } else if ( (packetBuffer.data[2] & (1 << 7)) == 0x01 ) {
        target_in_switch = SP_SWITCH_ON;
        //printk("switch ON\n");
    } else {
        //printk("byte error\n");
    }

    switch( (packetBuffer.data[1] & (1 << 7)) && (packetBuffer.data[1] & (1 << 6)) )
    {
        case SPX_CHANNEL:
            if (target_in_switch == SP_SWITCH_OFF) {
                powerInputSwitch(INPUT_X_AXIS, DISABLE_INPUT);
            } else if (target_in_switch == SP_SWITCH_ON) {
                powerInputSwitch(INPUT_X_AXIS, ENABLE_INPUT);
            }
            break;
        case SPY_CHANNEL:
            if (target_in_switch == SP_SWITCH_OFF) {
                powerInputSwitch(INPUT_Y_AXIS, DISABLE_INPUT);
            } else if (target_in_switch == SP_SWITCH_ON) {
                powerInputSwitch(INPUT_Y_AXIS, ENABLE_INPUT);
            }
            break;
        case SPZ_CHANNEL:
            if (target_in_switch == SP_SWITCH_OFF) {
                powerInputSwitch(INPUT_Z_AXIS, DISABLE_INPUT);
            } else if (target_in_switch == SP_SWITCH_ON) {
                powerInputSwitch(INPUT_Z_AXIS, ENABLE_INPUT);
            }
            break;
        default:
            break;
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

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
uint8_t setSohPeriod
(
    void
)
{
    // Allocate the received data

    // Exe cmd
    // TBD

    // Prepare and send packet
    //printk("Set SOH Period\n");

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
    // Allocate the received data
    memcpy(&pcuConfig.input_Channels_Msb, &packetBuffer.data[1], 4);

    // Exe cmd
    //pcuConfig.input_Channels_Msb = packetBuffer.data[1];
    //pcuConfig.input_Channels_Lsb = packetBuffer.data[2];
    //pcuConfig.powersource = packetBuffer.data[3];
    //pcuConfig.chargerConfig = packetBuffer.data[4];

    // Prepare and send packet
    //printk("Set Charging Config\n");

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

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
void sendData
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
