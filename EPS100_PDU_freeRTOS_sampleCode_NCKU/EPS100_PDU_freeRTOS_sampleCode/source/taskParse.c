/**
 * ************************************************************************
 * 
 * @file taskParse.c
 * @brief This file contains the implement of parsing commands sent from 
 *  OPC100 via I2C bus, including the interrupt service routine USCI_B1_ISR().
 * @details For the use of functions, please see taskParse.h.
 * @author Wayne Lee
 * @date 2024-08-21
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


// List of Includes
#include "source/taskParse.h"
#include "liscoDriver/msp430_i2c.h"
#include "source/pdui2c.h"
#include "source/taskBmu.h"
#include "source/taskPcu.h"
#include "source/global.h"
#include "liscoDriver/msp430_uart_dma.h"
#include "util/error_logger.h"

// It takes about 120 ms to get analog SOH after commanding 0xE0 
#define TIMEOUT_TICKS pdMS_TO_TICKS(30) // retry 3 times to get receive_flag from bmuUartProcessingTask

// List of Variables
// For the use of USCI_B1_ISR() and taskParse()
QueueHandle_t i2cQueue;

/** @todo Modify the epsInfo if the firmware number changes. */
const uint8_t epsInfo[5] = {EPS_VERSION_PCKT_LEN, GET_EPS_VERSION, 0x03, 0x03, 0xE0};

volatile I2C_Mode SlaveMode_B1 = IDLE_MODE;

extern uart_dma_tx_t *uartA1_rx;

extern uint8_t RX_DMA_Buffer[BMU_ANAL_HK_BUFFER_SIZE];
extern int DMA_channel;
extern uint8_t receive_flag;

// Record the received register address
uint8_t ReceiveRegAddr_B1 = 0;
// OBC-PDU I2C data buffer
uint8_t ReceiveBuffer1[MAX_BUFFER_SIZE] = {0};
// Current index of the ReceiveBuffer1
uint8_t ReceiveIndex_B1 = 0;
uint8_t RXByteCtr_B1 = 0;
uint8_t TransmitBuffer1[MAX_BUFFER_SIZE] = {0};
uint8_t TXByteCtr_B1 = 0;
uint8_t TransmitIndex_B1 = 0;

extern uint16_t g_obc_reset_counter;

// List of Functions
uint8_t computeTmChecksum(uint8_t* pcktData, uint8_t pcktLen)
{
    uint8_t index = 0;
    uint8_t checksumResult = 0x00;

    for (index = 0; index < pcktLen - 1; index++) {
        checksumResult ^= pcktData[index];
    }

    return checksumResult;
}

void taskParse(void *pvParameters)
{
    // Create task
    xTaskCreate(bmuUartProcessingTask,
                "bmuUartProcessingTask",
                3*configMINIMAL_STACK_SIZE,
                0,
                tskIDLE_PRIORITY+4,
                NULL);

    // Create task
    xTaskCreate(pcuUartProcessingTask,
                "pcuUartProcessingTask",
                3*configMINIMAL_STACK_SIZE,
                0,
                tskIDLE_PRIORITY+4,
                NULL);

    // Create the queue to receive the I2C data
    i2cQueue = xQueueCreate(I2C_QUEUE_SIZE, sizeof(uint8_t));
    // Check if the queue was created successfully
    configASSERT(i2cQueue != NULL);

    // Variable for the element popped from i2c queue
    uint8_t i2c_Byte = 0;

    // Used for debugging
    #if DISPLAY_DEBUG_INFO == 1
        char hex[5];
    #endif

    uint8_t WR = 0x00; // 0x00 = write, 0x08 = read

    while(1) {
        if(xQueueReceive( i2cQueue, &i2c_Byte, ( TickType_t ) portMAX_DELAY ) == pdTRUE) {
            // Used for debugging
            #if DISPLAY_DEBUG_INFO == 1
                uint8_to_hex_string(i2c_Byte,hex); printk(hex); printk(" ");
            #endif

            switch (SlaveMode_B1) {
                case (IDLE_MODE):
                    WR = i2c_Byte;
                    SlaveMode_B1 = RX_REG_ADDRESS_MODE;
                    break;
                case (RX_REG_ADDRESS_MODE):
                    // Record the received register address
                    ReceiveRegAddr_B1 = i2c_Byte;
                    // Do corresponding operations
                    if ((ReceiveRegAddr_B1 & 0xF0) == 0xE0) {
                        SlaveMode_B1 = TX_REG_ADDRESS_MODE; // Go to TX_REG_ADDRESS_MODE to determine read or write
                    } else {
                        I2C_Slave_ProcessCMD(ReceiveRegAddr_B1);
                    }
                    break;
                case (TX_REG_ADDRESS_MODE):
                    if ( (i2c_Byte == 0x00) || (i2c_Byte == 0x08)) {
                        ReceiveRegAddr_B1 += i2c_Byte;
                        I2C_Slave_ProcessCMD(ReceiveRegAddr_B1);
                    } else {
                        SlaveMode_B1 = IDLE_MODE;
                    }
                    break;
                case (RX_DATA_MODE):
                    // Move to the data buffer
                    ReceiveBuffer1[ReceiveIndex_B1++] = i2c_Byte;

                    // Count the remaining bytes
                    RXByteCtr_B1--;

                    // Do corresponding operations when all data are received
                    if (RXByteCtr_B1 == 0) {
                        #if DISPLAY_DEBUG_INFO == 1
                            printk("\n");
                        #endif

                        // Done Receiving MSG
                        I2C_Slave_TransactionDone(ReceiveRegAddr_B1);

                        // Set the parser mode back IDLE_MODE
                        SlaveMode_B1 = IDLE_MODE;

                        // Make sure the TX interrupt is disabled
                        UCB1IE &= ~(UCTXIE);

                        // Make sure the RX interrupt is enabled
                        UCB1IE |= UCRXIE;
                    }
                    break;
                default:
                    SlaveMode_B1 = IDLE_MODE;
                    __no_operation();
                    break;
            }
        } else {
            // Gurantee the other tasks can run
            vTaskDelay(50);
        }
    }

    vTaskDelete(0);
}

void I2C_Slave_ProcessCMD(uint8_t cmd)
{
    ReceiveIndex_B1 = 0;
    TransmitIndex_B1 = 0;
    RXByteCtr_B1 = 0;
    TXByteCtr_B1 = 0;

    TickType_t start_tick;

    // Reset obc counter
    g_obc_reset_counter = 0;

    switch (cmd) {
        case (SW_RST):
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xA1 received.\n");
            #endif
            i2c_disable(B1_I2C);
            // SlaveMode_B1 = IDLE_MODE;
            // RXByteCtr_B1 = 0x00;            
            // UCB1IE &= ~(UCTXIE);            // Disable TX interrupt
            // UCB1IE |= UCRXIE;               // Enable RX interrupt
            // Do the software reset
            resetCmd();
            break;
        case (HW_RST):
            // Maybe removed in the future
            break;
        case (CLEAR_HK):
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xB0 received.\n");
            #endif
            SlaveMode_B1 = IDLE_MODE;
            RXByteCtr_B1 = 0x00;            
            UCB1IE &= ~(UCTXIE);            // Disable TX interrupt
            UCB1IE |= UCRXIE;               // Enable RX interrupt
            clearHkCmd();
            break;
        case (RESTORE_DEFAULT_CONFIG):
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xB1 received.\n");
            #endif
            SlaveMode_B1 = IDLE_MODE;
            RXByteCtr_B1 = 0x00;            
            UCB1IE &= ~(UCTXIE);            // Disable TX interrupt
            UCB1IE |= UCRXIE;               // Enable RX interrupt
            restoreConfig();
            break;
        case (SET_BAT_HEATER):
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xC1 received.\n");
            #endif
            SlaveMode_B1 = RX_DATA_MODE;
            RXByteCtr_B1 = 0x03;
            UCB1IE &= ~UCTXIE;                       // Disable TX interrupt
            UCB1IE |= UCRXIE;                        // Enable RX interrupt
            break;
        case (SET_IN_CHANNEL):
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xC3 received.\n");
            #endif
            SlaveMode_B1 = RX_DATA_MODE;
            RXByteCtr_B1 = 0x03;
            UCB1IE &= ~UCTXIE;                       // Disable TX interrupt
            UCB1IE |= UCRXIE;                        // Enable RX interrupt
            break;
        case (SET_ALL_OUT_CHANNELS):
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xC4 received.\n");
            #endif
            SlaveMode_B1 = RX_DATA_MODE;
            RXByteCtr_B1 = 0x02;
            UCB1IE &= ~UCTXIE;                       // Disable TX interrupt
            UCB1IE |= UCRXIE;                        // Enable RX interrupt
            break;
        case (SET_OUT_CHANNEL):
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xC5 received.\n");
            #endif
            SlaveMode_B1 = RX_DATA_MODE;
            RXByteCtr_B1 = 0x03;
            UCB1IE &= ~UCTXIE;                       // Disable TX interrupt
            UCB1IE |= UCRXIE;                        // Enable RX interrupt
            break;
        case (SET_SOH_PERIOD):
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xD0 received.\n");
            #endif
            SlaveMode_B1 = RX_DATA_MODE;
            RXByteCtr_B1 = 0x01;
            UCB1IE &= ~UCTXIE;                       // Disable TX interrupt
            UCB1IE |= UCRXIE;                        // Enable RX interrupt
            break;
        case (SET_BAT_HEATER_CONFIG):
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xD1 received.\n");
            #endif
            SlaveMode_B1 = RX_DATA_MODE;
            RXByteCtr_B1 = 0x05;
            UCB1IE &= ~UCTXIE;                       // Disable TX interrupt
            UCB1IE |= UCRXIE;                        // Enable RX interrupt
            break;
        case (SET_OPERATIONAL_MODE):
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xD2 received.\n");
            #endif
            SlaveMode_B1 = RX_DATA_MODE;
            RXByteCtr_B1 = 0x10;
            UCB1IE &= ~UCTXIE;                       // Disable TX interrupt
            UCB1IE |= UCRXIE;                        // Enable RX interrupt
            break;
        case (SET_CHG_CONFIG):
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xD3 received.\n");
            #endif
            SlaveMode_B1 = RX_DATA_MODE;
            RXByteCtr_B1 = 0x0A;
            UCB1IE &= ~UCTXIE;                       // Disable TX interrupt
            UCB1IE |= UCRXIE;                        // Enable RX interrupt
            break;
        case (GET_ANALOG_ADC):
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xE0 received.\n");
            #endif
            // Set the DMA transfer size for controller DMA0
//            uart_dma_receive(uartA1_rx, RX_DMA_Buffer, BMU_ANAL_HK_BUFFER_SIZE);
//            DMA_channel = 0;
//            set_DMA_transfer_size(BMU_ANAL_HK_BUFFER_SIZE);
            // Stop the DMA1 transfer (used by SOH) to avoid any conflict
//            stop_DMA(DMA1);
            // SlaveMode_B1 = TX_DATA_MODE;
            TXByteCtr_B1 = ANALOG_HK_PCKT_LEN + 2;
            //Fill out the TransmitBuffer
            analogHkDataPckt.pcktLen = ANALOG_HK_PCKT_LEN;
            analogHkDataPckt.cmdCode = GET_ANALOG_ADC;
            analogHkDataPckt.checksum = computeTmChecksum((uint8_t*)&analogHkDataPckt, sizeof(analogHkData_t));

            if ( xSohSem != NULL) {
                if ( xSemaphoreTake( xSohSem, ( TickType_t )2500 == pdTRUE)) {
                    getAdcData();
                    //CopyArray((uint8_t*)&analogHkDataPckt, TransmitBuffer1, ANALOG_HK_PCKT_LEN + 2);
                    xSemaphoreGive( xSohSem);
                }
            }
            UCB1IFG &= ~UCSTPIFG;
            UCB1IE &= ~UCTXIE;                       // Disable TX interrupt
            UCB1IE |= UCRXIE + UCSTTIE;                        // Enable RX interrupt
            // Back to IDLE_MODE
            SlaveMode_B1 = IDLE_MODE;
            break;
        case (GET_ANALOG_ADC_R):
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xE8 received.\n");
            #endif
            // SlaveMode_B1 = TX_DATA_MODE;
            TXByteCtr_B1 = ANALOG_HK_PCKT_LEN + 2;
            if ( xSohSem != NULL) {
                if ( xSemaphoreTake( xSohSem, ( TickType_t )2500 == pdTRUE)) {
                    start_tick = xTaskGetTickCount();
                    while (!(receive_flag & 0b1)){
                        vTaskDelay(pdMS_TO_TICKS(10));
                        if ((xTaskGetTickCount() - start_tick) > TIMEOUT_TICKS) {
                            receive_flag |= 1;
                            log_error(ERR_ADC_CONV_TIMEOUT, 0);
                        };
                    }
                    receive_flag &= ~0b1;
                    CopyArray((uint8_t*)&analogHkDataPckt, TransmitBuffer1, ANALOG_HK_PCKT_LEN + 2);
                    xSemaphoreGive( xSohSem);
                }
            }
            SlaveMode_B1 = IDLE_MODE;
            UCB1IFG &= ~UCSTPIFG;
            UCB1IE &= ~UCRXIE;                       // Disable RX interrupt
            UCB1IE |= UCTXIE + UCSTPIE + UCSTTIE;    // UCSTPIE is needed in case midway truncations
            // Back to IDLE_MODE
            break;
        case (GET_DIGITAL_HK):
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xE1 received.\n");
            #endif
            // Set the DMA transfer size for controller DMA0
//            set_DMA_transfer_size(BMU_DIGI_HK_BUFFER_SIZE);
//            uart_dma_receive(uartA1_rx, RX_DMA_Buffer, BMU_DIGI_HK_BUFFER_SIZE);
//            DMA_channel = 0;
            // Stop the DMA1 transfer (used by SOH) to avoid any conflict
//            stop_DMA(DMA1);
            // SlaveMode_B1 = TX_DATA_MODE;
            TXByteCtr_B1 = DIGITAL_HK_PCKT_LEN + 2;
            //Fill out the TransmitBuffer
            digitalHkDataPckt.pcktLen = DIGITAL_HK_PCKT_LEN;
            digitalHkDataPckt.cmdCode = GET_DIGITAL_HK;
            digitalHkDataPckt.checksum = computeTmChecksum((uint8_t*)&digitalHkDataPckt, sizeof(digitalHkData_t));

            if ( xSohSem != NULL) {
                if ( xSemaphoreTake( xSohSem, ( TickType_t )2500 == pdTRUE)) {
                    getDigitalHkdata();
                    // CopyArray((uint8_t*)&digitalHkDataPckt, TransmitBuffer1, DIGITAL_HK_PCKT_LEN + 2);
                    xSemaphoreGive( xSohSem);
                }
            }

            // Back to IDLE_MODE
            SlaveMode_B1 = IDLE_MODE;
            UCB1IFG &= ~UCSTPIFG;
            break;
        case (GET_DIGITAL_HK_R):
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xE9 received.\n");
            #endif

            // SlaveMode_B1 = TX_DATA_MODE;
            TXByteCtr_B1 = DIGITAL_HK_PCKT_LEN + 2;

            if ( xSohSem != NULL) {
                if ( xSemaphoreTake( xSohSem, ( TickType_t )2500 == pdTRUE)) {
                    start_tick = xTaskGetTickCount();
                    while (!((receive_flag >> 1) & 0b1)) {
                        vTaskDelay(pdMS_TO_TICKS(10));
                        if ((xTaskGetTickCount() - start_tick) > TIMEOUT_TICKS) {
                            receive_flag |= 1 << 1;
                        };
                    }
                    receive_flag &= ~0b10;
                    CopyArray((uint8_t*)&digitalHkDataPckt, TransmitBuffer1, DIGITAL_HK_PCKT_LEN + 2);
                    xSemaphoreGive( xSohSem);
                }
            }

            // Back to IDLE_MODE
            SlaveMode_B1 = IDLE_MODE;
            UCB1IFG &= ~UCSTPIFG;
            UCB1IE &= ~UCRXIE;                       // Disable RX interrupt
            UCB1IE |= UCTXIE + UCSTPIE + UCSTTIE;    // UCSTPIE is needed in case midway truncations
            break;
        case (GET_EPS_CONFIG):
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xE2 received.\n");
            #endif
            // Set the DMA transfer size for controller DMA0
//            set_DMA_transfer_size(BMU_EPS_CONFIG_SIZE);
//            uart_dma_receive(uartA1_rx, RX_DMA_Buffer, BMU_EPS_CONFIG_SIZE);
//            DMA_channel = 0;
            // Stop the DMA1 transfer (used by SOH) to avoid any conflict
//            stop_DMA(DMA1);
            SlaveMode_B1 = TX_DATA_MODE;
            TXByteCtr_B1 = CONFIG_DATA_PCKT_LEN + 2;
            //Fill out the TransmitBuffer
            pduConfig.pcktLen = CONFIG_DATA_PCKT_LEN;
            pduConfig.cmdCode = GET_EPS_CONFIG;
            

            if ( xSohSem != NULL) {
                if ( xSemaphoreTake( xSohSem, ( TickType_t )2500 == pdTRUE)) {
                    getConfigData(); // A vTaskDelay is used in this function
                    // CopyArray((uint8_t*)&pduConfig, TransmitBuffer1, CONFIG_DATA_PCKT_LEN + 2);
                    xSemaphoreGive( xSohSem);
                }
            }

            pduConfig.checksum = computeTmChecksum((uint8_t*)&pduConfig, sizeof(configData_t));

            // Back to IDLE_MODE
            SlaveMode_B1 = IDLE_MODE;
            UCB1IFG &= ~UCSTPIFG;
            UCB1IE &= ~UCTXIE;
            UCB1IE |= UCRXIE + UCSTTIE;

            break;
        case (GET_EPS_CONFIG_R):
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xEA received.\n");
            #endif

            SlaveMode_B1 = TX_DATA_MODE;
            TXByteCtr_B1 = CONFIG_DATA_PCKT_LEN + 2;

            if ( xSohSem != NULL) {
                if ( xSemaphoreTake( xSohSem, ( TickType_t )2500 == pdTRUE)) {
                    start_tick = xTaskGetTickCount();
                    while (!((receive_flag >> 2) & 0b1)) {
                        vTaskDelay(pdMS_TO_TICKS(10));
                        if ((xTaskGetTickCount() - start_tick) > TIMEOUT_TICKS) {
                            receive_flag |= 1 << 2;
                        };
                    }
                    receive_flag &= ~0b100;
                    CopyArray((uint8_t*)&pduConfig, TransmitBuffer1, CONFIG_DATA_PCKT_LEN + 2);
                    xSemaphoreGive( xSohSem);
                }
            }

            // Back to IDLE_MODE
            SlaveMode_B1 = IDLE_MODE;
            UCB1IFG &= ~UCSTPIFG;
            UCB1IE &= ~UCRXIE;                       // Disable RX interrupt
            UCB1IE |= UCTXIE + UCSTPIE + UCSTTIE;    // UCSTPIE is needed in case midway truncations
            break;

        case (GET_EPS_VERSION_R):                        //Send slave device id (This device's id)
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xE3 received.\n");
            #endif
            SlaveMode_B1 = TX_DATA_MODE;
            TXByteCtr_B1 = EPS_VERSION_PCKT_LEN + 2;

            if ( xSohSem != NULL) {
                if ( xSemaphoreTake( xSohSem, ( TickType_t )2500 == pdTRUE)) {
                    CopyArray((uint8_t*)epsInfo, TransmitBuffer1, EPS_VERSION_PCKT_LEN + 2);
                    xSemaphoreGive( xSohSem);
                }
            }

            #if DISPLAY_DEBUG_INFO == 1
                debug_print_eps_version();
            #endif
            // Back to IDLE_MODE
            SlaveMode_B1 = IDLE_MODE;
            UCB1IFG &= ~UCSTPIFG;
            UCB1IE &= ~UCRXIE;                       // Disable RX interrupt
            UCB1IE |= UCTXIE + UCSTPIE + UCSTTIE;    // UCSTPIE is needed in case midway truncations
            break;
        case (WD_CTRL):
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xF1 received.\n");
            #endif
            SlaveMode_B1 = RX_DATA_MODE;
            RXByteCtr_B1 = 0x01;
            UCB1IE &= ~UCTXIE;                       // Disable TX interrupt
            UCB1IE |= UCRXIE;                        // Enable RX interrupt
            break;
        case (ERROR_DUMP):
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xF2 received.\n");
            #endif
            SlaveMode_B1 = IDLE_MODE;
            RXByteCtr_B1 = 0x00;
            UCB1IE &= ~(UCTXIE);            // Disable TX interrupt
            UCB1IE |= UCRXIE;               // Enable RX interrupt
            print_error_log();
            break;
        default:
            SlaveMode_B1 = IDLE_MODE;
            __no_operation();
            break;
    }
}

void CopyArray_B1(uint8_t *source, uint8_t *dest, uint8_t count)
{
    uint8_t copyIndex = 0;
    for (copyIndex = 0; copyIndex < count; copyIndex++){
        dest[copyIndex] = source[copyIndex];
    }
}

void I2C_Slave_TransactionDone(uint8_t cmd)
{
    // Reset obc counter
    g_obc_reset_counter = 0;
    switch (cmd)
    {
        case (SW_RST):
            // Will not reach here
            break;
        case (HW_RST):
            // Will not reach here
            break;
        case (RESTORE_DEFAULT_CONFIG):
            restoreConfig();
            break;
        case (SET_BAT_HEATER):
            setHeaterCmd(ReceiveBuffer1);
            break;
        case (SET_IN_CHANNEL):
            setInputCmd(ReceiveBuffer1);
            break;
        case (SET_ALL_OUT_CHANNELS):
            setAllOutputCmd(ReceiveBuffer1);
            break;
        case (SET_OUT_CHANNEL):
            setOutputCmd(ReceiveBuffer1);
            break;
        case (SET_SOH_PERIOD):
            setSohPeriod(ReceiveBuffer1);
            break;
        case (SET_BAT_HEATER_CONFIG):
            setHeaterConfig(ReceiveBuffer1);
            break;
        case (SET_OPERATIONAL_MODE):
            setOperationalMode(ReceiveBuffer1);
            break;
        case (SET_CHG_CONFIG):
            setChargingConfig(ReceiveBuffer1);
            break;
        case (GET_ANALOG_ADC):
            // Only Telemetry
            break;
        case (GET_DIGITAL_HK):
            // Only Telemetry
            break;
        case (GET_EPS_CONFIG):
            // Only Telemetry
            break;
        case (GET_EPS_VERSION):                        //Slave device id was sent(This device's id)
            // Only Telemetry
            break;
        case (WD_CTRL):
            WatchdogControl(ReceiveBuffer1);
            break;
        default:
            __no_operation();
            break;
    }
}



// Interrupt Service Routine (I2C)
/**
 * ************************************************************************ 
 * @brief Interrupt Service Routine for handling I2C communication via 
 *  USCI_B1.
 * @details
 *  This ISR handles various I2C events in slave mode for the USCI_B1 module
 *  on the MSP430FR5994 microcontroller. \n
 *  It processes interrupts such as data reception, data transmission, and 
 *  stop condition detection. \n
 *  The ISR is integrated with FreeRTOS, using a queue to send received data 
 *  and managing task priority.
 * 
 * - The interrupt vector is specified using compiler-specific directives to ensure compatibility with different compilers.
 * - The interrupt events are identified by reading the UCB1IV register, and appropriate actions are taken for each event.
 * - When a byte is received (RXIFG0), it is read from the UCB1RXBUF register, sent over UART, and queued to the FreeRTOS queue.
 * - When in data transmission mode (TXIFG0), the ISR handles the transmission of the next byte in the buffer.
 * - After completing the transmission, the ISR switches modes and disables the transmit interrupt while enabling the receive interrupt.
 * - The ISR ends by checking if a context switch is needed using the FreeRTOS portYIELD_FROM_ISR() function.
 * 
 * - USCI_NONE (0): No interrupts
 * - USCI_I2C_UCALIFG (2): Arbitration lost
 * - USCI_I2C_UCNACKIFG (4): NACK received
 * - USCI_I2C_UCSTTIFG (6): Start condition detected
 * - USCI_I2C_UCSTPIFG (8): Stop condition detected
 * - USCI_I2C_UCRXIFG3 (10): Byte received (I2C slave mode 3)
 * - USCI_I2C_UCTXIFG3 (12): Byte transmitted (I2C slave mode 3)
 * - USCI_I2C_UCRXIFG2 (14): Byte received (I2C slave mode 2)
 * - USCI_I2C_UCTXIFG2 (16): Byte transmitted (I2C slave mode 2)
 * - USCI_I2C_UCRXIFG1 (18): Byte received (I2C slave mode 1)
 * - USCI_I2C_UCTXIFG1 (20): Byte transmitted (I2C slave mode 1)
 * - USCI_I2C_UCRXIFG0 (22): Byte received (I2C slave mode 0)
 * - USCI_I2C_UCTXIFG0 (24): Byte transmitted (I2C slave mode 0)
 * - USCI_I2C_UCBCNTIFG (26): Byte count limit reached
 * - USCI_I2C_UCCLTOIFG (28): Clock low timeout 
 * - USCI_I2C_UCBIT9IFG (30): Bit 9 received/transmitted (10-bit mode)
 * 
 * 
 * @author wayne lee
 * @date 2024-04-02
 * 
 * ************************************************************************
 *
 *  @param[in] none
 * 
 * @return none
 * 
 * @note The ISR is designed to handle the specific requirements of I2C 
 *  communication in slave mode and assumes integration with FreeRTOS for 
 *  task management.
 * 
 * @warning Ensure that the relevant interrupts are enabled/disabled 
 *  appropriately to avoid unexpected behavior.
 * 
 * ************************************************************************
 */
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector = USCI_B1_VECTOR
__interrupt 
#elif defined(__GNUC__)
__attribute__ ((interrupt(USCI_B2_VECTOR)))
#else
#error Compiler does not support!
#endif
void USCI_B1_ISR(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    static uint8_t TM_read = 0x00;

    switch(__even_in_range(UCB1IV, USCI_I2C_UCBIT9IFG))
    {
        case USCI_NONE:          break;         // Vector 0: No interrupts
        case USCI_I2C_UCALIFG:   break;         // Vector 2: ALIFG
        case USCI_I2C_UCNACKIFG: break;         // Vector 4: NACKIFG, useless in slave mode
        case USCI_I2C_UCSTTIFG:                 // Vector 6: STTIFG
            // !! Repeated start also triggers this interrupt !!
            // Read operation detected
            if (UCB1CTLW0 & UCTR) {
                TM_read = 0x08;
                xQueueSendFromISR( i2cQueue, &TM_read, &xHigherPriorityTaskWoken );
            } else {
                TM_read = 0x00;
                xQueueSendFromISR( i2cQueue, &TM_read, &xHigherPriorityTaskWoken );
            }

            UCB1IFG &= ~UCSTTIFG;
            break;         
        case USCI_I2C_UCSTPIFG:
            // Disable TX interrupt flag
            UCB1IFG &= ~(UCTXIFG0);
            UCB1IE &= ~(UCTXIE);
            // Clear the buffer and counters
            UCB1TXBUF = 0x00; TransmitIndex_B1 = 0; TXByteCtr_B1 = 0;
            // reinitialize the i2c
            // Software reset enabled
            UCB1CTLW0 = UCSWRST;
            // I2C mode, sync mode
            UCB1CTLW0 |= UCMODE_3 | UCSYNC;
            // Own Address and enable
            UCB1I2COA0 = 0x48 | UCOAEN; // SLAVE_ADDR = 0x48
            // clear reset register
            UCB1CTLW0 &= ~UCSWRST;
            // Enable RX interrupt
            UCB1IE |= UCRXIE + UCSTTIE;
            break;                              // Vector 8: STPIFG
        case USCI_I2C_UCRXIFG3:  break;         // Vector 10: RXIFG3
        case USCI_I2C_UCTXIFG3:  break;         // Vector 12: TXIFG3
        case USCI_I2C_UCRXIFG2:  break;         // Vector 14: RXIFG2
        case USCI_I2C_UCTXIFG2:  break;         // Vector 16: TXIFG2
        case USCI_I2C_UCRXIFG1:  break;         // Vector 18: RXIFG1
        case USCI_I2C_UCTXIFG1:  break;         // Vector 20: TXIFG1
        case USCI_I2C_UCRXIFG0:                 // Vector 22: RXIFG0
            /* Do not enable stop condition interrupt during receiving bytes,
             * the stop condition flag will overwrite the RX interrupt flag.
             */
            // Enable stop condition interrupt
            // UCB1IE |= UCSTPIE;

            // Send the received byte to the FreeRTOS i2c queue
            xQueueSendFromISR( i2cQueue, &UCB1RXBUF, &xHigherPriorityTaskWoken );
            break;
        case USCI_I2C_UCTXIFG0:                 // Vector 24: TXIFG0
            // Write packet from TX buffer to hardware FIFO (size = 1 byte)
            UCB1TXBUF = TransmitBuffer1[TransmitIndex_B1++];
            TXByteCtr_B1--;

            // If the transfer is complete
            if (TXByteCtr_B1 == 0) {
                // Disable TX interrupt
                UCB1IE &= ~(UCTXIE);
                UCB1IE |= UCRXIE; // Enable RX interrupt

                /** @todo Seems useless, will be removed in the future version
                 * if no further feature is added.
                 */
                // I2C_Slave_TransactionDone(ReceiveRegAddr_B1);
            }
            
            break;
        case USCI_I2C_UCCLTOIFG:                // SCL low level timeout
            /* To enable the low-level timeout interrupt, please enable the
             * interrupt in the I2C initialization function. Please also
             * refer to the I2C initialization function in msp430_i2c.c.
             */
            // UCB1IFG &= ~UCB1RXIFG;  // clear RX interrupt flag
            // UCB1IFG &= ~UCB1TXIFG;  // clear TX interrupt flag
            // // Stop I2C communication
            // UCB1CTL1 |= UCTXSTP;  // Send stop control bits
            // while (UCB1CTL1 & UCTXSTP);  // Wait

            // // Reset I2C
            // UCB1CTL1 |= UCSWRST;  // Entering reset mode
            // UCB1CTL1 &= ~UCSWRST; // Exiting reset mode re-enables the I2C module
            // //Done Transmitting MSG
            // SlaveMode_B1 = RX_REG_ADDRESS_MODE;
            // UCB1IE &= ~(UCTXIE);
            // UCB1IE |= UCRXIE;                          // Enable RX interrupt
        default: break;
    }
    portYIELD_FROM_ISR( xHigherPriorityTaskWoken );
}
