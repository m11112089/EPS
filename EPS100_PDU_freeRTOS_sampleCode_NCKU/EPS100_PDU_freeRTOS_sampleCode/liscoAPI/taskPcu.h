/*
 * taskPcu.h
 *
 *  Created on: Dec 4, 2023
 *      Author: bensh
 */

#ifndef TASKPCU_H_
#define TASKPCU_H_

#include <global.h>
#include <interfaceUart.h>
#include <taskCheck.h>
#include <sendTelecmd.h>

typedef struct {
    uint8_t packetLen;
    uint8_t data[62];
    uint8_t checksum;
} pcuPacket_t;

extern uint8_t pcuByte;
extern uint8_t pcuUartByteCtrl;
extern uint8_t pcuUartLenCtrl;
extern uint8_t pcuUartPcktChecksum;
extern uint8_t pcuUartDataIndex;
extern pcuPacket_t pcuPacketBuffer;

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
void initPcuPacket
(
    pcuPacket_t* pcuPacket
);

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
int pcuSoh
(
    void
);
/*
// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
void pcuUartChecker
(
    cmdPacket_t* cmdPacket,
    uint8_t pcuByte
);

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
int pcuUartGetByte
(
    uint8_t *pcuByte
);

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
void taskPcuCheck
(
    void *pvParameters
);*/

#endif /* TASKPCU_H_ */
