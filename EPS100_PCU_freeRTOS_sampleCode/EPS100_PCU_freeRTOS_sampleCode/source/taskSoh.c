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
#include "source/printk.h"

extern cmdPacket_t packetBuffer;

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

    // Solar panel voltage
    uint8_t voltage[2];

    // For testing purpose only
    // int iiii = 0;

    while (1){
        // Wait for the notification from the timer ISR (about 1 Hz)
        count_notification += ulTaskNotifyTake(pdFALSE, portMAX_DELAY);

        // Check if the notification count is equal to the time interval
        if (count_notification >= soh_interval) {
            // Clear the counter
            count_notification = 0;

            // Check solar panels are working or not
            uint8_t input_threshold = 0;
            adc12Read(SPX_VSNS, voltage);
            input_threshold |= (voltage[0] > 0x1D); // 7424 mV
            adc12Read(SPY_VSNS, voltage);
            input_threshold |= (voltage[0] > 0x1D); // 7424 mV
            adc12Read(SPZ_VSNS, voltage);
            input_threshold |= (voltage[0] > 0x1D); // 7424 mV

            if ( input_threshold ) { // larger than 2048 mV
                if (!(soh_status.status & 0x80)) {
                    soh_status.status |= 0x80;
                    sendData(A3_uart,(uint8_t *) &soh_status, 8);
                }
            } else {
                soh_status.status &= ~(0x80);
            }


            // Testing block (on/off the pack 3 battery heater)
            /* switch(iiii){
            case 0:
                iiii++;
                #if DISPLAY_DEBUG_INFO == 1
                    printk("on\n");
                #endif
                break;
            case 1:
                iiii--;
                #if DISPLAY_DEBUG_INFO == 1
                    printk("off\n");
                #endif
                break;
            } */

            // Do the SOH routine here

        }
    }

    vTaskDelete(NULL);
}


void soh_response_pcu(void) {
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

    // Test the communication
    printk(KERN_INFO "Send: 0x%02x, 0x%02x, 0x%02x, 0x%02x, 0x%02x, 0x%02x, 0x%02x, 0x%02x\n",
                       soh_status.packet_length,
                       soh_status.op_code,
                       soh_status.op_mode,
                       soh_status.solar_panel,
                       soh_status.charging,
                       soh_status.power_source,
                       soh_status.status,
                       soh_status.checksum);
    sendData(A3_uart,(uint8_t *) &soh_status, sizeof(soh_status_t));
}

void soh_notification_change_power_path(void) {
    sendData(A3_uart,(uint8_t *) &soh_status, sizeof(soh_status_t));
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
