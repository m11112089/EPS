/*
 * batHeater.c
 *
 *  Created on: Dec 19, 2023
 *      Author: bensh
 */

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <batHeater.h>


//*****************************************************************************
// List of Variables
//*****************************************************************************


uint8_t heaterPackStatus[3] = {0, 0, 0}; // Initialize all heater statuses to 0

//*****************************************************************************
// See batHeater.h for details of how to use this function.
//*****************************************************************************
uint8_t enableBatHeater(uint8_t batPack, uint8_t heaterStatus)
{
    uint8_t result;

    uint8_t gpio_port;
    uint8_t gpio_pin;

    switch(batPack) {
        case PACK_1:
            gpio_port = GPIO_PORT_P8;
            gpio_pin = GPIO_PIN1;
            break;
        case PACK_2:
            gpio_port = GPIO_PORT_P8;
            gpio_pin = GPIO_PIN2;
            break;
        case PACK_3:
            gpio_port = GPIO_PORT_P8;
            gpio_pin = GPIO_PIN3;
            break;
        default:
            break;
    }

    GPIO_setAsOutputPin(gpio_port, gpio_pin);

    switch(heaterStatus) {
        case TURN_ON_HEATER:
            GPIO_setOutputHighOnPin(gpio_port, gpio_pin);
            heaterPackStatus[batPack-1] = 1 ;
            result = SUCCESSFUL;
            break;
        case TURN_OFF_HEATER:
            GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
            heaterPackStatus[batPack-1] = 0 ;
            result = SUCCESSFUL;
            break;
        case AUTO_HEATER:
            // TBD
            break;
        default:
            result = FAILED;
            break;
    }

    return result;
}

uint8_t set_battery_heater(uint8_t heater_ch, uint8_t heater_state)
{
    // Get heater channel
    pack_list_t channel;
    // bit offset
    uint8_t shift = 0;
    switch(heater_ch){
        case(0x00):
            channel = PACK_1;
            shift = 6;
            break;
        case(0x40):
            channel = PACK_2;
            shift = 4;
            break;
        case(0x80):
            channel = PACK_3;
            shift = 2;
            break;
    }

    // Set heater state
    heater_status_list_t state;
    switch (heater_state){
        case 0x80:
            state = TURN_ON_HEATER;
            // Update the BMU Configuration
            bmuConfig.heaterConfig &=~(0b11 << shift);
            bmuConfig.heaterConfig |= (0b10 << shift);
            break;
        case 0x00:
            state = TURN_OFF_HEATER;
            // Update the BMU Configuration
            bmuConfig.heaterConfig &=~(0b11 << shift);
            bmuConfig.heaterConfig |= (0b01 << shift);
            break;
    }

    // Do the command
    enableBatHeater(channel, state);

    return 0;
}




//*****************************************************************************
// See batHeater.h for details of how to use this function.
//*****************************************************************************
uint8_t heaterController
(
    uint8_t batPack,
    uint8_t batTemp1[2], 
    uint8_t batTemp2[2]  
)
{
    //convert temperature data to 16-bit value
    // uint16_t TS1_temp = (batTemp1[0] << 8) | batTemp1[1];
    // uint16_t TS3_temp = (batTemp2[0] << 8) | batTemp2[1];




    // // // Combine heater_minTempActivation_Msb and heater_minTempActivation_Lsb into 16-bit value
    // uint16_t minTempActivation = (bmuConfig.heater_minTempActivation_Msb << 8) | bmuConfig.heater_minTempActivation_Lsb;
    // // // Combine heater_maxTempDeactivation_Msb and heater_maxTempDeactivation_Lsb into 16-bit value 
    // uint16_t maxTempDeactivation = (bmuConfig.heater_maxTempDeactivation_Msb << 8) | bmuConfig.heater_maxTempDeactivation_Lsb;

    // // Get battery temperature data from BQ40z50
    // //uint8_t* batteryData = batteryDAStatus2(CN42_B2_I2C);


    // switch(batPack) {
    //     case(PACK_1):
    //         // Check if either temperature exceeds the minimum activation threshold to turn on the heater
    //         if ((TS1_temp < minTempActivation) && heaterPackStatus[PACK_1-1] == 0)
    //         {
    //             enableBatHeater(PACK_1, TURN_ON_HEATER); // Turn on heater for Pack 1
    //             #if DISPLAY_DEBUG_INFO == 1
    //                 printk("Heater Pack 1 is ON auto\n");
    //             #endif

    //         }
    //         // Check if both temperatures exceed the maximum deactivation threshold to turn off the heater
    //         else if ((TS1_temp > maxTempDeactivation) && heaterPackStatus[PACK_1-1] == 1) {
    //             enableBatHeater(PACK_1, TURN_OFF_HEATER); // Turn off heater for Pack 1
    //             #if DISPLAY_DEBUG_INFO == 1
    //                 printk("Heater Pack 1 is OFF auto\n");
    //             #endif
    //         }
    //         break;

    //     case(PACK_2):
            
    //         if ((TS1_temp < minTempActivation) && heaterPackStatus[PACK_2-1] == 0) {
    //             enableBatHeater(PACK_2, TURN_ON_HEATER); // Turn on heater for Pack 2
    //             #if DISPLAY_DEBUG_INFO == 1
    //                 printk("Heater Pack 2 is ON auto\n ");
    //             #endif

    //         }
    //         else if ((TS1_temp > maxTempDeactivation) && heaterPackStatus[PACK_2-1] == 1) {
    //             enableBatHeater(PACK_2, TURN_OFF_HEATER); // Turn off heater for Pack 2

    //             #if DISPLAY_DEBUG_INFO == 1
    //                 printk("Heater Pack 2 is OFF auto\n");
    //             #endif
    //         }
    //         break;

    //     case(PACK_3):
            
    //         if ((TS3_temp < minTempActivation) && heaterPackStatus[PACK_3-1] == 0) {
    //             enableBatHeater(PACK_3, TURN_ON_HEATER); // Turn on heater for Pack 3
    //             #if DISPLAY_DEBUG_INFO == 1
    //                 printk("Heater Pack 3 is ON auto\n");
    //             #endif

    //         }
    //         else if ((TS3_temp > maxTempDeactivation) && heaterPackStatus[PACK_3-1] == 1) 
    //          {
    //             enableBatHeater(PACK_3, TURN_OFF_HEATER); // Turn off heater for Pack 3
    //             #if DISPLAY_DEBUG_INFO == 1
    //                 printk("Heater Pack 3 is OFF auto\n");
    //             #endif
    //         }
    //         break;

    //     default:
            
    //         return 1; 
    // }

    // // Return success code
    // return 0;
}



//*****************************************************************************

// uint8_t heaterSelfCheck()
// {
//         // uint8_t batTemp1[2];  // Array to store two temperature values for batTemp1
//         // uint8_t batTemp2[2];  // Array to store two temperature values for batTemp2


//         uint8_t batTemp1_1[2];  // Array to store two temperature values for batTemp1
//         uint8_t batTemp2_1[2];  // Array to store two temperature values for batTemp2

//         uint8_t batTemp1_2[2];  // Array to store two temperature values for batTemp1
//         uint8_t batTemp2_2[2];  // Array to store two temperature values for batTemp2

//         uint8_t batTemp1_3[2];  // Array to store two temperature values for batTemp1
//         uint8_t batTemp2_3[2];  // Array to store two temperature values for batTemp2

//         batTemp1_1[0] = analogHkDataPckt.pack1Temp1_Msb;
//         batTemp1_1[1] = analogHkDataPckt.pack1Temp1_Lsb;
//         batTemp2_1[0] = analogHkDataPckt.pack1Temp2_Msb;
//         batTemp2_1[1] = analogHkDataPckt.pack1Temp2_Lsb;
//         batTemp1_2[0] = analogHkDataPckt.pack2Temp1_Msb;
//         batTemp1_2[1] = analogHkDataPckt.pack2Temp1_Lsb;
//         batTemp2_2[0] = analogHkDataPckt.pack2Temp2_Msb;
//         batTemp2_2[1] = analogHkDataPckt.pack2Temp2_Lsb;
//         batTemp1_3[0] = analogHkDataPckt.pack3Temp1_Msb;
//         batTemp1_3[1] = analogHkDataPckt.pack3Temp1_Lsb;
//         batTemp2_3[0] = analogHkDataPckt.pack3Temp2_Msb;
//         batTemp2_3[1] = analogHkDataPckt.pack3Temp2_Lsb;
        

//         // For PACK_1
//         if (((bmuConfig.heaterConfig >> 6) & 0x03) == 0x00){
//             heaterController(PACK_1, batTemp1_1, batTemp2_1);
//         }
//         else if (((bmuConfig.heaterConfig >> 4) & 0x03) == 0x00){
//         // For PACK_2
//             heaterController(PACK_2, batTemp1_2, batTemp2_2);
//         }
//         // For PACK_3
//         else if (((bmuConfig.heaterConfig >> 2 ) & 0x03) == 0x00){
//             heaterController(PACK_3, batTemp1_3, batTemp2_3);
//         }
//         return 0;
// } //


