/**
 * ************************************************************************
 * 
 * @file sysSetup.c
 * @brief This file contains the implementation of system setup for the
 *  further application on MSP430FR5994.
 * @details For the use of functions, please see sysSetup.h.
 * @author bensh, Wayne Lee
 * @date 2024-09-13 (Created: 2023-08-02)
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


// List of Includes
#include "source/sysSetup.h"
#include "source/adc.h"
#include "source/printk.h"
#include "liscoDriver/bq25798/bq25798.h"
#include "source/taskI2cManager.h"

extern configData_t bmuConfig;

void sysSetup(void) {
    // Stop Watchdog Timer
    WDTCTL = WDTPW | WDTHOLD;

    // Clock Initialization :: SMCLK = 16MHz
    init_aclk_40k();
    initClockTo16MHz();

    // Initialize timer for SOH task (trigger rate about 1 Hz, ACLK)
    init_timer(TA1);

    // Unlock the PMM module 5 to config the I/O
    PM5CTL0 &= ~LOCKLPM5;

    // Initialize the EPS mode to full mode
    digitalHkDataPckt.epsMode = FULL_MODE;

    // Initialize UART (move to vApplicationDaemonTaskStartupHook())
    // uart_init(CN45_A3_UART); // Settings of UART is moved to msp430_uart.c

    // If the debug information is enabled, initialize the console port
    #if DISPLAY_DEBUG_INFO == 1
        uart_init(CONSOLE_PORT); // Settings of UART is moved to msp430_uart.c
    #endif

    // Initialize SMBus (I2C) to communicate with the BPUs (up to 3)
    
    i2c_init();
    // bmu_i2c_init(CN28_B0_I2C, I2C_BAUDRATE_100KHZ, MASTER_MODE); // BPU1 -> CN28
    // bmu_i2c_init(CN32_B1_I2C, I2C_BAUDRATE_100KHZ, MASTER_MODE); // BPU2 -> CN32
    // bmu_i2c_init(CN42_B2_I2C, I2C_BAUDRATE_100KHZ, MASTER_MODE); // BPU3 -> CN42

    // Initialize ADC for all the channels
    adc12Init();

    // Initialize the e-fuse to enable charging 
    // (ensure EPS100 is able to boot up when the battery is in ultra-low state)
    // enableCN21(ENABLE_INPUT_CN21);

    // Initialize the battery chargers
    // batChargerInit(CHARGER_1);
    // batChargerInit(CHARGER_2);
    // batChargerInit(CHARGER_3);

    // Initialize the battery monitors
    // batMonitorInit(BAT_MONITOR_3); // Seems no actual use, so I comment it out.

    /* I move the ADC acquisition to vApplicationDaemonTaskStartupHook() to ensure
     * the taskI2cManager work properly after FreeRTOS scheduler is ready before
     * reading the ADC values. */

    // Get previous setting
    uint8_t last_setting_charger = bmuConfig.chargerConfig;
    uint8_t en_dis_data[3] = {DISABLE_CHARGE, DISABLE_CHARGE, DISABLE_CHARGE};
    volatile i2c_status_t statuses[3];

    // Set the battery charger to on/off
    switch ((bmuConfig.chargerConfig >> 4) & 0b11)
    {
        case (0b01) :
            en_dis_data[0] = DISABLE_CHARGE;
            break;
        case (0b10) :
            en_dis_data[0] = ENABLE_CHARGE;
            break;
    }

    switch ((bmuConfig.chargerConfig >> 2) & 0b11)
    {
        case (0b01) :
            en_dis_data[1] = DISABLE_CHARGE;
            break;
        case (0b10) :
            en_dis_data[1] = ENABLE_CHARGE;
            break;
    }

    switch ((bmuConfig.chargerConfig) & 0b11)
    {
        case (0b01) :
            en_dis_data[2] = DISABLE_CHARGE;
            break;
        case (0b10) :
            en_dis_data[2] = ENABLE_CHARGE;
            break;
    }

    switch ((bmuConfig.chargerConfig >> 2) & 0b11)
    {
        case (0b01) :
            en_dis_data[1] = DISABLE_CHARGE;
            break;
        case (0b10) :
            en_dis_data[1] = ENABLE_CHARGE;
            break;
        default:
            break;
    }

    switch ((bmuConfig.chargerConfig) & 0b11)
    {
        case (0b01) :
            en_dis_data[2] = DISABLE_CHARGE;
            break;
        case (0b10) :
            en_dis_data[2] = ENABLE_CHARGE;
            break;
        default:
            break;
    }
    setAllChargersEnDisableCharging_split(en_dis_data, statuses);

    // enableBatteryCharging(CHARGER_1, DISABLE_CHARGE);
    // enableBatteryCharging(CHARGER_2, DISABLE_CHARGE);
    // enableBatteryCharging(CHARGER_3, DISABLE_CHARGE);
    // enableCurrentLimiter(CHARGER_1, ENABLE_CURRENT_LIMIT);
    // enableCurrentLimiter(CHARGER_2, ENABLE_CURRENT_LIMIT);
    // enableCurrentLimiter(CHARGER_3, ENABLE_CURRENT_LIMIT);
    // selectShipMode(CHARGER_1, ENABLE_SHIP_MODE);
    // selectShipMode(CHARGER_2, ENABLE_SHIP_MODE);
    // selectShipMode(CHARGER_3, ENABLE_SHIP_MODE);

    /* The initialization of battery charger is moved to taskI2cManager.c
     * to ensure the I2C bus is ready before reading/writing the registers. */
    // batChargerInit(CHARGER_1);
    // batChargerInit(CHARGER_2);
    // batChargerInit(CHARGER_3);


    // Disable the charger HIZ mode
    // enableCN21(DISABLE_INPUT_CN21); /* No longer used in Hardware V1 */
//    setChargerControl0Param(CN28_B0_I2C,1,0,1,0,0,0,1,0);
//    setChargerControl0Param(CN32_B1_I2C,1,0,1,0,0,0,1,0);
//    setChargerControl0Param(CN42_B2_I2C,1,0,1,0,0,0,1,0);

    // Set the battery charger current limit
//    uint16_t last_ilim_p1 = ((bmuConfig.pack1_currentLimit_Msb << 8) | bmuConfig.pack1_currentLimit_Lsb);
//    uint16_t last_ilim_p2 = ((bmuConfig.pack2_currentLimit_Msb << 8) | bmuConfig.pack2_currentLimit_Lsb);
//    uint16_t last_ilim_p3 = ((bmuConfig.pack3_currentLimit_Msb << 8) | bmuConfig.pack3_currentLimit_Lsb);
//
//    setChargerOCP(CN28_B0_I2C, last_ilim_p1);
//    setChargerOCP(CN32_B1_I2C, last_ilim_p2);
//    setChargerOCP(CN42_B2_I2C, last_ilim_p3);
    // getChargerOCP(CN28_B0_I2C);
    // getChargerOCP(CN32_B1_I2C);
    // getChargerOCP(CN42_B2_I2C);


    // Set the battery heater to on/off
    // Get previous setting
    uint8_t last_setting_heater = bmuConfig.heaterConfig;

    switch ( (last_setting_heater >> 6) & 0b11 ) {
        case (0b10):
            enableBatHeater(PACK_1, TURN_ON_HEATER);
            break;
        case (0b01):
            enableBatHeater(PACK_1, TURN_OFF_HEATER);
            break;
        default:
            enableBatHeater(PACK_1, TURN_OFF_HEATER);
            break;
    }

    switch ( (last_setting_heater >> 4) & 0b11 ) {
        case (0b10):
            enableBatHeater(PACK_2, TURN_ON_HEATER);
            break;
        case (0b01):
            enableBatHeater(PACK_2, TURN_OFF_HEATER);
            break;
        default:
            enableBatHeater(PACK_2, TURN_OFF_HEATER);
            break;
    }

    switch ( (last_setting_heater >> 2) & 0b11 ) {
        case (0b10):
            enableBatHeater(PACK_3, TURN_ON_HEATER);
            break;
        case (0b01):
            enableBatHeater(PACK_3, TURN_OFF_HEATER);
            break;
        default:
            enableBatHeater(PACK_3, TURN_OFF_HEATER);
            break;
    }

    //  # Self-Healter Check #
    //TBD
}
