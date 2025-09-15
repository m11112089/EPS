/**
 * ************************************************************************
 * 
 * @file taskBmu.c
 * @brief This file contains the implementation of the interrupt service 
 *  routine (ISR) for the PDU-BMU UART communication.
 * @details For the use of functions, please also see taskBmu.h.
 * @author bensh / Wayne Lee
 * @date 2024-08-16 (Created: 2023-12-19)
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */

// List of Includes
#include "source/taskBmu.h"
#include "liscoDriver/msp430_uart.h"
#include "liscoDriver/msp430_uart_dma.h"
#include "util/error_logger.h"

// List of Variables
// #pragma PERSISTENT( bmuByte )
uint8_t bmuByte = 0;


extern uint8_t RX_DMA_Buffer[BMU_ANAL_HK_BUFFER_SIZE];
extern uint8_t RX_DMA_Buffer1[BMU_SOH_STATUS_BUFFER_SIZE];

#define MAX_PAYLOAD_SIZE 70

extern uart_dma_tx_t *uartA1_rx;

//#pragma PERSISTENT( bmuUartByteCtrl )
//byteControl_t bmuUartByteCtrl = LENGTH_BYTE;
#pragma PERSISTENT( bmuUartLenCtrl )
uint8_t bmuUartLenCtrl = 0;
#pragma PERSISTENT( bmuUartPcktChecksum )
uint8_t bmuUartPcktChecksum = 0x00;
#pragma PERSISTENT( bmuUartDataIndex )
uint8_t bmuUartDataIndex = 0;

//#pragma PERSISTENT( bmuPacketBuffer )
bmuPacket_t bmuPacketBuffer = {0x00};

// Create a queue for UART data from BMU
QueueHandle_t xQueueBMU = NULL;

SemaphoreHandle_t xDMASemaphore;

int DMA_channel = 1;

//TaskHandle_t xDMATaskHandle = NULL;

uint8_t receive_flag = 0;

// List of Functions
void initBmuPacket(bmuPacket_t* bmuPacket) {
    memset(&bmuPacket, 0x00, sizeof(bmuPacket_t));
}


void bmuUartProcessingTask(void *pvParameters) {
    xDMASemaphore = xSemaphoreCreateBinary();

    // Create a queue for UART data from BMU
    xQueueBMU = xQueueCreate(128, sizeof(uint8_t));
    // Assertion
    configASSERT(xQueueBMU != NULL);


    // Initialize byte state to the length of packet (LENGTH_BYTE)
    byteControl_t bmuUartByteCtrl = HEADER_1;

    // Main Task
    while(1) {
        if (xQueueReceive(xQueueBMU, &bmuByte, portMAX_DELAY) == pdPASS) {
            switch(bmuUartByteCtrl) {
                case HEADER_1:
                    if (bmuByte == 0x5A) {
                        bmuUartByteCtrl = HEADER_2;
                    }
                    else {
                        log_error(ERR_UART_FRAMING, 0);
                    } 
                    break;
                case HEADER_2:
                    if (bmuByte == 0xA5) {
                        bmuUartByteCtrl = LENGTH_BYTE;
                    }
                    else {
                        bmuUartByteCtrl = HEADER_1;
                        log_error(ERR_UART_FRAMING, 0);
                    }
                    break;
                case LENGTH_BYTE:
                    if (bmuByte > MAX_PAYLOAD_SIZE) {
                        bmuUartByteCtrl = HEADER_1;
                        log_error(ERR_UART_MAX_PAYLOAD_EXCEEDED, bmuByte);
                    }
                    // Store the packet length to the packet buffer
                    bmuPacketBuffer.packetLen = bmuByte;
                    // Set the length control for the following data processing
                    bmuUartLenCtrl = bmuByte;
                    // Compute the checksum bitwisely
                    bmuUartPcktChecksum = checksumOperation(bmuUartPcktChecksum, bmuByte, XOR_MODE);
                    // Change the bmu packet state to DATA_BYTE
                    bmuUartByteCtrl = DATA_BYTE;
                    break;
                case DATA_BYTE:
                    // Store the data to the packet buffer
                    bmuPacketBuffer.data[bmuUartDataIndex++] = bmuByte;
                    // Compute the checksum bitwisely
                    bmuUartPcktChecksum = checksumOperation(bmuUartPcktChecksum, bmuByte, XOR_MODE);
                    // Length minus one
                    bmuUartLenCtrl--;
                    // Change the bmu packet state to CHECKSUM_BYTE if no more data
                    if (bmuUartLenCtrl == 0) bmuUartByteCtrl = CHECKSUM_BYTE;
                    break;
                case CHECKSUM_BYTE:
                    // Store the checksum to the packet buffer
                    bmuPacketBuffer.checksum = bmuByte;
                    // Check the correctness of packet via the checksum byte
                    if (bmuUartPcktChecksum == bmuPacketBuffer.checksum) {
                        // Copy data to the corresponding packet according to the received command
                        switch(bmuPacketBuffer.data[0]) {
                            // Command 0xE0
                            case GET_ANALOG_ADC:
                                memcpy(&analogHkDataPckt.pack1_voltage_Msb, &bmuPacketBuffer.data[1], 60);
                                memcpy(&analogHkDataPckt.bmuPcbTemp_Msb, &bmuPacketBuffer.data[61], 2);
                                receive_flag |= 1;
                                break;
                            // Command 0xE1
                            case GET_DIGITAL_HK:
                                memcpy(&digitalHkDataPckt.epsMode, &bmuPacketBuffer.data[1], 1);
                                memcpy(&digitalHkDataPckt.pack1_soc, &bmuPacketBuffer.data[2], 33);
                                receive_flag |= 1 << 1;
                                break;
                            // Command 0xE2
                            case GET_EPS_CONFIG:
                                memcpy(&pduConfig.chargerConfig, &bmuPacketBuffer.data[1], 12);
                                receive_flag |= 1 << 2;
                                break;
                            // Command 0xE2
                            case 0xF0:
                                printk(KERN_DEBUG "received from BMU: 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x\n",
                                       bmuPacketBuffer.packetLen,
                                       bmuPacketBuffer.data[0],
                                       bmuPacketBuffer.data[1],
                                       bmuPacketBuffer.data[2],
                                       bmuPacketBuffer.data[3],
                                       bmuPacketBuffer.data[4],
                                       bmuPacketBuffer.data[5],
                                       bmuPacketBuffer.checksum);
                                break;
                            default:
                                break;
                        }
                    } else {
                        log_error(ERR_UART_CHECKSUM, 0);
                    }
                    // Clear indicators and counters
                    bmuUartDataIndex = 0;
                    bmuUartLenCtrl = 0;
                    bmuPacketBuffer.checksum = 0x00;
                    bmuUartPcktChecksum = 0x00;
                    // Change the bmu packet state back to LENGTH_BYTE
                    bmuUartByteCtrl = HEADER_1;
                    break;
                default:
                    log_error(ERR_UART_UNKNOWN, 0);
                    bmuUartByteCtrl = HEADER_1;
                    bmuUartDataIndex = 0;
                    bmuUartLenCtrl = 0;
                    bmuPacketBuffer.checksum = 0x00;
                    bmuUartPcktChecksum = 0x00;
                    break;
            }
        }

//        if (xSemaphoreTake(xDMASemaphore, portMAX_DELAY) == pdTRUE) {
//            switch (DMA_channel) {
//                case 1:
//                    printk(KERN_DEBUG "received from BMU: 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x\n",
//                           RX_DMA_Buffer1[0],
//                           RX_DMA_Buffer1[1],
//                           RX_DMA_Buffer1[2],
//                           RX_DMA_Buffer1[3],
//                           RX_DMA_Buffer1[4],
//                           RX_DMA_Buffer1[5],
//                           RX_DMA_Buffer1[6],
//                           RX_DMA_Buffer1[7]);
//                break;
//                case 0:
//                    DMA_channel = 1;
//                    // Fill the data
//                    bmuPacketBuffer.packetLen = RX_DMA_Buffer[0];
//                    // Calculate the checksum
//                    bmuUartPcktChecksum = 0x00;
//                    bmuUartPcktChecksum = checksumOperation(bmuUartPcktChecksum, RX_DMA_Buffer[0], XOR_MODE);
//                    int ii;
//                    for (ii = 1; ii < (bmuPacketBuffer.packetLen+1); ++ii) {
//                        // Fill the data
//                        bmuPacketBuffer.data[ii-1] = RX_DMA_Buffer[ii];
//                        // Calculate the checksum
//                        bmuUartPcktChecksum = checksumOperation(bmuUartPcktChecksum, RX_DMA_Buffer[ii], XOR_MODE);
//                    }
//                    bmuPacketBuffer.checksum = RX_DMA_Buffer[bmuPacketBuffer.packetLen+1];
//
//                    if (bmuUartPcktChecksum == bmuPacketBuffer.checksum) {
//                        // Copy data to the corresponding packet according to the received command
//                        switch(bmuPacketBuffer.data[0]) {
//                            // Command 0xE0
//                            case GET_ANALOG_ADC:
//                                memcpy(&analogHkDataPckt.pack1_voltage_Msb, &bmuPacketBuffer.data[1], 60);
//                                memcpy(&analogHkDataPckt.bmuPcbTemp_Msb, &bmuPacketBuffer.data[61], 2);
//                                break;
//                            // Command 0xE1
//                            case GET_DIGITAL_HK:
//                                memcpy(&digitalHkDataPckt.epsMode, &bmuPacketBuffer.data[1], 1);
//                                memcpy(&digitalHkDataPckt.pack1_soc, &bmuPacketBuffer.data[2], 33);
//                                break;
//                            // Command 0xE2
//                            case GET_EPS_CONFIG:
//                                memcpy(&pduConfig.chargerConfig, &bmuPacketBuffer.data[1], 12);
//                                break;
//                            default:
//                                break;
//                        }
//                    } else printk(KERN_DEBUG "wrong checksum!\n");
//                break;
//            }
//        }


//        // Wait for notification
//        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

    }

    // Delete the task itself when running to here exceptionally
    vTaskDelete(0);
}

// Interrupt Service Routine (BMU UART)
/**
 * ************************************************************************
 * @brief Interrupt Service Routine for handling UART communication via
 *  USCI_A1.
 * @details
 * @author Wayne Lee / bensh
 * @date 2024-08-16 (Created: 2023-12-19)
 *
 * ************************************************************************
 *
 * @todo Complete the implementation and documentation of the ISR.
 *
 * ************************************************************************
 */
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector=USCI_A1_VECTOR
__interrupt
#elif defined(__GNUC__)//
__attribute__((interrupt(USCI_A1_VECTOR)))
#else
#error Compiler does not support!
#endif
void USCI_A1_ISR(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    switch(__even_in_range(UCA1IV,USCI_UART_UCTXCPTIFG)) {
        case USCI_NONE:
            break;
        case USCI_UART_UCRXIFG:
            // Send the received bytes to BMU queue
            xQueueSendFromISR(xQueueBMU, &UCA1RXBUF, &xHigherPriorityTaskWoken);
            // Context switching
            portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
            break;
        case USCI_UART_UCTXIFG:
            break;
        case USCI_UART_UCSTTIFG:
            break;
        case USCI_UART_UCTXCPTIFG:
            break;
    }
}

//#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
//#pragma vector=DMA_VECTOR
//__interrupt
//#elif defined(__GUNC__)
//__attribute__((interrupt(DMA_VECTOR)))
//#else
//#error Compiler does not support!
//#endif
//void DMA_ISR(void) {
//    switch (__even_in_range(DMAIV, DMAIV_DMA2IFG)) {
//        case DMAIV_DMA0IFG:  // DMA completed
//            DMA_channel = 1;
//
//            // Close DMA0
//            stop_DMA(DMA0);
//
//            // Start DMA1
//            start_DMA(DMA1);
//
//            // Deal with the data
//            #if DISPLAY_DEBUG_INFO == 1
////                printk("interrupt DMA0 triggered\n");
//            #endif
//
//            // Tmp
//            // Fill the data
//            bmuPacketBuffer.packetLen = RX_DMA_Buffer[0];
//            // Total length of the packet
//            uint16_t total_packet_length = RX_DMA_Buffer[0] + 2;
//            // Clear the checksum value
//            bmuUartPcktChecksum = 0x00;
//            // Calculate the checksum
//            bmuUartPcktChecksum = checksumOperation(bmuUartPcktChecksum, RX_DMA_Buffer[0], XOR_MODE);
//            int ii;
//            for (ii = 1; ii < (total_packet_length - 1); ++ii){
//                // Fill the data
//                bmuPacketBuffer.data[ii-1] = RX_DMA_Buffer[ii];
//                // Calculate the checksum
//                bmuUartPcktChecksum = checksumOperation(bmuUartPcktChecksum, RX_DMA_Buffer[ii], XOR_MODE);
//            }
//            bmuPacketBuffer.checksum = RX_DMA_Buffer[total_packet_length-1];
//
//            if (bmuUartPcktChecksum == bmuPacketBuffer.checksum) {
//                // Copy data to the corresponding packet according to the received command
//                switch(bmuPacketBuffer.data[0]) {
//                    // Command 0xE0
//                    case GET_ANALOG_ADC:
//                        memcpy(&analogHkDataPckt.pack1_voltage_Msb, &bmuPacketBuffer.data[1], 60);
//                        memcpy(&analogHkDataPckt.bmuPcbTemp_Msb, &bmuPacketBuffer.data[61], 2);
//                        break;
//                    // Command 0xE1
//                    case GET_DIGITAL_HK:
//                        memcpy(&digitalHkDataPckt.epsMode, &bmuPacketBuffer.data[1], 1);
//                        memcpy(&digitalHkDataPckt.pack1_soc, &bmuPacketBuffer.data[2], 33);
//                        #if (DISPLAY_DEBUG_INFO == 1)
////                            printk("I am info from BMU (TBC): ");
//                            // char hex[5];
//                            //  int i;
//                            // for (i=2; i < (2+11); i++) {
//                            //     uint8_to_hex_string(bmuPacketBuffer.data[i], hex);printk(hex);printk(" ");
//                            // }
//                            // printk("\n");
//                        #endif
//                        break;
//                    // Command 0xE2
//                    case GET_EPS_CONFIG:
//                        memcpy(&pduConfig.charger1_current_Msb, &bmuPacketBuffer.data[2], 11);
//                        #if (DISPLAY_DEBUG_INFO == 1)
////                            printk("EPS Config for BMU: ");
////                            char hex[5];
////                            int i;
////                            for (i=2; i < (2+11); i++) {
////                                uint8_to_hex_string(bmuPacketBuffer.data[i], hex);printk(hex);printk(" ");
////                            }
////                            printk("\n");
//                        #endif
//                        break;
//                    default:
//                        break;
//                }
//            }
//
//            // Deal with the data
//            // printk("success.\n");
//
//            BaseType_t xHigherPriorityTaskWoken = pdFALSE;
//            xSemaphoreGiveFromISR(xDMASemaphore, &xHigherPriorityTaskWoken);
//            portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
//
////            BaseType_t xHigherPriorityTaskWoken = pdFALSE;
////            // Notify bmuUartProcessingTask
////            vTaskNotifyGiveFromISR(xDMATaskHandle, &xHigherPriorityTaskWoken);
////            // Context switching
////            portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
//
//
//            // Clear the interrupt flag (the DMA interrupt flag is automatically reset)
//            // DMA0CTL &= ~DMAIFG;
//            // Re-initialize the DMA routine if necessary
//            // init_DMA();
//            // Start DMA if re-initialization is uncomment
//            // start_DMA();
//            break;
//        case DMAIV_DMA1IFG:
//            DMA_channel = 1;
//            // Print debug info
//            #if DISPLAY_DEBUG_INFO == 1
//                // printk("interrupt DMA1 triggered\n");
//            #endif
//
//            #if DISPLAY_DEBUG_INFO == 1
////                printk("\n");
////                int dummy = 0;
////                char hex[5];
////                for (dummy = 0; dummy < 8; dummy++) {
////                    uint8_to_hex_string(RX_DMA_Buffer1[dummy],hex); printk(hex); printk(" ");
////                }
////                printk("\n");
//            #endif
//
//            break;
//        default: break;
//    }
//    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
//    xSemaphoreGiveFromISR(xDMASemaphore, &xHigherPriorityTaskWoken);
//    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
//}
//
//
