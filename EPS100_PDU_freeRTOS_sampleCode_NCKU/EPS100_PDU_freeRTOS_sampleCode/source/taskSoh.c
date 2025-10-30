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
#include "source/taskSoh.h"

#define OBC_RESET_COUNTER 1677 // about 30 mins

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

// output channel mask
#pragma PERSISTENT( outputChannelMask )
uint16_t outputChannelMask = 0xffff;

// Define the task handle
TaskHandle_t xTaskSohNotify = NULL;

// Temporary variable to store the SOH interval
#pragma PERSISTENT( soh_interval )
uint8_t soh_interval = 5;


extern configData_t pduConfig;
extern uint16_t g_obc_reset_counter;

// Task to handle the SOH routine
void taskSoh(void *pvParameters)
{
    // Enable the timer
    enable_timer(TA1);

    // Counter for the timer ISR notification
    uint8_t count_notification = 0;

    // Counter for OBC reset
    g_obc_reset_counter = 0;

    while (1){
        // Wait for the notification from the timer ISR (about 1 Hz)
        count_notification += ulTaskNotifyTake(pdFALSE, portMAX_DELAY);

        // Increment the OBC reset counter
        g_obc_reset_counter++;
        if (g_obc_reset_counter >= OBC_RESET_COUNTER) {
            // Reset the OBC reset counter
            g_obc_reset_counter = 0;

            // Trigger the OBC reset routine
            printk(KERN_ALERT "Background: Trigger OBC reset routine...\n");  
            resetCmd();          
        }

        // Check if the notification count is equal to the time interval
        if (count_notification >= soh_interval) {
            // Clear the counter
            count_notification = 0;

            // Testing block
            printk(KERN_DEBUG "Background: SOH routine...\n");


            // Do the SOH routine here
            // Temporary for testing
            printk(KERN_DEBUG "Send: 0x%02x, 0x%02x, 0x%02x, 0x%02x, 0x%02x, 0x%02x, 0x%02x, 0x%02x\n",
                   soh_status.packet_length,
                   soh_status.op_code,
                   soh_status.op_mode,
                   soh_status.solar_panel,
                   soh_status.charging,
                   soh_status.power_source,
                   soh_status.status,
                   soh_status.checksum);
            sendData(CN41_A2_UART, (uint8_t *)&soh_status, 8);
            sendData(CN58_A1_UART, (uint8_t *)&soh_status, 8);
            

            if (pduConfig.outputChannelController == 0x80) {
                //the routine to set the output channel.
                setOutputWorkHorse();
            }
        }
    }

    vTaskDelete(NULL);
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
