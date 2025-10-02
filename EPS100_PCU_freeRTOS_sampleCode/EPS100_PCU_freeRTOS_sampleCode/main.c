/******************************************************************************
 * This project provides two demo applications.  A simple blinky style project,
 * and a more comprehensive test and demo application.  The
 * mainCREATE_SIMPLE_BLINKY_DEMO_ONLY setting (defined in this file) is used to
 * select between the two.  The simply blinky demo is implemented and described
 * in main_blinky.c.  The more comprehensive test and demo application is
 * implemented and described in main_full.c.
 *
 * This file implements the code that is not demo specific, including the
 * hardware setup and standard FreeRTOS hook functions.
 *
 * ENSURE TO READ THE DOCUMENTATION PAGE FOR THIS PORT AND DEMO APPLICATION ON
 * THE http://www.FreeRTOS.org WEB SITE FOR FULL INFORMATION ON USING THIS DEMO
 * APPLICATION, AND ITS ASSOCIATE FreeRTOS ARCHITECTURE PORT!
 */

//*****************************************************************************
// List of Includes
//*****************************************************************************
/* Scheduler include files. */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* Standard demo includes, used so the tick hook can exercise some FreeRTOS
functionality in an interrupt. */
#include "EventGroupsDemo.h"
#include "TaskNotify.h"
#include "ParTest.h" /* LEDs - a historic name for "Parallel Port". */

/* TI includes. */
#include "driverlib.h"

/* Lisco includes. */
#include "source/sysSetup.h"
#include <freeRtosFunctions.h>
#include "liscoDriver/msp430_uart.h"
#include "source/taskCheck.h"
#include "source/taskSoh.h"
#include "source/printk.h"

// xTaskSohNotify is defined in taskSoh.c
extern TaskHandle_t xTaskSohNotify;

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

//  # Welcome Message #  //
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
    "\nWelcome to Liscotech EPS-PCU Debugging Console v0.1.\n\n";

// ****************************************************************************
// List of Functions
// ****************************************************************************
void taskInit(void *param);

void watchDog(void *pvParameters) {
    //Set initial state of Watchdog enable pin
    GPIO_setAsOutputPin(GPIO_PORT_P5, GPIO_PIN6);
    GPIO_setOutputLowOnPin(GPIO_PORT_P5, GPIO_PIN6);

    static uint8_t togglePin27 = 0;

    while (1) {
        if (togglePin27 == 0) {
            GPIO_setOutputHighOnPin(GPIO_PORT_P5, GPIO_PIN6);
            togglePin27 = 1;
            // printk("tic\n",0);
        } else {
            GPIO_setOutputLowOnPin(GPIO_PORT_P5, GPIO_PIN6);
            togglePin27 = 0;
            // printk("toc\n",0);
        }
        vTaskDelay(pdMS_TO_TICKS(250));
    }

    vTaskDelete(NULL);
}

TaskHandle_t xtaskCmdCheck = NULL;
TaskHandle_t xtaskWDT = NULL;
TaskHandle_t xtaskMon = NULL;


#if DISPLAY_DEBUG_INFO == 1
void vMonitorTask(void *pvParameters) {
    for (;;) {
        UBaseType_t cmd_watermark = uxTaskGetStackHighWaterMark(xtaskCmdCheck);
        UBaseType_t soh_watermark = uxTaskGetStackHighWaterMark(xTaskSohNotify);
        UBaseType_t wdt_watermark = uxTaskGetStackHighWaterMark(xtaskWDT);
        UBaseType_t mon_watermark = uxTaskGetStackHighWaterMark(xtaskMon);
        size_t freeHeap = xPortGetFreeHeapSize();
        printk(KERN_NOTICE "free stack: %lu, %lu, %lu, %lu words, heap: %zu\n",
               (unsigned long)cmd_watermark,
               (unsigned long)soh_watermark,
               (unsigned long)wdt_watermark,
               (unsigned long)mon_watermark,
               freeHeap >> 2
               );

        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
#endif

// ****************************************************************************
// main function
// ****************************************************************************
// reset flag due to FreeRTOS application stack overflow
#pragma PERSISTENT ( overflow )
uint8_t overflow = 0;

int main( void )
{
    //  # Configure the hardware #  //
    sysSetup();

    set_log_level(KERN_DEBUG);

    //  # Print welcome message #  //
    printk_raw(liscotech);

    //  # Create Tasks #  //
    xTaskCreate(taskCmdCheck,
                "taskCheck",
                2048,
                0,
                tskIDLE_PRIORITY+2,
                &xtaskCmdCheck);

    // Create the task to do SOH routine
    xTaskCreate(taskSoh,
                "taskSoh",
                2048,
                0,
                tskIDLE_PRIORITY+2,
                &xTaskSohNotify);

    xTaskCreate(watchDog,
                "watchDog",
                512,
                0,
                tskIDLE_PRIORITY+3,
                &xtaskWDT);

#if DISPLAY_DEBUG_INFO
    xTaskCreate(vMonitorTask,
                "monitor",
                512,
                0,
                tskIDLE_PRIORITY+1,
                &xtaskMon);
#endif


    //  # Start Scheduler #  //
    vTaskStartScheduler();

    return 0;
}
