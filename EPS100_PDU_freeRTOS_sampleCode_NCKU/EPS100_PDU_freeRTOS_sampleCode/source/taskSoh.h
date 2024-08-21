/**
 * ************************************************************************
 * 
 * @file taskSoh.h
 * @brief This file defines a FreeRTOS task to handle the State of Health 
 *  (SOH) routine.
 * @author Wayne Lee
 * @date 2024-08-15
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


#ifndef SOURCE_TASKSOH_H_
#define SOURCE_TASKSOH_H_


// List of includes
#include "source/adc.h"
#include "source/global.h"
#include "liscoDriver/msp430_timer.h"

/**
 * ************************************************************************
 * @brief Perform the State of Health (SOH) routine.
 * @details This function will perform the State of Health (SOH) routine by 
 *  acquiring the ADC data and sending the data to FRAM (need confirmation).
 * @author Wayne Lee
 * @date 2024-04-01
 * 
 * ************************************************************************
 * 
 * @param[in] pvParameters : the pointer to the task parameters.
 * 
 * @todo Confirm the data storage location and check the task meeting the 
 *  requirements.
 * 
 * ************************************************************************
 */
void taskSoh(void *pvParameters);


/**
 * ************************************************************************
 * @brief Initialize the timer for the SOH task.
 * @details This function will initialize the timer for the SOH task. 
 * @author Wayne Lee
 * @date 2024-04-01
 * 
 * ************************************************************************
 * 
 * @param[in] none
 * 
 * @return 0 on success; ortherwise, to be defined.
 * 
 * ************************************************************************
 */
uint8_t sohTimerInit(void);

#endif 
