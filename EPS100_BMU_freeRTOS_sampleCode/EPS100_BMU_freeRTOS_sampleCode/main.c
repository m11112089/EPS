/**
 * ************************************************************************
 * 
 * @file main.c
 * @brief Entrance of the BMU firmware.
 * @details This file contains the main function of the BMU firmware, 
 *  including the initialization of the BMU board, the creation of tasks, 
 *  and the start of the FreeRTOS scheduler.
 * @author Wayne Lee
 * @date 2024-09-13
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


// List of Includes
/* Scheduler include files. */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
/* Standard demo includes, used so the tick hook can exercise some FreeRTOS
 * functionality in an interrupt. */
#include "EventGroupsDemo.h"
#include "TaskNotify.h"
/* LEDs - a historic name for "Parallel Port". */
#include "ParTest.h" // Is this necessary? (Wayne)

/* TI includes */
#include "driverlib.h"

/* User includes */
#include "freeRtosFunctions.h"
#include "source/global.h"
#include "source/sysSetup.h"
#include "source/taskCheck.h"
#include "source/taskSoh.h"
#include "source/taskConsole.h"
#include "source/taskI2cManager.h"
#include "source/printk.h"
#include "msp430_uart_dma.h"

// xTaskSohNotify is defined in taskSoh.c
extern TaskHandle_t xTaskSohNotify;

// Printk (Console UART) instance
uart_dma_tx_t *uartA1_tx = NULL;
uart_dma_tx_t *uartA3_tx = NULL;


// List of Variables
/** The heap is allocated here so the "persistent" qualifier can be used. 
 *  This requires configAPPLICATION_ALLOCATED_HEAP to be set to 1 in 
 *  FreeRTOSConfig.h. See http://www.freertos.org/a00111.html for more 
 *  information. */
#ifdef __ICC430__
    __persistent                    /* IAR version. */
#else
    #pragma PERSISTENT( ucHeap )    /* CCS version. */
#endif
uint8_t ucHeap[ configTOTAL_HEAP_SIZE ] = { 0 };

/* Used for maintaining a 32-bit run time stats counter from a 16-bit timer. */
volatile uint32_t ulRunTimeCounterOverflows = 0;

#pragma PERSISTENT( liscotech )
const char liscotech[] =
    "\n"
    " __     __   _____   ____   ______   _______  _____   _____   __  __ \n" //1
    "/\\ \\   /\\ \\ /\\  __\\ /\\  _\\ /\\  __ \\ /\\__  __\\/\\  __\\ /\\  __\\ /\\ \\/\\ \\ \n" //2
    "\\ \\ \\  \\ \\ \\\\ \\ \\_/_\\ \\ \\/ \\ \\ \\ \\ \\\\/_/\\ \\_/\\ \\ \\_/_\\ \\ \\_/ \\ \\ \\_\\ \\\n" //3
    " \\ \\ \\  \\ \\ \\\\ \\___ \\\\ \\ \\  \\ \\ \\ \\ \\  \\ \\ \\  \\ \\  __\\\\ \\ \\   \\ \\  __ \\ \n" //4
    "  \\ \\ \\__\\ \\ \\\\/___\\ \\\\ \\ \\__\\ \\ \\_\\ \\  \\ \\ \\  \\ \\ \\_/_\\ \\ \\___\\ \\ \\ \\ \\ \n" //5
    "   \\ \\___\\\\ \\_\\ /\\____\\\\ \\___\\\\ \\_____\\  \\ \\_\\  \\ \\____\\\\ \\____\\\\ \\_\\ \\_\\ \n" //6
    "    \\/___/ \\/_/ \\/____/ \\/___/ \\/_____/   \\/_/   \\/____/ \\/____/ \\/_/\\/_/ \n"
    "BOOT " __DATE__ " " __TIME__ "\n"
    "\nWelcome to Liscotech EPS-BMU Debugging Console v0.1.\n\n";


/**
 * ************************************************************************
 * @brief Initalize the rountine of the BMU firmware.
 * @details The jio
 * @author bensh
 * 
 * ************************************************************************
 * 
 * @param[in] pvParameters : the pointer to the parameters of the task.
 * 
 * @deprecated This function is deprecated for the reason of the procedure 
 *  optimization and the code simplification.
 * 
 * ************************************************************************
 */
void taskInit(void *pvParameters)
{
    //  # Print welcome message #  //
    // printk(liscotech);

    //  # Create Tasks #  //
    xTaskCreate(taskCmdCheck,
                "taskCheck",
                configMINIMAL_STACK_SIZE,
                0,
                tskIDLE_PRIORITY+1,
                NULL);

    //  # Delete itself #  //
    vTaskDelete(0);
}



/**
 * ************************************************************************
 * @brief Entrance of the BMU firmware.
 * @details The main function of the BMU firmware. \n
 *  1. Setup the system. \n
 *  2. Print the welcome message. (if DISPLAY_DEBUG_INFO is set.) \n
 *  3. Create task "taskCmdCheck". (defined in taskCheck.h) \n
 *  4. Start the FreeRTOS scheduler.
 * 
 * @author Wayne Lee
 * @date 2024-09-13
 * 
 * ************************************************************************
 * 
 * @note Tasks should be added here if other features are needed.
 * 
 * ************************************************************************
 */
int main(void){
    // Setup the system
    sysSetup();



    // Print welcome message
    #if DISPLAY_DEBUG_INFO == 1
        set_log_level(KERN_INFO);
        printk_raw(liscotech);

        uartA1_tx = uart_dma_init(DMA1);
    #endif

    // test
    uartA3_tx = uart_dma_init(DMA3);

//    if (uartA1_tx == NULL) {
//        while(1);
//    }
//
//    __enable_interrupt();
//
//    while (1) {
//        const char *msg = "(1) Hello DMA UART!\n\r\n\r";
//        uart_dma_send(uartA1_tx, (const uint8_t *)msg, strlen(msg));
//        wait_ms(30);
//        const char *test_msg =
//            "(2) The quick brown fox jumps over the lazy dog and tests DMA logic wrap\n\r"
//            "(2) Another line fills the buffer space carefully and precisely.\n\r"
//            "(2) Short lines add variability and help ensure alignment is correct.\n\r"
//            "(2) Long buffers may overflow if ring size checks are not enforced!\n\r"
//            "(2) Ending with a double newline ensures we test final flush behavior.\n\r\n\r";
//        uart_dma_send(uartA1_tx, (const uint8_t *)test_msg, strlen(test_msg));
//
//        wait_ms(400);
//    }


    //  # Get all adc measurements #  //

    /*xTaskCreate(taskInit,
                    "taskInit",
                    50,
                    0,
                    tskIDLE_PRIORITY,
                    NULL);*/

    // TB0CCTL0 = CCIE;                        // TBCCR0 interrupt enabled
    // TB0CCR0 = 65535;
    // TB0CTL = TBSSEL__SMCLK | MC__CONTINOUS; // SMCLK, continuous mode

    // Testing block for ADC
    // #if DISPLAY_DEBUG_INFO == 1
    //     int iii = 0;
    //     for (iii = 0; iii < 2; ++iii){
    //         getAllAdcData();
    //         debug_print_analog_housekeeping();
    //         clearHkCmd();
    //         debug_print_analog_housekeeping();
    //         wait_ms(2000);
    //    }
    // #endif

    // Create the task to receive commands from PDU
#if DISPLAY_DEBUG_INFO == 1
    xTaskCreate(taskConsole,
                "taskConsole",
                4*configMINIMAL_STACK_SIZE,
                0,
                tskIDLE_PRIORITY+3,
                NULL);
#endif

    BaseType_t result = i2c_task_init();
    configASSERT(result == pdPASS);

    xTaskCreate(taskCmdCheck,
                "taskCheck",
                4*configMINIMAL_STACK_SIZE,
                0,
                tskIDLE_PRIORITY+1,
                NULL);

    // Create the task to do SOH routine
    xTaskCreate(taskSoh,
                "taskSoh",
                4*configMINIMAL_STACK_SIZE,
                0,
                tskIDLE_PRIORITY+2,
                &xTaskSohNotify);


    // Start the FreeRTOS scheduler
    vTaskStartScheduler();
	
    // Should never reach here
	return 0;
}


// Timer0_B0 interrupt service routine
// uint16_t timerCounter = 0;

/**
 * ************************************************************************ 
 * @brief Interrupt Service Routine for handling Timer0_B0.
 * @details This ISR is designed to handle the specific requirements of
 *  Timer0_B0 and assumes integration with FreeRTOS for task management.
 * 
 * @author bensh
 * @deprecated This ISR is deprecated and replaced by Timer1_A0_ISR() in 
 *  taskSoh.c.
 * 
 * ************************************************************************
 *
 * @param[in] none
 * 
 * @return none
 * 
 * @note TBC.
 * 
 * 
 * ************************************************************************
 */
// static int iiii = 0;
// #if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
// #pragma vector = TIMER0_B0_VECTOR
// __interrupt void Timer0_B0_ISR (void)
// #elif defined(__GNUC__)
// void __attribute__ ((interrupt(TIMER0_B0_VECTOR))) Timer0_B0_ISR (void)
// #else
// #error Compiler not supported!
// #endif
// {
//    // Add Offset to TBCCR0
// //    TB0CCR0 += 65535;
//    printk("kick_B0...\n");

//    switch(iiii){
//    case 0:
//        iiii++;
//        enableBatHeater(PACK_3, TURN_ON_HEATER);
//        printk("on\n");
//        break;
//    case 1:
//        iiii--;
//        enableBatHeater(PACK_3, TURN_OFF_HEATER);
//        printk("off\n");
//        break;
//    }

//    if (timerCounter == 125) {
//        timerCounter = 0;
//        enableBatteryCharging(CHARGER_3, ENABLE_CHARGE);
//        //  # JEITA algorithm reduces the charging current during cold and hot temp #  //
//        setNTCControl0Param(JEITA_VOVP_UNCHANGED,
//                            JEITA_IOCP_UNCHANGED,
//                            JEITA_IOCP_UNCHANGED);
//        //  # Cool Temp is set to 10C and Warm Temp is set to 40C #  //
//        setNTCControl1Param(TEMP_COOL_THRESHOLD_10C,
//                            TEMP_WARM_THRESHOLD_55C,
//                            TEMP_HOT_THRESHOLD_65C,
//                            TEMP_COLD_THRESHOLD_MINUS_10C,
//                            IGNORE_TEMP);
//    } else {
//        timerCounter++;
//    }
// }

