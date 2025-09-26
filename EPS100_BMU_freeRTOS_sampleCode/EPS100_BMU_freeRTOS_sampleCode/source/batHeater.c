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
#include "source/printk.h"


//*****************************************************************************
// List of Variables
//*****************************************************************************


uint8_t heaterPackStatus[3] = {0, 0, 0}; // Initialize all heater statuses to 0

uint8_t batTemp1_1[2];  // Array to store two temperature values for batTemp1 pack 1
uint8_t batTemp2_1[2];  // Array to store two temperature values for batTemp2 pack 1

uint8_t batTemp1_2[2];  // Array to store two temperature values for batTemp1 pack 2
uint8_t batTemp2_2[2];  // Array to store two temperature values for batTemp2 pack 2

uint8_t batTemp1_3[2];  // Array to store two temperature values for batTemp1 pack 3
uint8_t batTemp2_3[2];  // Array to store two temperature values for batTemp2 pack 3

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
            #if DISPLAY_DEBUG_INFO == 1
            printk(KERN_DEBUG "Heater on\n");
            #endif 

            break;
        case TURN_OFF_HEATER:
            GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
            heaterPackStatus[batPack-1] = 0 ;
            result = SUCCESSFUL;
            #if DISPLAY_DEBUG_INFO == 1
            printk(KERN_DEBUG "Heater off\n");
            #endif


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


    //Turn off auto controller
//    if (channel == PACK_1) {
//           bmuConfig.heaterConfig = (bmuConfig.heaterConfig & 0x3F) | (0x01 << 6);
//        }
//        else if (channel == PACK_2) {
//            bmuConfig.heaterConfig = (bmuConfig.heaterConfig & 0xCF) | (0x01 << 4);
//        }
//        else if (channel == PACK_3) {
//            bmuConfig.heaterConfig = (bmuConfig.heaterConfig & 0xF3) | (0x01 << 2);
//        }
    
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
    uint16_t TS1_temp, 
    uint16_t TS3_temp
)
{
    //convert temperature data to 16-bit value
    // uint16_t TS1_temp = (batTemp1[0] << 8) | batTemp1[1];
    // uint16_t TS3_temp = (batTemp2[0] << 8) | batTemp2[1];

    // // Combine heater_minTempActivation_Msb and heater_minTempActivation_Lsb into 16-bit value
    uint16_t minTempActivation = (bmuConfig.heater_minTempActivation_Msb << 8) 
                                | bmuConfig.heater_minTempActivation_Lsb;
    // // Combine heater_maxTempDeactivation_Msb and heater_maxTempDeactivation_Lsb into 16-bit value 
    uint16_t maxTempDeactivation = (bmuConfig.heater_maxTempDeactivation_Msb << 8) 
                                | bmuConfig.heater_maxTempDeactivation_Lsb;

    // Determine which temperature sensor to use based on the battery pack
    // The temperature to determine the status of heaters requires negotiation
    // uint16_t currentTemp = (batPack == PACK_3) ? TS3_temp : TS1_temp;
    uint16_t currentTemp = TS3_temp;


    // Check heater status and control the heater
    if (currentTemp < MIN_VALID_TEMP || currentTemp > MAX_VALID_TEMP) { // 2081 = -65 deg, 3981 = 125 deg
        return 1;
    }

    if (currentTemp < minTempActivation && heaterPackStatus[batPack - 1] == 0) {
        // Turn on the heater if below the minimum temperature
        enableBatHeater(batPack, TURN_ON_HEATER);
        heaterPackStatus[batPack - 1] = 1; 
        #if DISPLAY_DEBUG_INFO == 1
            printk(KERN_DEBUG "Auto Heater %d is on\n", batPack);
        #endif
    } else if (currentTemp > maxTempDeactivation && heaterPackStatus[batPack - 1] == 1) {
        // Turn off the heater if above the maximum temperature
        enableBatHeater(batPack, TURN_OFF_HEATER);
        heaterPackStatus[batPack - 1] = 0; 
        #if DISPLAY_DEBUG_INFO == 1
            printk(KERN_DEBUG "Auto Heater %d is off\n", batPack);
        #endif
    }


    
    return 0;
}




//*****************************************************************************

//uint8_t heaterSelfCheck()
//{
//        TempCheck();
//
//
//        batTemp1_1[0] = analogHkDataPckt.pack1Temp1_Msb;
//        batTemp1_1[1] = analogHkDataPckt.pack1Temp1_Lsb;
//        batTemp2_1[0] = analogHkDataPckt.pack1Temp2_Msb;
//        batTemp2_1[1] = analogHkDataPckt.pack1Temp2_Lsb;
//        batTemp1_2[0] = analogHkDataPckt.pack2Temp1_Msb;
//        batTemp1_2[1] = analogHkDataPckt.pack2Temp1_Lsb;
//        batTemp2_2[0] = analogHkDataPckt.pack2Temp2_Msb;
//        batTemp2_2[1] = analogHkDataPckt.pack2Temp2_Lsb;
//        batTemp1_3[0] = analogHkDataPckt.pack3Temp1_Msb;
//        batTemp1_3[1] = analogHkDataPckt.pack3Temp1_Lsb;
//        batTemp2_3[0] = analogHkDataPckt.pack3Temp2_Msb;
//        batTemp2_3[1] = analogHkDataPckt.pack3Temp2_Lsb;
//
//        // #if DISPLAY_DEBUG_INFO == 1
//        // char hex1[5];
//        // #endif
//
//        // #if DISPLAY_DEBUG_INFO == 1
//        // uint8_to_hex_string(batTemp2_2[0],hex1); printk(hex1);
//        // uint8_to_hex_string(batTemp2_2[1],hex1); printk(hex1); printk("\n");
//        // #endif
//
//        // For testing only
//        // batTemp1_1[0] = 0x0A;
//        // batTemp1_1[1] = 0xAC;
//        // batTemp2_1[0] = 0x0A;
//        // batTemp2_1[1] = 0xAC;
//        // batTemp1_2[0] = 0x0A;
//        // batTemp1_2[1] = 0x00;
//        // batTemp2_2[0] = 0x00;
//        // batTemp2_2[1] = 0x00;
//        // batTemp1_3[0] = 0x00;
//        // batTemp1_3[1] = 0x00;
//        // batTemp2_3[0] = 0x00;
//        // batTemp2_3[1] = 0x00;
//
//        // For PACK_1
//        if (((bmuConfig.heaterConfig >> 6) & 0x03) == 0x00){
//            heaterController(PACK_1, batTemp1_1, batTemp2_1);
//            #if DISPLAY_DEBUG_INFO == 1
//                printk(KERN_DEBUG "P1 control open\n");
//            #endif
//
//        }
//        if (((bmuConfig.heaterConfig >> 4) & 0x03) == 0x00){
//        // For PACK_2
//            heaterController(PACK_2, batTemp1_2, batTemp2_2);
//            #if DISPLAY_DEBUG_INFO == 1
//                printk(KERN_DEBUG "P2 control open\n");
//            #endif
//        }
//        // For PACK_3
//        if (((bmuConfig.heaterConfig >> 2 ) & 0x03) == 0x00){
//            heaterController(PACK_3, batTemp1_3, batTemp2_3);
//
//            #if DISPLAY_DEBUG_INFO == 1
//                printk(KERN_DEBUG "P3 control open\n");
//            #endif
//        }
//        return 0;
//} //


//uint8_t TempCheck()
//{
//
//    uint8_t *pack1Temp = NULL;
//    pack1Temp = batteryDAStatus2(CN28_B0_I2C);
//    analogHkDataPckt.pack1Temp1_Msb = pack1Temp[4];
//    analogHkDataPckt.pack1Temp1_Lsb = pack1Temp[3];
//    analogHkDataPckt.pack1Temp2_Msb = pack1Temp[8];
//    analogHkDataPckt.pack1Temp2_Lsb = pack1Temp[7];
//
//    // BPU2 package temperature
//    uint8_t *pack2Temp = NULL;
//    pack2Temp = batteryDAStatus2(CN32_B1_I2C);
//    analogHkDataPckt.pack2Temp1_Msb = pack2Temp[4];
//    analogHkDataPckt.pack2Temp1_Lsb = pack2Temp[3];
//    analogHkDataPckt.pack2Temp2_Msb = pack2Temp[8];
//    analogHkDataPckt.pack2Temp2_Lsb = pack2Temp[7];
//
//    // BPU3 package temperature
//    uint8_t *pack3Temp = NULL;
//    pack3Temp = batteryDAStatus2(CN42_B2_I2C);
//    analogHkDataPckt.pack3Temp1_Msb = pack3Temp[4];
//    analogHkDataPckt.pack3Temp1_Lsb = pack3Temp[3];
//    analogHkDataPckt.pack3Temp2_Msb = pack3Temp[8];
//    analogHkDataPckt.pack3Temp2_Lsb = pack3Temp[7];
//
//    return 0;
//
//}
