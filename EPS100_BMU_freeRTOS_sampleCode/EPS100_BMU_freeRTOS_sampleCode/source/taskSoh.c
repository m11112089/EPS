/**
 * ************************************************************************
 * 
 * @file taskSoh.c
 * @brief This file implements a FreeRTOS task to handle the State of Health 
 *  (SOH) routine.
 * @details 
 * @author Wayne Lee
 * @date 2024-10-24
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


// Define the includes
#include "taskSoh.h"


// Define the task handle
TaskHandle_t xTaskSohNotify = NULL;

// Temporary variable to store the SOH interval
#pragma PERSISTENT( soh_interval )
uint8_t soh_interval = 5;

// SOH status packet
#pragma PERSISTENT( soh_status )
soh_status_t soh_status = {
    .packet_length = 0x06,
    .op_code = 0xF0,
    .op_mode = 0x80,
    .solar_panel = 0x00,
    .charging = 0x00,
    .power_source = 0x00,
    .status = 0x00,
    .checksum = 0x00
};



// Task to handle the SOH routine
void taskSoh(void *pvParameters)
{
    // Enable the timer
    enable_timer(TA1);

    // Counter for the timer ISR notification
    uint8_t count_notification = 0;

    // For testing purpose only
    // int iiii = 0;

    while (1){
        // Wait for the notification from the timer ISR (about 1 Hz)
        count_notification += ulTaskNotifyTake(pdFALSE, portMAX_DELAY);

        // Check if the notification count is equal to the time interval
        if (count_notification >= 1){// soh_interval) {
            // Clear the counter
            count_notification = 0;

            // test
            getAllAdcData();
            debug_print_analog_housekeeping();

            // Check the SOH status to determine whether to enable or disable chargers
            if ((soh_status.status >> 7) == 0x1) {
                setChargerControl0Param(CN28_B0_I2C,1,0,1,0,0,0,1,0);
                setChargerControl0Param(CN32_B1_I2C,1,0,1,0,0,0,1,0);
                setChargerControl0Param(CN42_B2_I2C,1,0,1,0,0,0,1,0);
                // enableCN21(ENABLE_INPUT_CN21); /* No longer used in hardware V1*/
                #if DISPLAY_DEBUG_INFO == 1
                    printk(KERN_DEBUG "enable BQ25798\n");
                #endif
            } else {
                setChargerControl0Param(CN28_B0_I2C,1,0,1,0,0,1,1,0);
                setChargerControl0Param(CN32_B1_I2C,1,0,1,0,0,1,1,0);
                setChargerControl0Param(CN42_B2_I2C,1,0,1,0,0,1,1,0);
                // enableCN21(DISABLE_INPUT_CN21); /* No longer used in hardware V1*/
                #if DISPLAY_DEBUG_INFO == 1
                    printk(KERN_DEBUG "disable BQ25798\n");
                #endif
            }

            // Testing block (on/off the pack 3 battery heater)
            /* switch(iiii){
            case 0:
                iiii++;
                enableBatHeater(PACK_3, TURN_ON_HEATER);
                #if DISPLAY_DEBUG_INFO == 1
                    printk("on\n");
                #endif
                break;
            case 1:
                iiii--;
                enableBatHeater(PACK_3, TURN_OFF_HEATER);
                #if DISPLAY_DEBUG_INFO == 1
                    printk("off\n");
                #endif
                break;
            } */

            // Do the SOH routine here
        //Check the battery temperature and turn on/off the heater controller
            heaterSelfCheck();

        }
    }

    vTaskDelete(NULL);
}


void soh_response_bmu(void) {
    if (packetBuffer.data[1] != soh_status.op_mode) {
        soh_status.op_mode = packetBuffer.data[1];
        // Do corresponding response if needed
    }

    if (packetBuffer.data[2] != soh_status.solar_panel) {
        soh_status.solar_panel = packetBuffer.data[2];
        // Do corresponding response if needed
    }

    if (packetBuffer.data[3] != soh_status.charging) {
        soh_status.charging = packetBuffer.data[3];
        // Do corresponding response if needed
    }

    if (packetBuffer.data[4] != soh_status.power_source) {
        soh_status.power_source = packetBuffer.data[4];
        // Do corresponding response if needed
    }

    if (packetBuffer.data[5] != soh_status.status) {
        soh_status.status = packetBuffer.data[5];
        // Do corresponding response if needed
    }

    // Test the communication
    sendData(CN45_A3_UART,(uint8_t *) &soh_status, sizeof(soh_status_t));
}

void soh_notification_change_op_mode(void) {
    sendData(CN45_A3_UART,(uint8_t *) &soh_status, sizeof(soh_status_t));
}

// Define the hardware timer ISR
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector = TIMER1_A0_VECTOR
__interrupt
#elif defined(__GNUC__)
__attribute__ ((interrupt(TIMER1_A0_VECTOR)))
#else
#error Compiler not supported!
#endif
void Timer1_A0_ISR (void) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    // Notify the SOH task
    vTaskNotifyGiveFromISR(xTaskSohNotify, &xHigherPriorityTaskWoken);

    // If the task is woken, yield to the higher priority task
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}
