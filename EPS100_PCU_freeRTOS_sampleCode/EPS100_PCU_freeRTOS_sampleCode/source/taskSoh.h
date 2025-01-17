/**
 * ************************************************************************
 * 
 * @file taskSoh.h
 * @brief This file defines a FreeRTOS task to handle the State of Health (SOH) 
 *  routine.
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

#ifndef TASK_SOH_H
#define TASK_SOH_H

// Define the includes
#include "source/global.h"
#include "source/taskCheck.h"
#include "liscoDriver/msp430_timer.h"
#include "liscoDriver/msp430_uart.h"
#include "source/adc.h"


/**
 * ************************************************************************
 * @brief A packet to store the EPS current status.
 * @details 
 * @author Wayne Lee
 * @date 2024-10-29
 * 
 * ************************************************************************
 * 
 * 
 * ************************************************************************
 */
typedef struct SOH_STATUS_T {
    const uint8_t packet_length;      // 0x06
    const uint8_t op_code;            // 0xF0
    uint8_t op_mode;            // 0x00 = CRITICAL, 0x20 = SAFE,
                                // 0x40 = NORMAL,   0x60 = FULL, 0x80 = INITIAL
    uint8_t solar_panel;        // 0x00 = OFF, 0x40 = ON, 0x80 = AUTO
    uint8_t charging;           // 0x00 = OFF, 0x40 = ON, 0x80 = AUTO
    uint8_t power_source;       // 0x00 = BATTERY, 0x40 = SOLAR, 0x80 = AUTO
    uint8_t status;             // [bit 8] panel voltage is apply (1) or not (0)
    uint8_t checksum;           // Checksum
} soh_status_t;

/**
 * ************************************************************************
 * @brief FreeRTOS task to handle the State of Health (SOH) routine.
 * @details 
 * @author Wayne Lee
 * @date 2024-10-25
 * 
 * ************************************************************************
 * 
 * @param[in] pvParameters - Pointer to the parameters passed to the task.
 * 
 * @todo implement the SOH routine.
 * 
 * ************************************************************************
 */
void taskSoh(void *pvParameters);


/**
 * ************************************************************************
 * @brief Response to the PDU SOH request.
 * @details This function will response to the PDU SOH request.
 * @author Wayne Lee
 * @date 2024-10-29
 * 
 * ************************************************************************
 * 
 * @return none
 * 
 * @todo implement the SOH response.
 * 
 * ************************************************************************
 */
void soh_response_pcu(void);

/**
 * ************************************************************************
 * @brief 
 * @details 
 * @author Wayne Lee
 * @date 2024-10-29
 * 
 * ************************************************************************
 * 
 * @return none
 * 
 * @todo implement the notification
 * 
 * ************************************************************************
 */
void soh_notification_change_power_path(void);

#endif
