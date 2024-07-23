/*
 * taskSoh.c
 *
 *  Created on: Apr 1, 2024
 *      Author: bensh
 */

// ****************************************************************************
// INCLUDES
// ****************************************************************************
#include <taskSoh.h>

// timerCounter = 125 for 0.5s
// timerCounter = 250 for 1s
// timerCounter = 1000 for 4s
// timerCounter = 2500 for 10s
uint16_t timerCounter = 0;

QueueHandle_t sohQueue;
uint8_t sohByte;

#define sohPeriodInSec   3
#define sohTimerCounter  250*sohPeriodInSec

// ****************************************************************************
// See taskSoh.h for details of how to use this function.
// ****************************************************************************
void taskSoh(void *pvParameters)
{
    timerCounter = 0;
    sohQueue = xQueueCreate(1, sizeof(uint8_t));
    configASSERT(sohQueue != NULL);

    while(1)
    {
        if(xQueueReceive( sohQueue, &sohByte, ( TickType_t ) portMAX_DELAY ) == pdTRUE) {
            if ( xSohSem != NULL) {
                if ( xSemaphoreTake( xSohSem, ( TickType_t )100 == pdTRUE)) {
                    //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, 0xFF);
                    getAllAdcData();
                    xSemaphoreGive( xSohSem);
                }
            }
            //getAdcData();
        } else {
            vTaskDelay(100);
        }
    }

    vTaskDelete(0);
}

// ****************************************************************************
// See taskSoh.h for details of how to use this function.
// ****************************************************************************
uint8_t sohTimerInit(void) {
    timerInit(TB0);
    enableTimer(TB0);
    //TB0CCTL0 = CCIE;                        // TBCCR0 interrupt enabled
    //TB0CCR0 = 65535;
    //TB0CTL = TBSSEL__SMCLK | MC__CONTINOUS; // SMCLK, continuous mode
    return 0;
}

//******************************************************************************
// TIMER B0 Interrupt **********************************************************
//******************************************************************************
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector = TIMER0_B0_VECTOR
__interrupt void Timer0_B0_ISR (void)
#elif defined(__GNUC__)
void __attribute__ ((interrupt(TIMER0_B0_VECTOR))) Timer0_B0_ISR (void)
#else
#error Compiler not supported!
#endif
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if (timerCounter == sohTimerCounter) {
        uint8_t sohByte = 0xE0;
        xQueueSendFromISR( sohQueue, &sohByte, &xHigherPriorityTaskWoken );
        timerCounter = 0;
    } else {
        timerCounter++;
    }
    TB0CCR0 += 65535;                       // Add Offset to TBCCR0
    portYIELD_FROM_ISR( xHigherPriorityTaskWoken );
}



