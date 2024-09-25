/**
 * ************************************************************************
 * 
 * @file taskBmu.h
 * @brief This file contains the management of the interrupt service 
 *  routine (ISR) for the PDU-BMU UART communication.
 * @author bensh / Wayne Lee
 * @date 2024-08-16 (Created: 2023-12-19)
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


#ifndef SOURCE_TASKBMU_H_
#define SOURCE_TASKBMU_H_


// List of Includes
#include "liscoDriver/msp430_uart.h"
#include "source/global.h"
#include "source/sendTelecmd.h"
#include "source/taskCheck.h"

#define BMU_ANAL_HK_BUFFER_SIZE 65
#define BMU_DIGI_HK_BUFFER_SIZE 37
#define BMU_EPS_CONFIG_SIZE 21

/**
 * ************************************************************************
 * @brief Define the structure of a PDU-BMU UART packet.
 * @author bensh
 * @date 2023-12-19
 * 
 * ************************************************************************
 */
typedef struct {
    uint8_t packetLen;
    uint8_t data[126];
    uint8_t checksum;
} bmuPacket_t;


/**
 * ************************************************************************
 * @brief Initialize the PCU packet with 0x00s.
 * @author bensh
 * @date 2023-12-19
 * 
 * ************************************************************************
 * 
 * @param[in] pcuPacket : pointer to the PCU packet.
 * 
 * @return none
 * 
 * ************************************************************************
 */
void initBmuPacket(bmuPacket_t* bmuPacket);



void bmuUartProcessingTask(void *pvParameters);


// List of Variables
extern uint8_t bmuByte;
extern uint8_t bmuUartByteCtrl;
extern uint8_t bmuUartLenCtrl;
extern uint8_t bmuUartPcktChecksum;
extern uint8_t bmuUartDataIndex;
extern bmuPacket_t bmuPacketBuffer;


#endif
