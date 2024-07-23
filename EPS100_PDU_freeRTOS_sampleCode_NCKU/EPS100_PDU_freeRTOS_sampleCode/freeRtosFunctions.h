/*
 * freeRtosFunctions.h
 *
 *  Created on: Oct 17, 2023
 *      Author: bensh
 */

#ifndef FREERTOSFUNCTIONS_H_
#define FREERTOSFUNCTIONS_H_

// ****************************************************************************
// List of Includes
// ****************************************************************************
#include <source/global.h>
#include "FreeRTOS.h"
#include <task.h>

// ****************************************************************************
// @brief Perform all the required initialization steps.
// @param none
// @return none
// ****************************************************************************
void vApplicationMallocFailedHook
(
    void
);

// ****************************************************************************
// @brief Perform all the required initialization steps.
// @param none
// @return none
// ****************************************************************************
void vApplicationIdleHook
(
    void
);

// ****************************************************************************
// @brief Perform all the required initialization steps.
// @param none
// @return none
// ****************************************************************************
void vApplicationStackOverflowHook
(
    TaskHandle_t pxTask,
    char *pcTaskName
);

// ****************************************************************************
// @brief Perform all the required initialization steps.
// @param none
// @return none
// ****************************************************************************
void vApplicationTickHook
(
    void
);

#endif /* FREERTOSFUNCTIONS_H_ */
