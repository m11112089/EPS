/**
 * *****************************************************************************
 * 
 * @file msp430_uart_dma.c
 * @brief Implementation for UART with DMA module
 * @details This file should be used with msp430_uart.h. Please be sure that
 *  the msp430_uart.h is included and the UART is initialized properly before
 *  using the functins this module.
 * @author Wayne Lee
 * @date 2025-05-12
 * @version 0.1
 * 
 * *****************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * *****************************************************************************
 */

/* header include */
#include "liscoDriver/msp430_uart_dma.h"


// Set the RX buffer size (UART DMA)


uint8_t RX_DMA_Buffer[BMU_ANAL_HK_BUFFER_SIZE] = {0};
uint8_t RX_DMA_Buffer1[BMU_SOH_STATUS_BUFFER_SIZE] = {0};
uint8_t test_pattern = {0xA1};

extern int DMA_channel;

extern SemaphoreHandle_t xDMASemaphore;
extern uart_dma_tx_t *uartA1_rx;

// List of Variables
//uint16_t i = 0;
//uint8_t uartA0RxBuffer[] = {};
//uint8_t uartA0RxCtrl = 0;
//uint8_t uartA0RxIndex = 0;
//static bool dataAvailable = false;
//uint8_t RXData = 0;
//uint8_t TXData = 0;




#ifndef NULL
#define NULL (0)
#endif

/* Allocate the DMA instance for each channel */
static uart_dma_tx_t dma_tx_instances[MAX_DMA_CHANNELS];

/* DMA parameters for eUSCI_A1 */
static DMA_initParam param_eusci_A1 = {
    .channelSelect = DMA_CHANNEL_1,
    .transferModeSelect = DMA_TRANSFER_REPEATED_SINGLE,
    .triggerSourceSelect = DMA_TRIGGERSOURCE_16, // UCA1RXIFG (see msp430fr5994 datasheet)
    .transferUnitSelect = DMA_SIZE_SRCBYTE_DSTBYTE,
    .triggerTypeSelect = DMA_TRIGGER_RISINGEDGE // RX should be trggered by rising edge
};

static DMA_initParam param_eusci_A3 = {
    .channelSelect = DMA_CHANNEL_3,
    .transferModeSelect = DMA_TRANSFER_REPEATED_SINGLE,
    .triggerSourceSelect = DMA_TRIGGERSOURCE_17, // UCA3TXIFG (see msp430fr5994 datasheet)
    .transferUnitSelect = DMA_SIZE_SRCBYTE_DSTBYTE,
    .triggerTypeSelect = DMA_TRIGGER_HIGH // TX should be triggered by high level
};


uart_dma_tx_t *uart_dma_init(dma_channel_t channel) {
    if (channel >= MAX_DMA_CHANNELS) return NULL;

    uart_dma_tx_t *instance = &dma_tx_instances[channel];

#if UART_INTERNAL_RING_BUFFER == 1
    instance->head = 0;
    instance->tail = 0;
#endif

    instance->dmaActive = 0;

    switch (channel) {
        case DMA0: break; // TODO: implement
        case DMA1:
            instance->param = &param_eusci_A1;
            instance->UCAxBUF = &UCA1RXBUF; // eUSCI_A1 TX Buffer
            break;
        case DMA2: break; // TODO: implement
        case DMA3:
            instance->param = &param_eusci_A3;
            instance->UCAxBUF = &UCA3TXBUF; // eUSCI_A3 TX Buffer
            break;
        case DMA4: break; // TODO: implement
        case DMA5: break; // TODO: implement
    default:
        return NULL;
    }

    // DMA initialization
    DMA_init(instance->param);

    return instance;
}

/* Only for internal ring buffer use */
#if UART_INTERNAL_RING_BUFFER == 1
static void start_next_chunk(uart_dma_tx_t *tx)
{
    if (tx->head == tx->tail) {
        tx->dmaActive = 0;
        return;
    }

    uint16_t head = tx->head;
    uint16_t tail = tx->tail;
    uint16_t chunk_len = (head >= tail) ? (head - tail) : (UART_RINGBUF_SIZE - tail);

    DMA_disableTransfers(tx->param->channelSelect);
    DMA_setSrcAddress(tx->param->channelSelect, (uint32_t)(tx->buffer + tail), DMA_DIRECTION_INCREMENT);
    DMA_setDstAddress(tx->param->channelSelect, (uint32_t)(tx->UCAxBUF), DMA_DIRECTION_UNCHANGED);
    DMA_setTransferSize(tx->param->channelSelect, chunk_len);
    DMA_enableInterrupt(tx->param->channelSelect);
    DMA_enableTransfers(tx->param->channelSelect);

    tx->dmaActive = 1;
}
#endif

/* Send data using UART with DMA, please make sure the channel is properly set */
bool uart_dma_send(uart_dma_tx_t *instance, const uint8_t *data, uint16_t len)
{
    if (instance->dmaActive == 1 || len == 0) return false;

#if UART_INTERNAL_RING_BUFFER == 1
    uint16_t i;
    for (i = 0; i < len; i++) {
        uint16_t next_head = (instance->head + 1) & UART_RINGBUF_MASK;
        if (next_head == instance->tail) return false; // Buffer full
        instance->buffer[instance->head] = data[i];
        instance->head = next_head;
    }

    if (!instance->dmaActive) {
        start_next_chunk(instance);
    }
#else
    DMA_disableTransfers(instance->param->channelSelect);
    DMA_setSrcAddress(instance->param->channelSelect, (uint32_t)(data), DMA_DIRECTION_INCREMENT);
    DMA_setDstAddress(instance->param->channelSelect, (uint32_t)(instance->UCAxBUF), DMA_DIRECTION_UNCHANGED);
    DMA_setTransferSize(instance->param->channelSelect, len);
    DMA_enableInterrupt(instance->param->channelSelect);
    instance->dmaActive = 1; // first chunk
    DMA_enableTransfers(instance->param->channelSelect);
#endif

    return true;
}

void uart_dma_receive(uart_dma_tx_t *instance, uint8_t *buffer, uint16_t buffer_size) {
    DMA_disableTransfers(instance->param->channelSelect);
    DMA_setSrcAddress(instance->param->channelSelect, (uint32_t)(instance->UCAxBUF), DMA_DIRECTION_UNCHANGED);
    DMA_setDstAddress(instance->param->channelSelect, (uint32_t)(buffer), DMA_DIRECTION_INCREMENT);
    DMA_setTransferSize(instance->param->channelSelect, buffer_size);
    DMA_enableInterrupt(instance->param->channelSelect);
    DMA_enableTransfers(instance->param->channelSelect);
}


void set_DMA_transfer_size(uart_dma_tx_t *instance, uint16_t size) {
    DMA_setTransferSize(instance->param->channelSelect, size);
}

void enable_DMA(uart_dma_tx_t *instance) {
    DMA_enableTransfers(instance->param->channelSelect);
}

void disable_DMA(uart_dma_tx_t *instance) {
    DMA_disableTransfers(instance->param->channelSelect);
}

/* DMA interrupt handler */
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector = DMA_VECTOR
__interrupt void DMA_ISR(void)
#elif defined(__GNUC__)
void __attribute__((interrupt(DMA_VECTOR))) DMA_ISR(void)
#else
#error Compiler not supported!
#endif
{
    uint8_t channel;
    switch (__even_in_range(DMAIV, DMAIV_DMA5IFG)) {
    case DMAIV_DMA0IFG: channel = 0; DMA_disableTransfers(DMA_CHANNEL_0); break;
    case DMAIV_DMA1IFG: channel = 1; DMA_disableTransfers(DMA_CHANNEL_1); break;
    case DMAIV_DMA2IFG: channel = 2; DMA_disableTransfers(DMA_CHANNEL_2); break;
    case DMAIV_DMA3IFG: channel = 3; DMA_disableTransfers(DMA_CHANNEL_3); break;
    case DMAIV_DMA4IFG: channel = 4; DMA_disableTransfers(DMA_CHANNEL_4); break;
    case DMAIV_DMA5IFG: channel = 5; DMA_disableTransfers(DMA_CHANNEL_5); break;
    default: channel = 0xFF; break; // Invalid
    }


    if (channel < MAX_DMA_CHANNELS) {
        uart_dma_tx_t *instance = &dma_tx_instances[channel];
    switch (channel) {
    case 1:
//        set_DMA_transfer_size(instance, BMU_SOH_STATUS_BUFFER_SIZE);
//        DMA_channel = 1;
        uart_dma_receive(uartA1_rx, RX_DMA_Buffer1, 8);
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;
        xSemaphoreGiveFromISR(xDMASemaphore, &xHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);

        break;
    case 3:
#if USE_PRINTK_RING_BUFFER == 1
        if ( (instance->nextChunkPtr != NULL) ) {
            uint8_t *next_chunk = instance->nextChunkPtr;
            uint16_t next_chunk_len = instance->nextChunkLen;
            instance->nextChunkPtr = NULL;
            instance->nextChunkLen = 0;
            instance->dmaActive = 2; // second chunk
            // uart_dma_send(instance, next_chunk, next_chunk_len);
        } else {
            instance->dmaActive = 0;
        }
#else
        instance->dmaActive = false;
#endif
#if UART_INTERNAL_RING_BUFFER == 1
        instance->tail = (instance->tail + DMA_getTransferSize(instance->param->channelSelect)) & UART_RINGBUF_MASK;
        start_next_chunk(instance);
#endif
        break;
    }

    }
}

/* API for external use */ 
uart_dma_tx_t *get_dma_instance(dma_channel_t channel) {
    uart_dma_tx_t *instance = &dma_tx_instances[channel];
    return instance;
}
