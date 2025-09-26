/*
 * sendTelecmd.c
 *
 *  Created on: Nov 14, 2023
 *      Author: bensh
 */

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <sendTelecmd.h>
#include <bmuDefaultConfig.h>

//*****************************************************************************
// List of Variables
//*****************************************************************************
#pragma PERSISTENT( analogHkDataPckt )
analogHkData_t analogHkDataPckt = {0x00};
#pragma PERSISTENT( digitalHkDataPckt )
digitalHkData_t digitalHkDataPckt = {
    // set max_temp = 0x000 and min_temp = 0xFFFF manually
    .pack1_minTemp1_Msb = 0xFF,
    .pack1_minTemp1_Lsb = 0xFF,
    .pack1_minTemp2_Msb = 0xFF,
    .pack1_minTemp2_Lsb = 0xFF,
    .pack2_minTemp1_Msb = 0xFF,
    .pack2_minTemp1_Lsb = 0xFF,
    .pack2_minTemp2_Msb = 0xFF,
    .pack2_minTemp2_Lsb = 0xFF,
    .pack3_minTemp1_Msb = 0xFF,
    .pack3_minTemp1_Lsb = 0xFF,
    .pack3_minTemp2_Msb = 0xFF,
    .pack3_minTemp2_Lsb = 0xFF
};

// Temporary variable for SOH interval
extern uint8_t soh_interval;

#pragma PERSISTENT( bmuConfig )
configData_t bmuConfig = {CONFIG_DATA_PCKT_LEN,
                          GET_EPS_CONFIG,
                          DEFAULT_CHARGING_CONFIG,
                          DEFAULT_PACK1_CHG_CURRENT_LIMIT_MSB,
                          DEFAULT_PACK1_CHG_CURRENT_LIMIT_LSB,
                          DEFAULT_PACK2_CHG_CURRENT_LIMIT_MSB,
                          DEFAULT_PACK2_CHG_CURRENT_LIMIT_LSB,
                          DEFAULT_PACK3_CHG_CURRENT_LIMIT_MSB,
                          DEFAULT_PACK3_CHG_CURRENT_LIMIT_LSB,
                          DEFAULT_HEATER_CONFIG,
                          DEFAULT_MIN_TEMP_HEATER_ACTIVATION_MSB,
                          DEFAULT_MIN_TEMP_HEATER_ACTIVATION_LSB,
                          DEFAULT_MAX_TEMP_HEATER_DEACTIVATION_MSB,
                          DEFAULT_MAX_TEMP_HEATER_DEACTIVATION_LSB,
                          DEFAULT_NRML_MODE_VOLT_THRESHOLD_MSB,
                          DEFAULT_NRML_MODE_VOLT_THRESHOLD_LSB,
                          DEFAULT_SAFE_MODE_VOLT_THRESHOLD_MSB,
                          DEFAULT_SAFE_MODE_VOLT_THRESHOLD_LSB,
                          DEFAULT_CRTC_MODE_VOLT_THRESHOLD_MSB,
                          DEFAULT_CRTC_MODE_VOLT_THRESHOLD_LSB,
                         };

// for the use of delay actions
callbackfunction_t action_command[TIMER_BUFFER_SIZE];
uint8_t free_action_command_index = 0;


// DMA instance to PDU
extern uart_dma_tx_t *uartA3_tx;


// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
uint8_t sendData_buffer[128] = {0};
uint8_t sendData
(
    uint8_t uartPort,
    uint8_t* pcktdata,
    uint8_t pcktLen
)
{
    uint8_t index;
    sendData_buffer[0] = 0x5A; // UART Header
    sendData_buffer[1] = 0xA5; // UART Header
    sendData_buffer[pcktLen+1] = 0x00;
    for (index = 0; index < pcktLen - 1; index++) {
        sendData_buffer[index+2] = pcktdata[index];
        sendData_buffer[pcktLen+1] ^= pcktdata[index];
    }

    while (uartA3_tx->dmaActive != 0) {
        vTaskDelay(1);
    }
    uart_dma_send(uartA3_tx, (uint8_t*)sendData_buffer, pcktLen+2);
    
    return 0;
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
uint8_t resetCmd(void)
{
    // Software reboot
    // PMM = Power Management Module
    // PMM Password | PMM Software Power-On Reset
    PMMCTL0 = PMMPW | PMMSWPOR;

    return 0;
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
uint8_t clearHkCmd(void)
{
    // Clear analog and digital housekeeping data
    initAnalogHkPckt(&analogHkDataPckt);
    initDigitalHkPckt(&digitalHkDataPckt);

    #if DISPLAY_DEBUG_INFO == 1
        printk("Command 0xB0 executed.\n");
    #endif

    return 0;
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
uint8_t restoreConfigCmd
(
    void
)
{
    // Exe
    bmuConfig.chargerConfig = DEFAULT_CHARGING_CONFIG;
    bmuConfig.pack1_currentLimit_Msb = DEFAULT_PACK1_CHG_CURRENT_LIMIT_MSB;
    bmuConfig.pack1_currentLimit_Lsb = DEFAULT_PACK1_CHG_CURRENT_LIMIT_LSB;
    bmuConfig.pack2_currentLimit_Msb = DEFAULT_PACK2_CHG_CURRENT_LIMIT_MSB;
    bmuConfig.pack2_currentLimit_Lsb = DEFAULT_PACK2_CHG_CURRENT_LIMIT_LSB;
    bmuConfig.pack3_currentLimit_Msb = DEFAULT_PACK3_CHG_CURRENT_LIMIT_MSB;
    bmuConfig.pack3_currentLimit_Lsb = DEFAULT_PACK3_CHG_CURRENT_LIMIT_LSB;  // total 9 bytes

    bmuConfig.heaterConfig = DEFAULT_HEATER_CONFIG;
    bmuConfig.heater_minTempActivation_Msb = DEFAULT_MIN_TEMP_HEATER_ACTIVATION_MSB;
    bmuConfig.heater_minTempActivation_Lsb = DEFAULT_MIN_TEMP_HEATER_ACTIVATION_LSB;
    bmuConfig.heater_maxTempDeactivation_Msb = DEFAULT_MAX_TEMP_HEATER_DEACTIVATION_MSB;
    bmuConfig.heater_maxTempDeactivation_Lsb = DEFAULT_MAX_TEMP_HEATER_DEACTIVATION_LSB;  // total 14 bytes

    bmuConfig.nrmlModeVoltageThreshold_Msb = DEFAULT_NRML_MODE_VOLT_THRESHOLD_MSB;
    bmuConfig.nrmlModeVoltageThreshold_Lsb = DEFAULT_NRML_MODE_VOLT_THRESHOLD_LSB;
    bmuConfig.safeModeVoltageThreshold_Msb = DEFAULT_SAFE_MODE_VOLT_THRESHOLD_MSB;
    bmuConfig.safeModeVoltageThreshold_Lsb = DEFAULT_SAFE_MODE_VOLT_THRESHOLD_LSB;
    bmuConfig.crtcModeVoltageThreshold_Msb = DEFAULT_CRTC_MODE_VOLT_THRESHOLD_MSB;
    bmuConfig.crtcModeVoltageThreshold_Lsb = DEFAULT_CRTC_MODE_VOLT_THRESHOLD_LSB;

    return 0;
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
uint8_t setHeaterCmd(void)
{

    uint8_t heater_ch= packetBuffer.data[1];
    uint8_t heater_state = packetBuffer.data[2];
    uint8_t heater_delay = packetBuffer.data[3];

    // Start action
    if (heater_delay == 0) {
        set_battery_heater(heater_ch, heater_state);
    } else {
        // Find non-occupied action_command
        while (action_command[free_action_command_index].occupied == 1) {
            free_action_command_index++;
            if (free_action_command_index >= TIMER_BUFFER_SIZE) {
                free_action_command_index -= TIMER_BUFFER_SIZE;
            }
        }

        // Define callback function handler
        action_command[free_action_command_index].pfunc = set_battery_heater;
        action_command[free_action_command_index].channel = heater_ch;
        action_command[free_action_command_index].action = heater_state;
        action_command[free_action_command_index].occupied = 1;

        // Create timer handler
        TimerHandle_t xTimer = xTimerCreate("OneShotTimer",                                      // name
                                            pdMS_TO_TICKS(1000*heater_delay),                      // delay time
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

    // Print (for debug purposes)
    #if (DISPLAY_DEBUG_INFO == 1)
        printk("Set Heater Cmd.\n");
    #endif

    // Validation
    // TBD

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
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
uint8_t setSohPeriod(void)
{
    soh_interval = packetBuffer.data[1];

    return 0;
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
uint8_t setHeaterConfig
(
    void
)
{
    // Configure timer for SOH
    bmuConfig.heaterConfig = packetBuffer.data[1];
    bmuConfig.heater_minTempActivation_Msb = packetBuffer.data[2];
    bmuConfig.heater_minTempActivation_Lsb = packetBuffer.data[3];
    bmuConfig.heater_maxTempDeactivation_Msb = packetBuffer.data[4];
    bmuConfig.heater_maxTempDeactivation_Lsb = packetBuffer.data[5];

    // Print
    #if DISPLAY_DEBUG_INFO == 1
        printk("Set Heater Config\n");
    #endif

    return 0;
}

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
uint8_t setOperationalMode
(
    void
)
{
    // Update PDU configuration
    bmuConfig.nrmlModeVoltageThreshold_Msb = packetBuffer.data[1];
    bmuConfig.nrmlModeVoltageThreshold_Lsb = packetBuffer.data[2];
    bmuConfig.safeModeVoltageThreshold_Msb = packetBuffer.data[3];
    bmuConfig.safeModeVoltageThreshold_Lsb = packetBuffer.data[4];
    bmuConfig.crtcModeVoltageThreshold_Msb = packetBuffer.data[5];
    bmuConfig.crtcModeVoltageThreshold_Lsb = packetBuffer.data[6];

    // Exe
    //printk("Set op modes \n");

    return 0;
}

// ****************************************************************************
// See sendTelemetry.h for details of how to use this function.
// ****************************************************************************
uint8_t setChargingConfig(void)
{
    // Prepare packet
    bmuConfig.chargerConfig = packetBuffer.data[4];

    bmuConfig.pack1_currentLimit_Msb = packetBuffer.data[5];
    bmuConfig.pack1_currentLimit_Lsb = packetBuffer.data[6];
    bmuConfig.pack2_currentLimit_Msb = packetBuffer.data[7];
    bmuConfig.pack2_currentLimit_Lsb = packetBuffer.data[8];
    bmuConfig.pack3_currentLimit_Msb = packetBuffer.data[9];
    bmuConfig.pack3_currentLimit_Lsb = packetBuffer.data[10];

#if DISPLAY_DEBUG_INFO == 1
    // bit 7
    switch ((bmuConfig.chargerConfig >> 7) & 0b01)
    {
        case (0b00) :
            printk("(not working) bmuConfig enable SW MPPT\n");
            break;
        case (0b01) :
            printk("(not working) bmuConfig disable SW MPPT\n");
            break;
        default:
            break;
    }

    // bit 6
    switch ((bmuConfig.chargerConfig >> 6) & 0b01)
    {
        case (0b00) :
            printk("(not working) bmuConfig enable JEITA\n");
            break;
        case (0b01) :
            printk("(not working) bmuConfig disable JEITA\n");
            break;
        default:
            break;
    }

    // bit 5 - 4
    switch ((bmuConfig.chargerConfig >> 4) & 0b11)
    {
        case (0b00) :
            printk("bmuConfig enable charging#1 controller (enable charging#1)\n");
            break;
        case (0b01) :
            printk("bmuConfig disable charging#1\n");
            break;
        case (0b10) :
            printk("bmuConfig enable charging#1\n");
            break;
        default:
            printk("bmuConfig default enable charging#1\n");
            break;
    }

    // bit 3 - 2
    switch ((bmuConfig.chargerConfig >> 2) & 0b11)
    {
        case (0b00) :
            printk("bmuConfig enable charging#2 controller (enable charging#2)\n");
            break;
        case (0b01) :
            printk("bmuConfig disable charging#2\n");
            break;
        case (0b10) :
            printk("bmuConfig enable charging#2\n");
            break;
        default:
            printk("bmuConfig default enable charging#2\n");
            break;
    }

    // bit 1 - 0
    switch ((bmuConfig.chargerConfig) & 0b11)
    {
        case (0b00) :
            printk("bmuConfig enable charging#3 controller (enable charging#3)\n");
            break;
        case (0b01) :
            printk("bmuConfig disable charging#3\n");
            break;
        case (0b10) :
            printk("bmuConfig enable charging#3\n");
            break;
        default:
            printk("bmuConfig default enable charging#3\n");
            break;
    }

    uint16_t ilim_p1 = ((bmuConfig.pack1_currentLimit_Msb << 8) | bmuConfig.pack1_currentLimit_Lsb);
    uint16_t ilim_p2 = ((bmuConfig.pack2_currentLimit_Msb << 8) | bmuConfig.pack2_currentLimit_Lsb);
    uint16_t ilim_p3 = ((bmuConfig.pack3_currentLimit_Msb << 8) | bmuConfig.pack3_currentLimit_Lsb);
    char hex[6];
    uint8x2_to_uint16_str(bmuConfig.pack1_currentLimit_Msb, bmuConfig.pack1_currentLimit_Lsb, hex);
    printk("ilim_p1: "); printk(hex);printk("\n");
    uint8x2_to_uint16_str(bmuConfig.pack2_currentLimit_Msb, bmuConfig.pack2_currentLimit_Lsb, hex);
    printk("ilim_p2: "); printk(hex);printk("\n");
    uint8x2_to_uint16_str(bmuConfig.pack3_currentLimit_Msb, bmuConfig.pack3_currentLimit_Lsb, hex);
    printk("ilim_p3: "); printk(hex);printk("\n");

#endif

    return 0;
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void initAnalogHkPckt(analogHkData_t* analogHk)
{
    memset(analogHk, 0x00, sizeof(analogHkData_t));
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
uint8_t getAdcData(void)
{
    // Prepare the soh packet
    analogHkDataPckt.pcktLen = ANALOG_HK_PCKT_LEN;
    analogHkDataPckt.cmdCode = GET_ANALOG_ADC;
    analogHkDataPckt.checksum = packetBuffer.checksum;

    // Do something
    getAllAdcData();

    // Send the data back to OBC or PC
    sendData(CN45_A3_UART, (uint8_t*)&analogHkDataPckt, sizeof(analogHkData_t));

    return 0;
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
void initDigitalHkPckt(digitalHkData_t* digitalHk)
{
    memset(digitalHk, 0x00, sizeof(digitalHkData_t));
    digitalHk->pack1_minTemp1_Msb = 0xFF;
    digitalHk->pack1_minTemp1_Lsb = 0xFF;
    digitalHk->pack1_minTemp2_Msb = 0xFF;
    digitalHk->pack1_minTemp2_Lsb = 0xFF;
    digitalHk->pack2_minTemp1_Msb = 0xFF;
    digitalHk->pack2_minTemp1_Lsb = 0xFF;
    digitalHk->pack2_minTemp2_Msb = 0xFF;
    digitalHk->pack2_minTemp2_Lsb = 0xFF;
    digitalHk->pack3_minTemp1_Msb = 0xFF;
    digitalHk->pack3_minTemp1_Lsb = 0xFF;
    digitalHk->pack3_minTemp2_Msb = 0xFF;
    digitalHk->pack3_minTemp2_Lsb = 0xFF;
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
extern SemaphoreHandle_t sem_e1;
uint8_t getDigitalHkdata
(
    void
)
{
    // Prepare the soh packet
    digitalHkDataPckt.pcktLen = DIGITAL_HK_PCKT_LEN;
    digitalHkDataPckt.cmdCode = GET_DIGITAL_HK;

    volatile i2c_status_t s1_soc, s1_cycle;
    volatile i2c_status_t s2_soc, s2_cycle;
    volatile i2c_status_t s3_soc, s3_cycle;

    i2c_read_async(CN28_B0_I2C, BQ40Z50_ADDRESS, RELATIVE_SOC, &digitalHkDataPckt.pack1_soc, 
        sizeof(digitalHkDataPckt.pack1_soc), sem_e1, &s1_soc
    );
    i2c_read_async(CN32_B1_I2C, BQ40Z50_ADDRESS, RELATIVE_SOC, &digitalHkDataPckt.pack2_soc, 
        sizeof(digitalHkDataPckt.pack2_soc), sem_e1, &s2_soc
    );
    i2c_read_async(CN42_B2_I2C, BQ40Z50_ADDRESS, RELATIVE_SOC, &digitalHkDataPckt.pack3_soc, 
        sizeof(digitalHkDataPckt.pack3_soc), sem_e1, &s3_soc
    );

    uint8_t nCycle_pack1[2] = {0};
    uint8_t nCycle_pack2[2] = {0};
    uint8_t nCycle_pack3[2] = {0};
    i2c_read_async(CN28_B0_I2C, BQ40Z50_ADDRESS, CYCLE_COUNT, nCycle_pack1, 
        sizeof(nCycle_pack1), sem_e1, &s1_cycle);
    i2c_read_async(CN32_B1_I2C, BQ40Z50_ADDRESS, CYCLE_COUNT, nCycle_pack2, 
        sizeof(nCycle_pack2), sem_e1, &s2_cycle);
    i2c_read_async(CN42_B2_I2C, BQ40Z50_ADDRESS, CYCLE_COUNT, nCycle_pack3, 
        sizeof(nCycle_pack3), sem_e1, &s3_cycle);

    size_t i;
    for (i = 0; i < 6; i++) 
    {
        xSemaphoreTake(sem_e1, portMAX_DELAY);
    }

    // digitalHkDataPckt.pack1_soc = *batteryRelativeSOC(CN28_B0_I2C);
    // digitalHkDataPckt.pack2_soc = *batteryRelativeSOC(CN32_B1_I2C);
    // digitalHkDataPckt.pack3_soc = *batteryRelativeSOC(CN42_B2_I2C);

    // uint8_t *nCycle_pack1 = NULL;
    // nCycle_pack1 = batteryCycleCount(CN28_B0_I2C);
    digitalHkDataPckt.pack1_nCycles_Lsb = nCycle_pack1[0];
    digitalHkDataPckt.pack1_nCycles_Msb = nCycle_pack1[1];

    // uint8_t *nCycle_pack2 = NULL;
    // nCycle_pack2 = batteryCycleCount(CN32_B1_I2C);
    digitalHkDataPckt.pack2_nCycles_Lsb = nCycle_pack2[0];
    digitalHkDataPckt.pack2_nCycles_Msb = nCycle_pack2[1];

    // uint8_t *nCycle_pack3 = NULL;
    // nCycle_pack3 = batteryCycleCount(CN42_B2_I2C);
    digitalHkDataPckt.pack3_nCycles_Lsb = nCycle_pack3[0];
    digitalHkDataPckt.pack3_nCycles_Msb = nCycle_pack3[1];

    /* Max/Min temperature of BPUs is not provided by BQ40Z50, we should record manually */
    /* The record of max/min temperature is implemented in taskSoh.c */

    digitalHkDataPckt.checksum = packetBuffer.checksum;

    // Send the data back to OBC or PC
    sendData(CN45_A3_UART, (uint8_t*)&digitalHkDataPckt, sizeof(digitalHkDataPckt));

    return 0;
}

// ****************************************************************************
// See sendTelecmd.h for details of how to use this function.
// ****************************************************************************
uint8_t getConfigData
(
    void
)
{
    // Allocate the received data

    // Exe cmd

    // Prepare packet
    bmuConfig.pcktLen = CONFIG_DATA_PCKT_LEN;
    bmuConfig.cmdCode = GET_EPS_CONFIG;

    // Send pckt to PDU board
    sendData(CN45_A3_UART, (uint8_t*)&bmuConfig, sizeof(bmuConfig));

    //printk("Send BMU Config\n");

    return 0;
}
