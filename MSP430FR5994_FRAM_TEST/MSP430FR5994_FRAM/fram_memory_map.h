/*
 * fram_memory_map.h
 *
 *  Created on: Feb 23, 2024
 *      Author: bensh
 */

#ifndef FRAM_MEMORY_MAP_H_
#define FRAM_MEMORY_MAP_H_

// ****************************************************************************
// Declare variables which will be stored in FRAM
// @brief Here you will see an example how to declare a variable that will be
//  stored in FRAM.
// ****************************************************************************
//#define FRAM_DUMMY_DATA_OFFSET          0x8000
//#define FRAM_DUMMY_DATA                ((uint8_t*)FRAM_DUMMY_DATA_OFFSET)

#if defined(__TI_COMPILER_VERSION__)
    #pragma PERSISTENT(FRAM_write)
    #pragma location = 0x20000;
    uint8_t FRAM_write[1] = {0x00};
#elif defined(__IAR_SYSTEMS_ICC__)
    __persistent unsigned long FRAM_write[WRITE_SIZE] = {0};
#elif defined(__GNUC__)
    unsigned long __attribute__((persistent)) FRAM_write[WRITE_SIZE] = {0};
#else
    #error Compiler not supported!
#endif

#if defined(__TI_COMPILER_VERSION__)
int _system_pre_init(void)
#elif defined(__IAR_SYSTEMS_ICC__)
int __low_level_init(void)
#elif defined(__GNUC__)
int __attribute__((naked, section(".crt_0000init"), used)) _system_pre_init(void)
#endif
{
    /* Insert your low-level initializations here */

    /* Disable Watchdog timer to prevent reset during */
    /* long variable initialization sequences. */
    //WDTCTL = WDTPW | WDTHOLD;

    // Enable global FRAM memory protection as early as possible
    //FRCTL0 = FRCTLPW | WPROT;

    /*==================================*/
    /* Choose if segment initialization */
    /* should be done or not.           */
    /* Return: 0 to omit initialization */
    /* 1 to run initialization          */
    /*==================================*/
    return 1;
}




#endif /* FRAM_MEMORY_MAP_H_ */

