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
#include <sysSetup.h>
#include <freeRtosFunctions.h>
#include <interfaceUart.h>
#include <taskCheck.h>
#include <taskPcu.h>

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
    "\nWelcome to Liscotech EPS-PDU Console v0.1.\n\n";

// ****************************************************************************
// List of Functions
// ****************************************************************************
void taskInit(void *param);

// ****************************************************************************
// main function
// ****************************************************************************
int main( void )
{
    //  # Configure the hardware #  //
    sysSetup();

    xTaskCreate(taskInit,
                "taskInit",
                50,
                0,
                tskIDLE_PRIORITY,
                NULL);

    //  # Start Scheduler #  //
    vTaskStartScheduler();

    //__bis_SR_register(LPM3_bits | GIE);     // Enter LPM0 w/ interrupts
    //__no_operation();
	return 0;
}

// ****************************************************************************
// Task Init
// @brief Peform system initialization
// @param none
// @return none
// ****************************************************************************
void taskInit(void *param)
{
    //  # Print welcome message #  //
    printk(liscotech);

    //  # Create Tasks #  //
    xTaskCreate(taskCmdCheck,
                "taskCheck",
                configMINIMAL_STACK_SIZE,
                0,
                tskIDLE_PRIORITY+1,
                NULL);

    //xTaskCreate(taskPcuCheck,
    //          "pcuCheck",
    //          configMINIMAL_STACK_SIZE,
    //          0,
    //          tskIDLE_PRIORITY+2,
    //          NULL);

    //  # Delete itself #  //

    vTaskDelete(0);
}
