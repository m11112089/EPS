/*
 * taskBmu.h
 *
 *  Created on: Dec 19, 2023
 *      Author: bensh
 */

#ifndef LISCOAPI_TASKBMU_H_
#define LISCOAPI_TASKBMU_H_

// ****************************************************************************
// List of Includes
// ****************************************************************************
#include <global.h>
#include <interfaceUart.h>
#include <taskCheck.h>
#include <sendTelecmd.h>

typedef struct {
    uint8_t packetLen;
    uint8_t data[62];
    uint8_t checksum;
} bmuPacket_t;

extern uint8_t bmuByte;
extern uint8_t bmuUartByteCtrl;
extern uint8_t bmuUartLenCtrl;
extern uint8_t bmuUartPcktChecksum;
extern uint8_t bmuUartDataIndex;
extern bmuPacket_t bmuPacketBuffer;

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
void initBmuPacket
(
    bmuPacket_t* bmuPacket
);

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
int bmuSoh
(
    void
);

#endif /* LISCOAPI_TASKBMU_H_ */
