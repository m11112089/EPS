//*****************************************************************************
// List of Includes
//*****************************************************************************
//  # Scheduler include files. #  //
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "semphr.h"
#include "EventGroupsDemo.h"
#include "TaskNotify.h"
#include "ParTest.h" /* LEDs - a historic name for "Parallel Port". */

//  # TI includes. #  //
#include "driverlib.h"

//  # Lisco includes. #  //
#include <freeRtosFunctions.h>
#include <msp430_uart.h>
#include <sysSetup.h>
#include <taskSoh.h>
#include <taskParse.h>
#include "source/printk.h"
#include "source/taskConsole.h"

// xTaskSohNotify is defined in taskSoh.c
extern TaskHandle_t xTaskSohNotify;
extern uint8_t RX_DMA_Buffer1[8];

// Printk (Console UART) instance
uart_dma_tx_t *uartA3_tx = NULL;
uart_dma_tx_t *uartA1_rx = NULL;

// ****************************************************************************
// List of Variables
// ****************************************************************************
/* The heap is allocated here so the "persistent" qualifier can be used.  This
requires configAPPLICATION_ALLOCATED_HEAP to be set to 1 in FreeRTOSConfig.h.
See http://www.freertos.org/a00111.html for more information. */
#ifdef __ICC430__
	__persistent 					/* IAR version. */
#else
	#pragma PERSISTENT( ucHeap ) 	/* CCS version. */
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
    "\nWelcome to Liscotech EPS-PDU Console v0.2.\n\n";

SemaphoreHandle_t xSohSem = NULL;

// ****************************************************************************
// List of Functions
// ****************************************************************************
void taskInit(void *param);

void watchDog(void *pvParameters) {
    //Set initial state of Watchdog enable pin
    GPIO_setAsOutputPin(GPIO_PORT_P2, GPIO_PIN7);
    GPIO_setOutputLowOnPin(GPIO_PORT_P2, GPIO_PIN7);

    static uint8_t togglePin27 = 0;

    while (1) {
        if (togglePin27 == 0) {
            GPIO_setOutputHighOnPin(GPIO_PORT_P2, GPIO_PIN7);
            togglePin27 = 1;
            // printk("tic\n",0);
        } else {
            GPIO_setOutputLowOnPin(GPIO_PORT_P2, GPIO_PIN7);
            togglePin27 = 0;
            // printk("toc\n",0);
        }
        vTaskDelay(pdMS_TO_TICKS(250));
    }

    vTaskDelete(NULL);
}

// ****************************************************************************
// main function
// ****************************************************************************
int main( void )
{
    //  # Configure the hardware #  //
    sysSetup();

    //  # printk level #  //
    set_log_level(KERN_INFO);

    //  # Print welcome message #  //
    printk_raw(liscotech);


    // debugging port
    uartA3_tx = uart_dma_init(DMA3);
//    uartA1_rx = uart_dma_init(DMA1);
//    enable_DMA(uartA1_rx);
//    uart_dma_receive(uartA1_rx, RX_DMA_Buffer, 256);


    //  # Cross-Task communications variables #  //
    xSohSem = xSemaphoreCreateBinary();
    xSemaphoreGive(xSohSem);

    //  # Create Tasks #  //
#if DISPLAY_DEBUG_INFO == 1
    xTaskCreate(taskConsole,
                "taskConsole",
                2*configMINIMAL_STACK_SIZE,
                0,
                tskIDLE_PRIORITY+3,
                NULL);
#endif

    xTaskCreate(watchDog,
                "watchDog",
                configMINIMAL_STACK_SIZE,
                0,
                tskIDLE_PRIORITY+3,
                NULL);

    //  # Create Tasks #  //
    xTaskCreate(taskParse,
                "taskParse",
                6*configMINIMAL_STACK_SIZE,
                0,
                tskIDLE_PRIORITY+3,
                NULL);

    //  # Create Tasks #  //
    xTaskCreate(taskSoh,
                "taskSoh",
                2*configMINIMAL_STACK_SIZE,
                0,
                tskIDLE_PRIORITY+3,
                &xTaskSohNotify);



    //  # Start Scheduler #  //
    vTaskStartScheduler();

	return 0;
}

// ****************************************************************************
// Task Init
// @brief Peform system initialization
// @param none
// @return none
// ****************************************************************************
// void taskInit(void *param)
// {
//     //  # Print welcome message #  //
//     printk(liscotech);

//     //  # Cross-Task communications variables #  //
//     xSohSem = xSemaphoreCreateBinary();
//     xSemaphoreGive(xSohSem);

//     //  # Create Tasks #  //
//     /*xTaskCreate(taskCmdCheck,
//                 "taskCheck",
//                 configMINIMAL_STACK_SIZE,
//                 0,
//                 tskIDLE_PRIORITY+3,
//                 NULL);*/

//     //  # Create Tasks #  //
//     xTaskCreate(taskSoh,
//                 "taskSoh",
//                 configMINIMAL_STACK_SIZE,
//                 0,
//                 tskIDLE_PRIORITY+3,
//                 NULL);

//     //  # Create Tasks #  //
//     xTaskCreate(taskParse,
//                 "taskParse",
//                 2*configMINIMAL_STACK_SIZE,
//                 0,
//                 tskIDLE_PRIORITY+3,
//                 NULL);

//     //  # Delete itself #  //
//     vTaskDelete(0);
// }
