/*
 * taskSoh.h
 *
 *  Created on: Apr 1, 2024
 *      Author: bensh
 */

#ifndef SOURCE_TASKSOH_H_
#define SOURCE_TASKSOH_H_

// ****************************************************************************
// INCLUDES
// ****************************************************************************
#include <global.h>
#include <msp430_timer.h>
#include <adc.h>

void taskSoh(void *pvParameters);

uint8_t sohTimerInit(void);

#endif /* SOURCE_TASKSOH_H_ */
