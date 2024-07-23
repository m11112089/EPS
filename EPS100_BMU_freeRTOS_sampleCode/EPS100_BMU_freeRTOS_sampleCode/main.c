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

//  # TI includes #  //
#include "driverlib.h"

//  # Lisco includes #  //
#include <sysSetup.h>
#include <freeRtosFunctions.h>
#include <interfaceUart.h>
#include <taskCheck.h>

// ****************************************************************************
// List of Variables
// ****************************************************************************
/* The heap is allocated here so the "persistent" qualifier can be used.  This
requires configAPPLICATION_ALLOCATED_HEAP to be set to 1 in FreeRTOSConfig.h.
See http://www.freertos.org/a00111.html for more information. */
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
    "\nWelcome to Liscotech EPS-BMU Console v0.1.\n\n";

// ****************************************************************************
// @brief Task Init .:. Perform the BMU board initialization, create tasks and
// start freeRTOS scheduler.
//
// @param none
// @return none
// ****************************************************************************
void taskInit(void *param);
void taskInit(void *param)
{
    //  # Print welcome message #  //
    //printk(liscotech);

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

    /*while(1) {
        wait_ms(1000);
        enableBatCharger(BQ25798_1, ENABLE_CHARGE);
        //  # JEITA algorithm reduces the charging current during cold and hot temp #  //
        setNTCControl0Param(JEITA_VOVP_UNCHANGED,
                            JEITA_IOCP_UNCHANGED,
                            JEITA_IOCP_UNCHANGED);
        //  # Cool Temp is set to 10C and Warm Temp is set to 40C #  //
        setNTCControl1Param(TEMP_COOL_THRESHOLD_10C,
                            TEMP_WARM_THRESHOLD_55C,
                            TEMP_HOT_THRESHOLD_65C,
                            TEMP_COLD_THRESHOLD_MINUS_10C,
                            IGNORE_TEMP);
        printk("testing\n");
    }*/

    //__bis_SR_register(LPM0_bits | GIE);     // Enter LPM0 w/ interrupts
    //__no_operation();
    return 0;
}
