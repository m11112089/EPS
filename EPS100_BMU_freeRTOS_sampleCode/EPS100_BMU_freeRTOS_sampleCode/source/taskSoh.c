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

SemaphoreHandle_t sem_soh = NULL;


static inline void updateMinMax(uint16_t current, uint8_t* maxMsb, uint8_t* maxLsb, uint8_t* minMsb, uint8_t* minLsb) {
    uint16_t max = (*maxMsb << 8) | *maxLsb;
    uint16_t min = (*minMsb << 8) | *minLsb;

    if (current > max) {
        *maxMsb = (uint8_t)(current >> 8);
        *maxLsb = (uint8_t)(current);
    }
    if ((current < min) && (current != 0)) {
        *minMsb = (uint8_t)(current >> 8);
        *minLsb = (uint8_t)(current);
    }
}


// Task to handle the SOH routine
void taskSoh(void *pvParameters)
{
    // Enable the timer
    enable_timer(TA1);

    // Counter for the timer ISR notification
    uint8_t count_notification = 0;

    // For testing purpose only
    // int iiii = 0;
    sem_soh = xSemaphoreCreateCounting(3, 0);

    volatile i2c_status_t statuses[3];
    uint8_t pack1Temp[17] = {0};
    uint8_t pack2Temp[17] = {0};
    uint8_t pack3Temp[17] = {0};

#if DISPLAY_DEBUG_INFO == 1
    uint8_t chg_stat_b0, chg_stat_b1, chg_stat_b2;
#endif

    while (1){
        // Wait for the notification from the timer ISR (about 1 Hz)
        count_notification += ulTaskNotifyTake(pdFALSE, portMAX_DELAY);

        // Update temperature for 0xE1 periodically (1 Hz)
        getAllBatteryDAStatus2(pack1Temp, pack2Temp, pack3Temp, statuses);

        // uint8_t *pack1Temp = NULL;
        // pack1Temp = batteryDAStatus2(CN28_B0_I2C);
        uint16_t pack1Temp1 = (pack1Temp[4] << 8) | pack1Temp[3];
        uint16_t pack1Temp2 = (pack1Temp[8] << 8) | pack1Temp[7];

        // uint8_t *pack2Temp = NULL;
        // pack2Temp = batteryDAStatus2(CN32_B1_I2C);
        uint16_t pack2Temp1 = (pack2Temp[4] << 8) | pack2Temp[3];
        uint16_t pack2Temp2 = (pack2Temp[8] << 8) | pack2Temp[7];

        // uint8_t *pack3Temp = NULL;
        // pack3Temp = batteryDAStatus2(CN42_B2_I2C);
        uint16_t pack3Temp1 = (pack3Temp[4] << 8) | pack3Temp[3];
        uint16_t pack3Temp2 = (pack3Temp[8] << 8) | pack3Temp[7];

        // Update history min/max temperature
        updateMinMax(pack1Temp1,
                     &digitalHkDataPckt.pack1_maxTemp1_Msb, &digitalHkDataPckt.pack1_maxTemp1_Lsb,
                     &digitalHkDataPckt.pack1_minTemp1_Msb, &digitalHkDataPckt.pack1_minTemp1_Lsb);
        updateMinMax(pack1Temp2,
                     &digitalHkDataPckt.pack1_maxTemp2_Msb, &digitalHkDataPckt.pack1_maxTemp2_Lsb,
                     &digitalHkDataPckt.pack1_minTemp2_Msb, &digitalHkDataPckt.pack1_minTemp2_Lsb);

        updateMinMax(pack2Temp1,
                     &digitalHkDataPckt.pack2_maxTemp1_Msb, &digitalHkDataPckt.pack2_maxTemp1_Lsb,
                     &digitalHkDataPckt.pack2_minTemp1_Msb, &digitalHkDataPckt.pack2_minTemp1_Lsb);
        updateMinMax(pack2Temp2,
                     &digitalHkDataPckt.pack2_maxTemp2_Msb, &digitalHkDataPckt.pack2_maxTemp2_Lsb,
                     &digitalHkDataPckt.pack2_minTemp2_Msb, &digitalHkDataPckt.pack2_minTemp2_Lsb);

        updateMinMax(pack3Temp1,
                     &digitalHkDataPckt.pack3_maxTemp1_Msb, &digitalHkDataPckt.pack3_maxTemp1_Lsb,
                     &digitalHkDataPckt.pack3_minTemp1_Msb, &digitalHkDataPckt.pack3_minTemp1_Lsb);
        updateMinMax(pack3Temp2,
                     &digitalHkDataPckt.pack3_maxTemp2_Msb, &digitalHkDataPckt.pack3_maxTemp2_Lsb,
                     &digitalHkDataPckt.pack3_minTemp2_Msb, &digitalHkDataPckt.pack3_minTemp2_Lsb);

        // Check if the heater needs to be turned on/off (when controller is enabled)
        // For PACK_1
        if (((bmuConfig.heaterConfig >> 6) & 0x03) == 0x00){
            heaterController(PACK_1, pack1Temp1, pack1Temp2);
            #if DISPLAY_DEBUG_INFO == 1
                // printk(KERN_DEBUG "P1 control open\n");
            #endif       

        }
        // For PACK_2
        if (((bmuConfig.heaterConfig >> 4) & 0x03) == 0x00){

            heaterController(PACK_2, pack2Temp1, pack2Temp2);
            #if DISPLAY_DEBUG_INFO == 1
                // printk(KERN_DEBUG "P2 control open\n");
            #endif
        }
        // For PACK_3
        if (((bmuConfig.heaterConfig >> 2 ) & 0x03) == 0x00){
            heaterController(PACK_3, pack3Temp1, pack3Temp2);

            #if DISPLAY_DEBUG_INFO == 1
                // printk(KERN_DEBUG "P3 control open\n");
            #endif
        }

        // Check if the notification count is equal to the time interval
        if (count_notification >= soh_interval) {
            // Clear the counter
            count_notification = 0;

            // Reset BQ25798 timer to keep the it in host mode
            setAllChargersControl1Param(statuses);
            
            // Read all three chargers OCP value
#if DISPLAY_DEBUG_INFO == 1
            uint8_t ocp_data_b0[2];
            uint8_t ocp_data_b1[2];
            uint8_t ocp_data_b2[2];
            getAllChargersOCP(ocp_data_b0, ocp_data_b1, ocp_data_b2, statuses);
#endif


            // Check the SOH status to determine whether to enable or disable chargers
            if ((soh_status.status >> 7) == 0x1) 
            {
                batChargerInit();

//                setChargerControl0Param(CN28_B0_I2C,1,0,1,0,0,0,1,0);
//                setChargerControl0Param(CN32_B1_I2C,1,0,1,0,0,0,1,0);
//                setChargerControl0Param(CN42_B2_I2C,1,0,1,0,0,0,1,0);

                /* TODO: Change the following function to async operation */
#if DISPLAY_DEBUG_INFO == 1
                getAllChargersChargingStat(&chg_stat_b0, &chg_stat_b1, &chg_stat_b2, statuses);
#endif

                // enableCN21(ENABLE_INPUT_CN21); /* No longer used in hardware V1*/

//                uint16_t last_ilim_p1 = ((bmuConfig.pack1_currentLimit_Msb << 8) | bmuConfig.pack1_currentLimit_Lsb);
//                uint16_t last_ilim_p2 = ((bmuConfig.pack2_currentLimit_Msb << 8) | bmuConfig.pack2_currentLimit_Lsb);
//                uint16_t last_ilim_p3 = ((bmuConfig.pack3_currentLimit_Msb << 8) | bmuConfig.pack3_currentLimit_Lsb);
//
//                setChargerOCP(CN28_B0_I2C, last_ilim_p1);
//                setChargerOCP(CN32_B1_I2C, last_ilim_p2);
//                setChargerOCP(CN42_B2_I2C, last_ilim_p3);

                // getChargerFlag0(CN28_B0_I2C);
                // getChargerFlag0(CN32_B1_I2C);
                // getChargerFlag0(CN42_B2_I2C);


#if DISPLAY_DEBUG_INFO == 1
                printk(KERN_DEBUG "enable BQ25798\n");
#endif
            } 
            else 
            {   
                // Disable all chargers
                setAllChargersControl0Param(0b10100110, statuses);
                // setChargerControl0Param(CN28_B0_I2C,1,0,1,0,0,1,1,0);
                // setChargerControl0Param(CN32_B1_I2C,1,0,1,0,0,1,1,0);
                // setChargerControl0Param(CN42_B2_I2C,1,0,1,0,0,1,1,0);

#if DISPLAY_DEBUG_INFO == 1
                getAllChargersChargingStat(&chg_stat_b0, &chg_stat_b1, &chg_stat_b2, statuses);
#endif
                // enableCN21(DISABLE_INPUT_CN21); /* No longer used in hardware V1*/
                #if DISPLAY_DEBUG_INFO == 1
                    printk(KERN_DEBUG "disable BQ25798\n");
                #endif
            }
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
