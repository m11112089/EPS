/**
 * ************************************************************************
 * 
 * @file taskPcu.h
 * @brief This file contains the management of the interrupt service 
 *  routine (ISR) for the PDU-PCU UART communication.
 * @author Wayne Lee
 * @date 2024-08-16 (Created: 2023-12-04)
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


#ifndef TASKPCU_H_
#define TASKPCU_H_


// List of Includes
#include "liscoDriver/msp430_uart.h"
#include "source/global.h"
#include "source/sendTelecmd.h"
#include "source/taskCheck.h"


/**
 * ************************************************************************
 * @brief Define the structure of a PDU-PCU UART packet.
 * @author bensh
 * @date 2023-12-04
 * 
 * ************************************************************************
 */
typedef struct {
    /** length of a packet */
    uint8_t packetLen;
    /** data of a packet */
    uint8_t data[126];
    /** checksum of a packet */
    uint8_t checksum;
} pcuPacket_t;


/**
 * ************************************************************************
 * @brief Initialize the PCU packet with 0x00s.
 * @author bensh
 * @date 2023-12-04
 * 
 * ************************************************************************
 * 
 * @param[in] pcuPacket : pointer to the PCU packet.
 * 
 * @return none
 * 
 * ************************************************************************
 */
void initPcuPacket(pcuPacket_t* pcuPacket);



void pcuUartProcessingTask(void *pvParameters);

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


// List of Variables
extern uint8_t pcuByte;
extern uint8_t pcuUartByteCtrl;
extern uint8_t pcuUartLenCtrl;
extern uint8_t pcuUartPcktChecksum;
extern uint8_t pcuUartDataIndex;
extern pcuPacket_t pcuPacketBuffer;

#endif
