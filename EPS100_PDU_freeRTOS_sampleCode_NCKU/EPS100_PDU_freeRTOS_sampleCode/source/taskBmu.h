/*
 * taskBmu.h
 *
 *  Created on: Dec 19, 2023
 *      Author: bensh
 */

#ifndef SOURCE_TASKBMU_H_
#define SOURCE_TASKBMU_H_

// ****************************************************************************
// INCLUDES
// ****************************************************************************
#include <msp430_uart.h>
#include <global.h>
#include <sendTelecmd.h>
#include <taskCheck.h>

// ****************************************************************************
// STRUCTS
// ****************************************************************************
typedef struct {
    uint8_t packetLen;
    uint8_t data[126];
    uint8_t checksum;
} bmuPacket_t;

// ****************************************************************************
// @brief initializes BMU data packet
// @param [bmuPacket] the packet to be sent
// @return none
// ****************************************************************************
void initBmuPacket
(
    bmuPacket_t* bmuPacket
);

// ****************************************************************************
// EXTERNS
// ****************************************************************************
extern uint8_t bmuByte;
extern uint8_t bmuUartByteCtrl;
extern uint8_t bmuUartLenCtrl;
extern uint8_t bmuUartPcktChecksum;
extern uint8_t bmuUartDataIndex;
extern bmuPacket_t bmuPacketBuffer;

#endif /* SOURCE_TASKBMU_H_ */
