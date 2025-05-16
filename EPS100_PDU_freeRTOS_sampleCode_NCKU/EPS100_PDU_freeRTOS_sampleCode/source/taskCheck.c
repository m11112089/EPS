/**
 * ************************************************************************
 * 
 * @file taskCheck.c
 * @brief This file contains the implementataion of routines to handle the
 *  UART communication and command execution.
 * @details 
 * @author bensh / Wayne Lee
 * @date 2024-08-16 (Created: 2023-10-18)
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


// List of Includes
#include "source/taskCheck.h"

// List of Variables
QueueHandle_t obcUartQueue;

#pragma PERSISTENT( byte )
uint8_t byte = 0;

#pragma PERSISTENT( obcUartByteCtrl )
uint8_t obcUartByteCtrl = LENGTH_BYTE;
#pragma PERSISTENT( obcUartLenCtrl )
uint8_t obcUartLenCtrl = 0;
#pragma PERSISTENT( obcUartPcktChecksum )
uint8_t obcUartPcktChecksum = 0x00;
#pragma PERSISTENT( obcUartDataIndex )
uint8_t obcUartDataIndex = 0;

#pragma PERSISTENT( packetBuffer )
cmdPacket_t packetBuffer = {0x00};


// List of Functions
bool exeCmd(uint8_t opCode) {
    bool result = FAILED;

    switch (opCode) {
        case SW_RST:  // OpCode = 0xA1  //
            resetCmd();
            result = SUCCESSFUL;
            break;
        case HW_RST:  // OpCode = 0xA2  //
            break;
        case CLEAR_HK:  // OpCode = 0xB0  //
            clearHkCmd();
            result = SUCCESSFUL;
            break;
        case RESTORE_DEFAULT_CONFIG:  // OpCode = 0xB0  //
            restoreConfig();
            result = SUCCESSFUL;
            break;
        case SET_BAT_HEATER:  // OpCode = 0xC1  //
            // setHeaterCmd();
            result = SUCCESSFUL;
            break;
        case SET_IN_CHANNEL:  // OpCode = 0xC3  //
            //setInputCmd();
            result = SUCCESSFUL;
            break;
        case SET_ALL_OUT_CHANNELS:  // OpCode = 0xC4  //
            // setAllOutputCmd();
            result = SUCCESSFUL;
            break;
        case SET_OUT_CHANNEL:  // OpCode = 0xC5  //
            //setOutputCmd();
            result = SUCCESSFUL;
            break;
        case SET_SOH_PERIOD:  // OpCode = 0xD0  //
            //setSohPeriod();
            result = SUCCESSFUL;
            break;
        case SET_BAT_HEATER_CONFIG:           // To PDU itself
            //setHeaterConfig();
            result = SUCCESSFUL;
            break;
        case SET_OPERATIONAL_MODE:              // To PDU itself
            // setOperationalMode();
            result = SUCCESSFUL;
            break;
        case SET_CHG_CONFIG:            // To PDU itself
            // setChargingConfig();
            result = SUCCESSFUL;
            break;
        case GET_ANALOG_ADC:                // Send CMD to PCU&BMU
            getAdcData();
            result = SUCCESSFUL;
            break;
        case GET_DIGITAL_HK:      // Send CMD to PCU&BMU
            getDigitalHkdata();
            result = SUCCESSFUL;
            break;
        case GET_EPS_CONFIG:                // Send CMD to PCU&BMU
            getConfigData();
            result = SUCCESSFUL;
            break;
        case GET_EPS_VERSION:      // Send CMD to PCU&BMU
            getVersion();
            result = SUCCESSFUL;
            break;
        default:
            break;
    }
    return result;
}

uint8_t checksumOperation(
    uint8_t checksumData, 
    uint8_t byte, 
    checksumModeList_t checksumMode
) 
{
    switch (checksumMode) {
        case XOR_MODE:
            checksumData ^= byte;
            break;
        default:
            break;
    }
    return checksumData;
}

//uart_result_t cmdUartGetByte(uint8_t *byte)
//{
//    if(xQueueReceive( obcUartQueue, &byte, ( TickType_t ) portMAX_DELAY ) == pdTRUE) {
//        return SUCCESS;
//    } else {
//        return FAIL;
//    }
//}

void cmdUartChecker(cmdPacket_t* cmdPacket, uint8_t byte)
{
    if ((obcUartByteCtrl == 0) || (obcUartByteCtrl >= 0x04)) {
        obcUartByteCtrl = LENGTH_BYTE;
    }
    switch(obcUartByteCtrl)
    {
        case LENGTH_BYTE:
            if (byte == 0x00) {
                break;
            } /*
            if (byte >= 0x3F) {
                break;
            }*/

            //printk("len\n");
            cmdPacket->packetLen = byte;
            obcUartLenCtrl = byte; //
            obcUartByteCtrl = DATA_BYTE; //
            obcUartPcktChecksum = checksumOperation(obcUartPcktChecksum, byte, XOR_MODE); //
            break;
        case DATA_BYTE:
            //printk("data\n");
            cmdPacket->data[obcUartDataIndex++] = byte;
            obcUartPcktChecksum = checksumOperation(obcUartPcktChecksum, byte, XOR_MODE);
            obcUartLenCtrl--;
            if (obcUartLenCtrl == 0) {
                obcUartByteCtrl = CHECKSUM_BYTE;
            }
            break;
        case CHECKSUM_BYTE:
            //printk("check\n");
            cmdPacket->checksum = byte;
            if (obcUartPcktChecksum == cmdPacket->checksum) {
                //printk("valid1\n");
                exeCmd(cmdPacket->data[0]);
                //printk("valid2\n");
            }
            obcUartByteCtrl = LENGTH_BYTE; //
            obcUartDataIndex = 0;
            obcUartLenCtrl = 0; //
            cmdPacket->checksum = 0x00; //
            obcUartPcktChecksum = 0x00; //
            break;
        default:
            obcUartByteCtrl = LENGTH_BYTE;
            obcUartDataIndex = 0;
            obcUartLenCtrl = 0;
            cmdPacket->checksum = 0x00;
            obcUartPcktChecksum = 0x00;
            break;
    }
}

//void taskCmdCheck(void *pvParameters)
//{
//    obcUartQueue = xQueueCreate(64, sizeof(uint8_t));
//    configASSERT(obcUartQueue != NULL);
//
//    memset(&packetBuffer, 0x00, sizeof(cmdPacket_t));
//
//    byte = 0;
//    obcUartByteCtrl = LENGTH_BYTE;
//    obcUartLenCtrl = 0;
//    obcUartPcktChecksum = 0x00;
//    obcUartDataIndex = 0;
//
//    while(1)
//    {
//        if( cmdUartGetByte(&byte) == SUCCESS)
//        {
//            cmdUartChecker(&packetBuffer, byte);
//        }
//        vTaskDelay(50);
//    }
//
//    vTaskDelete(0);
//}

// Interrupt Service Routine (Debug UART)
/**
 * ************************************************************************ 
 * @brief Interrupt Service Routine for handling UART communication via USCI_A3.
 *
 *  This ISR handles various UART events for the USCI_A3 module on the 
 *  MSP430FR5994 microcontroller. \n
 *  It processes interrupts such as data reception and manages the 
 *  transmission of received data to a FreeRTOS queue.
 * @details
 * - The interrupt vector is specified using compiler-specific directives to ensure compatibility with different compilers.
 * - The interrupt events are identified by reading the UCA3IV register, and appropriate actions are taken for each event.
 * - When a byte is received (UCRXIFG), it is read from the UCA3RXBUF register and then sent to a FreeRTOS queue (obcUartQueue).
 * - The ISR ends by checking if a context switch is needed using the FreeRTOS portYIELD_FROM_ISR() function.
 *
 * - USCI_NONE: No interrupt pending
 * - USCI_UART_UCRXIFG: USCI Receive Interrupt Flag
 * - USCI_UART_UCTXIFG: USCI Transmit Interrupt Flag
 * - USCI_UART_UCSTTIFG: USCI Start Bit Interrupt Flag
 * - USCI_UART_UCTXCPTIFG: USCI Transmit Complete Interrupt Flag
 * 
 * @param None
 * 
 * @return None
 * 
 * @note The ISR is designed to handle the specific requirements of UART communication and assumes integration with FreeRTOS for task management.
 * 
 * @warning Ensure that the relevant interrupts are enabled/disabled appropriately to avoid unexpected behavior.
 */
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector=USCI_A3_VECTOR
__interrupt void USCI_A3_ISR(void)
#elif defined(__GNUC__)
void __attribute__((interrupt(USCI_A3_VECTOR))) USCI_A3_ISR(void)
#endif
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    switch(__even_in_range(UCA3IV,USCI_UART_UCTXCPTIFG)) {
        case USCI_NONE:
            break;
        case USCI_UART_UCRXIFG:
            while(!(UCA3IFG & UCTXIFG));
            byte = UCA3RXBUF;
            xQueueSendFromISR( obcUartQueue, &byte, &xHigherPriorityTaskWoken );
            break;
        case USCI_UART_UCTXIFG:
            break;
        case USCI_UART_UCSTTIFG:
            break;
        case USCI_UART_UCTXCPTIFG:
            break;
    }
    portYIELD_FROM_ISR( xHigherPriorityTaskWoken );
}
