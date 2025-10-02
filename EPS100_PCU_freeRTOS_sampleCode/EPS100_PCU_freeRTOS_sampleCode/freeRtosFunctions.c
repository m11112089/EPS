/*
 * freeRtosFunctions.c
 *
 *  Created on: Oct 17, 2023
 *      Author: bensh
 */

// ****************************************************************************
// List of Includes
// ****************************************************************************
#include <freeRtosFunctions.h>
#include "source/printk.h"
#include "liscoDriver/msp430_uart.h"
#include "source/adc.h"
#include "liscoDriver/msp430_i2c.h"

// ****************************************************************************
// List of Functions
// ****************************************************************************

// ****************************************************************************
// See freeRtosFunctions.h for details of how to use this function.
// ****************************************************************************
void vApplicationMallocFailedHook( void )
{
    /* Called if a call to pvPortMalloc() fails because there is insufficient
    free memory available in the FreeRTOS heap.  pvPortMalloc() is called
    internally by FreeRTOS API functions that create tasks, queues, software
    timers, and semaphores.  The size of the FreeRTOS heap is set by the
    configTOTAL_HEAP_SIZE configuration constant in FreeRTOSConfig.h. */

    /* Force an assert. */
    //configASSERT( ( volatile void * ) NULL );
}

// ****************************************************************************
// See freeRtosFunctions.h for details of how to use this function.
// ****************************************************************************
extern uint8_t overflow;
void vApplicationStackOverflowHook( TaskHandle_t pxTask, char *pcTaskName )
{
    //( void ) pcTaskName;
    //( void ) pxTask;

    /* Run time stack overflow checking is performed if
    configCHECK_FOR_STACK_OVERFLOW is defined to 1 or 2.  This hook
    function is called if a stack overflow is detected.
    See http://www.freertos.org/Stacks-and-stack-overflow-checking.html */
    uart_send_str("Stack Overflow: rebooting\n ");
    
    // Set flag and reboot
    overflow = 1;

    // Disable interrupts
    __disable_interrupt();

    // Reboot (POR)
    PMMCTL0 = PMMPW | PMMSWPOR;

    /* Force an assert. */
    configASSERT( ( volatile void * ) NULL );
}

// ****************************************************************************
// See freeRtosFunctions.h for details of how to use this function.
// ****************************************************************************
void vApplicationIdleHook( void )
{
    //__bis_SR_register( LPM4_bits + GIE );
    //__no_operation();
}

void vApplicationTickHook( void )
{
    /*#if( mainCREATE_SIMPLE_BLINKY_DEMO_ONLY == 0 )
    {
        // Call the periodic event group from ISR demo.
        vPeriodicEventGroupsProcessing();

        // Call the code that 'gives' a task notification from an ISR.
        xNotifyTaskFromISR();
    }
    #endif*/
}

// ****************************************************************************
// See freeRtosFunctions.h for details of how to use this function.
// ****************************************************************************
/* The MSP430X port uses this callback function to configure its tick interrupt.
This allows the application to choose the tick interrupt source.
configTICK_VECTOR must also be set in FreeRTOSConfig.h to the correct
interrupt vector for the chosen tick interrupt source.  This implementation of
vApplicationSetupTimerInterrupt() generates the tick from timer A0, so in this
case configTICK_VECTOR is set to TIMER0_A0_VECTOR. */
void vApplicationSetupTimerInterrupt( void )
{
const unsigned short usACLK_Frequency_Hz = 32768;

    /* Ensure the timer is stopped. */
    TA0CTL = 0;

    /* Run the timer from the ACLK. */
    TA0CTL = TASSEL_1;

    /* Clear everything to start with. */
    TA0CTL |= TACLR;

    /* Set the compare match value according to the tick rate we want. */
    TA0CCR0 = usACLK_Frequency_Hz / configTICK_RATE_HZ;

    /* Enable the interrupts. */
    TA0CCTL0 = CCIE;

    /* Start up clean. */
    TA0CTL |= TACLR;

    /* Up mode. */
    TA0CTL |= MC_1;
}

void vConfigureTimerForRunTimeStats( void )
{
    /* Configure a timer that is used as the time base for run time stats.  See
    http://www.freertos.org/rtos-run-time-stats.html */

    /* Ensure the timer is stopped. */
    //TA1CTL = 0;

    /* Start up clean. */
    //TA1CTL |= TACLR;

    /* Run the timer from the ACLK/8, continuous mode, interrupt enable. */
    //TA1CTL = TASSEL_1 | ID__8 | MC__CONTINUOUS | TAIE;
}

/*#pragma vector=TIMER1_A1_VECTOR
__interrupt void v4RunTimeStatsTimerOverflow( void )
{
    TA1CTL &= ~TAIFG;

    // 16-bit overflow, so add 17th bit. //
    ulRunTimeCounterOverflows += 0x10000;
    __bic_SR_register_on_exit( SCG1 + SCG0 + OSCOFF + CPUOFF );
}*/


void vApplicationDaemonTaskStartupHook(void) {
    // Initialize UART (PCU <--> PDU)
    uartInit(CN48_A3_uart, BAUDRATE_9600, NO_PARITY, ONE_STOP_BIT);

    // Enable interrupt
    UCA3IE |= UCRXIE;
    __enable_interrupt();

    // Warm up the ADCs
    adc128Init(adc128_0);
    getAllAdcData();
    getAllAdcData();
}
