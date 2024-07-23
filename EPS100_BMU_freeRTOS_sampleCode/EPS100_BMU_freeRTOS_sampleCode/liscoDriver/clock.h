/*
 * clock.h
 *
 *  Created on: May 17, 2023
 *      Author: bensh
 */

#ifndef CLOCK_H_
#define CLOCK_H_

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <global.h>

//*****************************************************************************
// msp430 clock initialization
// @brief initializes msp430 clock. Set clock frequency to 16MHz
// @param none
// @return none
//*****************************************************************************
void initClockTo16MHz
(
    void
);

#endif /* CLOCK_H_ */
