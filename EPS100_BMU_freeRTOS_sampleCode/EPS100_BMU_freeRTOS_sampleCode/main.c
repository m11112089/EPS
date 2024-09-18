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
#include <freeRtosFunctions.h>
#include <global.h>
#include <sysSetup.h>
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
    "\nWelcome to Liscotech EPS-BMU Debugging Console v0.1.\n\n";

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
int main(void)
{
    sysSetup();

    //  # Get all adc measurements #  //

    /*xTaskCreate(taskInit,
                    "taskInit",
                    50,
                    0,
                    tskIDLE_PRIORITY,
                    NULL);*/

    TB0CCTL0 = CCIE;                        // TBCCR0 interrupt enabled
    TB0CCR0 = 65535;
    TB0CTL = TBSSEL__SMCLK | MC__CONTINOUS; // SMCLK, continuous mode

    #if DISPLAY_DEBUG_INFO == 1
        printk(liscotech);
    #endif

    xTaskCreate(taskCmdCheck,
                "taskCheck",
                configMINIMAL_STACK_SIZE,
                0,
                tskIDLE_PRIORITY+1,
                NULL);


    //  # Start Scheduler #  //
    vTaskStartScheduler();
	
	return 0;
}

uint16_t timerCounter = 0;
// Timer0_B0 interrupt service routine
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector = TIMER0_B0_VECTOR
__interrupt void Timer0_B0_ISR (void)
#elif defined(__GNUC__)
void __attribute__ ((interrupt(TIMER0_B0_VECTOR))) Timer0_B0_ISR (void)
#else
#error Compiler not supported!
#endif
{
    TB0CCR0 += 65535;                       // Add Offset to TBCCR0
    if (timerCounter == 125) {
        timerCounter = 0;
        enableBatteryCharging(CHARGER_3, ENABLE_CHARGE);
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
    } else {
        timerCounter++;
    }
}

