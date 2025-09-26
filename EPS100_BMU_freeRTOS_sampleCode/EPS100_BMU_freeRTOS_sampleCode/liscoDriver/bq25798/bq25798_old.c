// /*
//  * bq25798.c
//  *
//  *  Created on: June 15, 2023
//  *      Author: freddieJ
//  */

// // ****************************************************************************
// // INCLUDES
// // ****************************************************************************

// #include <batCharger.h>
// #include <bq25798.h>
// #include <msp430_i2c.h>
// #include <msp430_uart.h>
// #include "source/printk.h"
// #include "source/bmuUart.h"

// // ****************************************************************************
// // STRUCTS
// // ****************************************************************************

// // ****************************************************************************
// // VARIABLES
// // ****************************************************************************


// // ****************************************************************************
// // FUNCTIONS
// // ****************************************************************************

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t vSysMin[1];
// uint8_t* getMinVsys(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, MIN_SYS_VOLTAGE, sizeof(vSysMin));
//     CopyArray(ReceiveBuf, vSysMin, sizeof(vSysMin));

// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, vSysMin, sizeof(vSysMin));
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, vSysMin[0]);
// #endif
// #ifdef ENABLE_PRINT
// // Bit Step Size : 250mV, Fixed Offset : 2500mV
//     hex2dec_withOffset("VSysMin", 0, vSysMin[0], 250, 2500, "mV");
//     // int Vmin = (vSysMin[0]) * 250 +2500;    // Fixed Offset : 2500mV,  Bit Step Size : 250mV
//     // char buffer[20];
//     // printk("VSysMin: ");
//     // sprintf(buffer, "%d", (int)Vmin);
//     // printk(buffer);
//     // printk(" mV\n");
// #endif

//     return vSysMin;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// void setMinVsys(i2c_BaseAddress_t bus, uint16_t voltage)
// {
//     // Check if the voltage is within the valid range
//     if (voltage < 2500 || voltage > 16000) {
//         // Handle invalid voltage, you can choose to return or perform error handling
//         return;
//     }

//     // Calculate the value to be written based on the voltage and step size
//     uint8_t value = (voltage - 2500) / 250;

//     // Update the VSYSMIN bits with the new value
//     uint8_t data[1] = { (value & 0x3F) };

//     // Write the updated value to the register
//     I2C_Master_WriteReg(bus, BQ25798_ADDRESS, MIN_SYS_VOLTAGE, data, sizeof(data));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, updatedValue);
// #endif

// #ifdef ENABLE_PRINT
//     // Print the updated value in mV
//     hex2dec_withOffset("VSysMin", 0, updatedValue, 250, 2500, "mV");
// #endif
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t vReg[2];
// uint8_t* getChargerOVP(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGE_VOLTAGE_LIM, sizeof(vReg));
//     CopyArray(ReceiveBuf, vReg, sizeof(vReg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, vReg[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, vReg[1]);
// #endif
// #ifdef ENABLE_PRINT
// // Bit Step Size : 10mV, Fixed Offset : 0V
//     hex2dec_withOffset("Charge_voltage", vReg[0], vReg[1], 10, 0, "mV");
// #endif
//     return vReg;
// }

// void setChargerOVP(i2c_BaseAddress_t bus, uint16_t voltage) {
//     // Check if the voltage is within the valid range
//     if (voltage < 3000 || voltage > 18800) {
//         // Handle invalid voltage, you can choose to return or perform error handling
//         return;
//     }

//     // Calculate the value to be written based on the voltage and step size
//     uint16_t value = (voltage - 3000) / 10;

//     // Update the VREG bits with the new value
//     uint8_t data[2] = {((value >> 8) & 0x07), (value & 0xFF) };


//     I2C_Master_WriteReg(bus, BQ25798_ADDRESS, CHARGE_VOLTAGE_LIM, data, sizeof(data));
// }

// #define NUM_OPS 3
// void getAllChargersOCP(
//     uint8_t ocp_data_b0[2], 
//     uint8_t ocp_data_b1[2], 
//     uint8_t ocp_data_b2[2], 
//     volatile i2c_status_t* statuses
// )
// {   
//     if (!ocp_data_b0 || !ocp_data_b1 || !ocp_data_b2 || !statuses) {
//         return;
//     }

//     SemaphoreHandle_t sem = xSemaphoreCreateCounting(NUM_OPS, 0);
//     if (sem == NULL) return;

//     volatile i2c_status_t status[NUM_OPS];

//     // Set all three chargers asynchronously
//     i2c_read_async(CN28_B0_I2C, BQ25798_ADDRESS, CHARGE_CURRENT_LIM, 
//                     ocp_data_b0, 2, sem, &statuses[0]);
//     i2c_read_async(CN32_B1_I2C, BQ25798_ADDRESS, CHARGE_CURRENT_LIM, 
//                     ocp_data_b1, 2, sem, &statuses[1]);
//     i2c_read_async(CN42_B2_I2C, BQ25798_ADDRESS, CHARGE_CURRENT_LIM, 
//                     ocp_data_b2, 2, sem, &statuses[2]);

//     // Wait for all operations to complete
//     size_t i;
//     for (i = 0; i < NUM_OPS; i++) {
//         xSemaphoreTake(sem, pdMS_TO_TICKS(40)); // Wait with a timeout of 40 ms
//     }
    
//     vSemaphoreDelete(sem);

//     // Debug printing
// #ifdef DISPLAY_DEBUG_INFO
//     /*
//      * Range 50-5000mA (0x0032-0x01F4)
//      * Bit Step Size : 10mA, Fixed Offset : 0mA
//      */
//     for (i = 0; i < NUM_OPS; i++) {
//         uint16_t ocp_value = (ocp_data_b0[0] << 8) | ocp_data_b0[1];
//         printk(KERN_DEBUG "Charger %u OCP = %u\n", i, ocp_value * 10);
//     }
// #endif
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t iChg[2];
// uint8_t* getChargerOCP(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGE_CURRENT_LIM, sizeof(iChg));
//     CopyArray(ReceiveBuf, iChg, sizeof(iChg));

// #ifdef DISPLAY_DEBUG_INFO
//      uint16_t iChg16 = iChg[0] << 8 | iChg[1];
//      printk(KERN_DEBUG "iChg = %u\n", iChg16*10);
// #endif
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, iChg[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, iChg[1]);
// #endif
// #ifdef ENABLE_PRINT
// // Bit Step Size : 10mA, Fixed Offset : 0mA
//     hex2dec_withOffset("Charge_Current", iChg[0], iChg[1], 10, 0, "mA");
// #endif
//     return iChg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// void setChargerOCP(i2c_BaseAddress_t bus, uint16_t current_limit)
// {
//     // Validate the current limit within the specified range
//     if (current_limit < 50 || current_limit > 5000) {
//         // Handle invalid current limit value
//         return;
//     }

//     // Calculate the value to be written to the register
//     uint16_t reg_value = (current_limit / 10) & 0x01FF;

//     // Split the register value into two bytes
//     uint8_t reg_data[2] = {(reg_value >> 8) & 0xFF,reg_value & 0xFF};
//     // uint8_t reg_data[2] = {reg_value & 0xFF, (reg_value >> 8) & 0xFF};
//     // Write the data to the register
//     I2C_Master_WriteReg(bus, BQ25798_ADDRESS, CHARGE_CURRENT_LIM, reg_data, sizeof(reg_data));
// //    wait_ms(2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, reg_data[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, reg_data[1]);
// #endif
// #ifdef ENABLE_PRINT
//     // Print the updated charge current limit
//     hex2dec_withOffset("Charge_Current", reg_data[0], reg_data[1], 10, 0, "mA");
// #endif
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t vInDpm[1] = {0};
// uint8_t* getVindpmLimit(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, IN_VOLTAGE_LIM, sizeof(vInDpm));
//     CopyArray(ReceiveBuf, vInDpm, sizeof(vInDpm));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, vInDpm[0]);
// #endif
// #ifdef ENABLE_PRINT
//     // Bit Step Size : 100mV, Fixed Offset : 0mV
//     hex2dec_withOffset("VINDPM_Threshold", 0, vInDpm[0], 100, 0, "mV");
// #endif
//     return vInDpm;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t iInDpm[2] = {0, 0};
// uint8_t* getIindpmLimit(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus,BQ25798_ADDRESS, IN_CURRENT_LIM, sizeof(iInDpm));
//     CopyArray(ReceiveBuf, iInDpm, sizeof(iInDpm));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, iInDpm[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, iInDpm[1]);
// #endif
// #ifdef ENABLE_PRINT
//     // Bit Step Size : 10mA, Fixed Offset : 0mA
//     hex2dec_withOffset("IINDPM_Current_Limit", iInDpm[0], iInDpm[1], 10, 0, "mA");
// #endif
//     return iInDpm;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t vbat_lowv_iprechg[1];
// uint8_t* getPreChargeParam(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, PRECHARGE_CTRL, sizeof(vbat_lowv_iprechg));
//     CopyArray(ReceiveBuf, vbat_lowv_iprechg, sizeof(vbat_lowv_iprechg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, vbat_lowv_iprechg[0]);
// #endif
// #ifdef ENABLE_PRINT
//     // VBAT_LOWV Threshold
//     uint8_t vbat_lowv = (vbat_lowv_iprechg[0] >> 6) & 0x03;
//     const char *vbat_lowv_thresholds[] = {"15%", "62.2%", "66.7%", "71.4%"};
//     hex2dec_withOffset("VBAT_LOWV_Threshold", vbat_lowv, 0, 0, 0, vbat_lowv_thresholds[vbat_lowv]);

//     // IPRECHG Current Limit
//     uint8_t iprechg = vbat_lowv_iprechg[0] & 0x3F;
//     hex2dec_withOffset("IPRECHG_Current_Limit", 0, iprechg, 40, 0, "mA");
// #endif
//     return vbat_lowv_iprechg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// void setPreChargeParam(i2c_BaseAddress_t bus, uint8_t vbat_lowv_threshold, uint16_t iprechg_limit)
// {
//     // Validate the input values
//     if (vbat_lowv_threshold > 3 || iprechg_limit < 40 || iprechg_limit > 2000) {
//         // Invalid values, do not proceed
//         return;
//     }

//     // Calculate the register value for VBAT_LOWV
//     uint8_t vbat_lowv = vbat_lowv_threshold & 0x03;

//     // Calculate the register value for IPRECHG
//     uint8_t iprechg = (iprechg_limit / 40) & 0x3F;

//     // Combine the VBAT_LOWV and IPRECHG values into a single byte
//     uint8_t reg_data = (vbat_lowv << 6) | iprechg;

//     // Write the data to the register
//     I2C_Master_WriteReg(bus, BQ25798_ADDRESS, PRECHARGE_CTRL, &reg_data, sizeof(reg_data));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, reg_data);
// #endif
// #ifdef ENABLE_PRINT
//     // Print the updated VBAT_LOWV threshold
//     const char *vbat_lowv_thresholds[] = {"15%", "62.2%", "66.7%", "71.4%"};
//     hex2dec_withOffset("VBAT_LOWV_Threshold", vbat_lowv, 0, 0, 0, vbat_lowv_thresholds[vbat_lowv]);

//     // Print the updated IPRECHG current limit
//     hex2dec_withOffset("IPRECHG_Current_Limit", 0, iprechg, 40, 0, "mA");
// #endif
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t reg_rst_stop_wd_chg_iterm[1];

// uint8_t* getTerminationChargeParam(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, TERMINATION_CTRL, sizeof(reg_rst_stop_wd_chg_iterm));
//     CopyArray(ReceiveBuf, reg_rst_stop_wd_chg_iterm, sizeof(reg_rst_stop_wd_chg_iterm));

// #ifdef UART_transmitData
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, reg_rst_stop_wd_chg_iterm[0]);
//     uartTransmitData(CN45_A3_uart, reg_rst_stop_wd_chg_iterm, sizeof(reg_rst_stop_wd_chg_iterm));
// #endif
// #ifdef ENABLE_PRINT
// #endif
//     return reg_rst_stop_wd_chg_iterm;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// void setTerminationChargeParam(i2c_BaseAddress_t bus, uint8_t reg_rst, uint8_t stop_wd_chg, uint16_t iterm)
// {
//     // Validate the input values
//     if (reg_rst > 1 || stop_wd_chg > 1 || iterm < 40 || iterm > 1000) {
//         // Invalid values, do not proceed
//         return;
//     }

//     // Calculate the register value
//     uint8_t reg_data = ((reg_rst & 0x01) << 6) | ((stop_wd_chg & 0x01) << 5) | ((iterm / 40) & 0x1F);

//     // Write the data to the register
//     I2C_Master_WriteReg(bus, BQ25798_ADDRESS, TERMINATION_CTRL, &reg_data, sizeof(reg_data));

// #ifdef UART_transmitData
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, reg_data);
// #endif
// #ifdef ENABLE_PRINT
//     // Print the updated values
// #endif
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t rechargeControl[1] = {0};
// uint8_t* getRechargeParam(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, RECHARGE_CTRL, sizeof(rechargeControl));
//     CopyArray(ReceiveBuf, rechargeControl, sizeof(rechargeControl));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, rechargeControl[0]);
// #endif
// #ifdef ENABLE_PRINT

//     // if (rechargeControl[0] & 0x00 == 0x00) {    // Bit 0
//     //     printk("Pack 1s\n");
//     // }
//     // else if (rechargeControl[0] & 0x40 == 0x40) {
//     //     printk("Pack 2s\n");
//     // }
//     // else if (rechargeControl[0] & 0x80 == 0x80) {
//     //     printk("Pack 3s\n");
//     // }
//     // else if (rechargeControl[0] & 0xC0 == 0xC0) {
//     //     printk("Pack 4s\n");
//     // }

//     // if (rechargeControl[0] & 0x00 == 0x00) {    // Bit 0
//     //     printk("Deglitch time 64 ms\n");
//     // }
//     // else if (rechargeControl[0] & 0x10 == 0x10) {
//     //     printk("Deglitch time 256 ms\n");
//     // }
//     // else if (rechargeControl[0] & 0x20 == 0x20) {
//     //     printk("Deglitch time 1024 ms\n");
//     // }
//     // else if (rechargeControl[0] & 0x30 == 0x30) {
//     //     printk("Deglitch time 2048 ms\n");
//     // }
// #endif
//     return rechargeControl;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// void setRechargeParam(i2c_BaseAddress_t bus, uint8_t cell, uint8_t trechg, uint8_t vrechg)
// {
//     // Validate the input values
//     if (cell > 3 || trechg > 3 || vrechg > 15) {
//         // Invalid values, do not proceed
//         return;
//     }

//     // Calculate the register value
//     uint8_t reg_data = ((cell & 0x03) << 6) | ((trechg & 0x03) << 4) | (vrechg & 0x0F);

//     // Write the data to the register
//     I2C_Master_WriteReg(bus, BQ25798_ADDRESS, RECHARGE_CTRL, &reg_data, sizeof(reg_data));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, reg_data);
// #endif
// #ifdef ENABLE_PRINT
//     // Print the updated values
// #endif
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t vOTGRegulation[2] = {0, 0};
// uint8_t* getVOTGregulation(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, VOTG_REGULATION, sizeof(vOTGRegulation));
//     CopyArray(ReceiveBuf, vOTGRegulation, sizeof(vOTGRegulation));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, vOTGRegulation[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, vOTGRegulation[1]);
// #endif
// #ifdef ENABLE_PRINT
// #endif
//     return vOTGRegulation;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t iOTGRegulation[1] = {0};
// uint8_t* getIOTGregulation(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, IOTG_REGULATION, sizeof(iOTGRegulation));
//     CopyArray(ReceiveBuf, iOTGRegulation, sizeof(iOTGRegulation));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, iOTGRegulation[0]);
// #endif
// #ifdef ENABLE_PRINT
// #endif
//     // Mask for IOTG
//     return iOTGRegulation;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t timerControl[1] = {0};
// uint8_t* getTimerParam(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, TIMER_CTRL, sizeof(timerControl));
//     CopyArray(ReceiveBuf, timerControl, sizeof(timerControl));
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, timerControl[0]);
// #endif
// #ifdef ENABLE_PRINT
//     // if(timerControl[0] & 0x00 == 0x00) {
//     //     printk("Top-off timer is disabled\n");
//     // }
//     // else if (timerControl[0] & 0x40 == 0x40) {
//     //     printk("Top-off timer is 15 mins\n");
//     // }
//     // else if (timerControl[0] & 0x80 == 0x80) {
//     //     printk("Top-off timer is 30 mins\n");
//     // }
//     // else if (timerControl[0] & 0xC0 == 0xC0) {
//     //     printk("Top-off timer is 45 mins\n");
//     // }

//     // if(timerControl[0] & 0x00 == 0x00) {
//     //     printk("Trickle timer enabled\n");
//     // }
//     // else if (timerControl[0] & 0x20 == 0x20) {
//     //     printk("Trickle timer disabled\n");
//     // }

//     // if(timerControl[0] & 0x00 == 0x00) {
//     //     printk("Pre-charge timer enabled\n");
//     // }
//     // else if (timerControl[0] & 0x10 == 0x10) {
//     //     printk("Pre-charge timer disabled\n");
//     // }

//     // if(timerControl[0] & 0x00 == 0x00) {
//     //     printk("Fast charge timer enabled\n");
//     // }
//     // else if (timerControl[0] & 0x08 == 0x08) {
//     //     printk("Fast charge timer disabled\n");
//     // }

//     // if(timerControl[0] & 0x00 == 0x00) {
//     //     printk("Fast charge timer is 5 hours\n");
//     // }
//     // else if (timerControl[0] & 0x02 == 0x02) {
//     //     printk("Fast charge timer is 8 hours\n");
//     // }
//     // else if (timerControl[0] & 0x04 == 0x04) {
//     //     printk("Fast charge timer is 12 hours\n");
//     // }
//     // else if (timerControl[0] & 0x06 == 0x06) {
//     //     printk("Fast charge timer is 24 hours\n");
//     // }

//     // if(timerControl[0] & 0x00 == 0x00) {
//     //     printk("2x slow down is disabled\n");
//     // }
//     // else if (timerControl[0] & 0x01 == 0x01) {
//     //     printk("2x slow down is enabled\n");
//     // }
// #endif
//     return timerControl;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t chargerControlReg[1] = {0};
// uint8_t* getChargerControl0Param(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_CTRL0, sizeof(chargerControlReg));
//     CopyArray(ReceiveBuf, chargerControlReg, sizeof(chargerControlReg));

// #ifdef UART_transmitData
//     //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, chargerControlReg);
//     uartTransmitData(CN45_A3_uart, chargerControlReg, sizeof(chargerControlReg));
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return chargerControlReg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// void setAllChargersControl0Param(uint8_t reg_data, volatile i2c_status_t* statuses)
// {
//     if (!statuses) {
//         return;
//     }

//     SemaphoreHandle_t sem = xSemaphoreCreateCounting(NUM_OPS, 0);
//     if (sem == NULL) return;

//     // write the same reg_data to all three chargers asynchronously
//     i2c_write_async(CN28_B0_I2C, BQ25798_ADDRESS, CHARGER_CTRL0,
//         &reg_data, sizeof(reg_data), sem, &statuses[0]);
//     i2c_write_async(CN32_B1_I2C, BQ25798_ADDRESS, CHARGER_CTRL0, 
//         &reg_data, sizeof(reg_data), sem, &statuses[1]);
//     i2c_write_async(CN42_B2_I2C, BQ25798_ADDRESS, CHARGER_CTRL0,
//         &reg_data, sizeof(reg_data), sem, &statuses[2]);

//     // --- 等待階段 ---
//     for (int i = 0; i < NUM_OPS; i++) {
//         xSemaphoreTake(sem, pdMS_TO_TICKS(40));
//     }
    
//     vSemaphoreDelete(sem);
// }



// void setChargerControl0Param
// (
//     i2c_BaseAddress_t bus,
//     uint8_t EN_AUTO_IBATDIS,
//     uint8_t FORCE_IBATDIS,
//     uint8_t EN_CHG,
//     uint8_t EN_ICO,
//     uint8_t FORCE_ICO,
//     uint8_t EN_HIZ,
//     uint8_t EN_TERM,
//     uint8_t EN_BACKUP
// )
// {
//     // Validate the input values
//     if (EN_AUTO_IBATDIS > 1 || FORCE_IBATDIS > 1 || EN_CHG > 1 || EN_ICO > 1 || FORCE_ICO > 1 || EN_HIZ > 1 || EN_TERM > 1 || EN_BACKUP > 1) {
//         // Invalid values, do not proceed
//         return;
//     }

//     // Calculate the register value
//     uint8_t reg_data = (EN_AUTO_IBATDIS << 7) | (FORCE_IBATDIS << 6) | (EN_CHG << 5) | (EN_ICO << 4) | (FORCE_ICO << 3) | (EN_HIZ << 2) | (EN_TERM << 1) | EN_BACKUP;

//     // Write the data to the register
//     I2C_Master_WriteReg(bus, BQ25798_ADDRESS, CHARGER_CTRL0, &reg_data, sizeof(reg_data));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, reg_data);
// #endif
// #ifdef ENABLE_PRINT
//     // Print the updated values
// #endif
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t chargerControlReg10[1] = {0};
// uint8_t* getChargerControl1Param(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_CTRL1, sizeof(chargerControlReg10));
//     CopyArray(ReceiveBuf, chargerControlReg10, sizeof(chargerControlReg10));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerControlReg10);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return chargerControlReg10;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// void setChargerControl1Param(i2c_BaseAddress_t bus)
// {
// //    uint8_t reg_data = 0x8F;
//     uint8_t reg_data = 0x9D;

//     // Write the data to the register
//     I2C_Master_WriteReg(bus, BQ25798_ADDRESS, CHARGER_CTRL1, &reg_data, sizeof(reg_data));
// }
// #define NUM_OPS 3u
// void setAllChargersControl1Param(void)
// {
//     SemaphoreHandle_t sem = xSemaphoreCreateCounting(NUM_OPS, 0);
//     if (sem == NULL) return;

//     /* [7-6] VBUS_BACKUP    : 0h = 40%, 1h = 60%, 2h = 80% (default), 3h = 100% (VINDPM)
//      * [5-4] VAC_OVP        : 0h = 26V, 1h = 22V, 2h = 12V, 3h = 7V (default)
//      * [3]   WD_RST         : 0h = Normal (default), 1h = reset
//      * [2-0] WATCHDOG       : 0h = Disable, 1h = .5s, 2h = 1s, 3h = 2s, 
//      *                        4h = 20s, 5h = 40s (default), 6h = 80s, 7h = 160s
//      */
//     uint8_t reg_data = 0x9D;
//     volatile i2c_status_t status[NUM_OPS];

//     // Set all three chargers asynchronously
//     i2c_write_async(CN28_B0_I2C, BQ25798_ADDRESS, CHARGER_CTRL1, &reg_data, sizeof(reg_data), sem, &status[0]);
//     i2c_write_async(CN32_B1_I2C, BQ25798_ADDRESS, CHARGER_CTRL1, &reg_data, sizeof(reg_data), sem, &status[1]);
//     i2c_write_async(CN42_B2_I2C, BQ25798_ADDRESS, CHARGER_CTRL1, &reg_data, sizeof(reg_data), sem, &status[2]);

//     // Wait for all operations to complete
//     size_t i;
//     for (i = 0; i < NUM_OPS; i++) {
//         xSemaphoreTake(sem, pdMS_TO_TICKS(40)); // Wait with a timeout of 40 ms
//     }
    
//     vSemaphoreDelete(sem);
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t chargerControlReg11[1] = {0};
// uint8_t* getChargerControl2Param(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_CTRL2, sizeof(chargerControlReg11));
//     CopyArray(ReceiveBuf, chargerControlReg11, sizeof(chargerControlReg11));

// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, chargerControlReg11, sizeof(chargerControlReg11));
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerControlReg11);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return chargerControlReg11;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t chargerControlReg12[1] = {0};
// uint8_t* getChargerControl3Param(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_CTRL3, sizeof(chargerControlReg12));
//     CopyArray(ReceiveBuf, chargerControlReg12, sizeof(chargerControlReg12));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerControlReg12);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return chargerControlReg12;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t chargerControlReg13[1] = {0};
// uint8_t* getChargerControl4Param(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_CTRL4, sizeof(chargerControlReg13));
//     CopyArray(ReceiveBuf, chargerControlReg13, sizeof(chargerControlReg13));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerControlReg13);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return chargerControlReg13;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t chargerControlReg14[1] = {0};
// uint8_t* getChargerControl5Param(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_CTRL5, sizeof(chargerControlReg14));
//     CopyArray(ReceiveBuf, chargerControlReg14, sizeof(chargerControlReg14));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerControlReg14);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return chargerControlReg14;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t mpptControlReg[1] = {0};
// uint8_t* getMPPTParam(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, MPPT_CTRL, sizeof(mpptControlReg));
//     CopyArray(ReceiveBuf, mpptControlReg, sizeof(mpptControlReg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, mpptControlReg);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return mpptControlReg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t temperatureControlReg[1] = {0};
// uint8_t* getTempControlParam(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, TEMP_CTRL, sizeof(temperatureControlReg));
//     CopyArray(ReceiveBuf, temperatureControlReg, sizeof(temperatureControlReg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, temperatureControlReg);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return temperatureControlReg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// void setTempControlParam
// (
//     i2c_BaseAddress_t bus,
//     uint8_t tReg,
//     uint8_t tShut,
//     uint8_t vbus_Pd_En,
//     uint8_t vac1_Pd_En,
//     uint8_t vac2_Pd_En,
//     uint8_t bkup_Acfet1_On
// )
// {
//     // Validate the input values
//     if (tReg > 3 || tShut > 3 || vbus_Pd_En > 1 || vac1_Pd_En > 1 || vac2_Pd_En > 1 || bkup_Acfet1_On > 1) {
//         // Invalid values, do not proceed
//         return;
//     }

//     // Calculate the register value
//     uint8_t reg_data = ((tReg & 0x03) << 6) | ((tShut & 0x03) << 4) | (vbus_Pd_En << 3) | (vac1_Pd_En << 2) | (vac2_Pd_En << 1) | (bkup_Acfet1_On);

//     // Write the data to the register
//     I2C_Master_WriteReg(bus, BQ25798_ADDRESS, TEMP_CTRL, &reg_data, sizeof(reg_data));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, reg_data);
// #endif
// #ifdef ENABLE_PRINT
//     // Print the updated values
// #endif
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t ntcControl0Reg[1] = {0};
// uint8_t* getNTCControl0Param(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, NTC_CTRL0, sizeof(ntcControl0Reg));
//     CopyArray(ReceiveBuf, ntcControl0Reg, sizeof(ntcControl0Reg));

// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, ntcControl0Reg, sizeof(ntcControl0Reg));
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, ntcControl0Reg);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return ntcControl0Reg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// void setNTCControl0Param
// (
//     i2c_BaseAddress_t bus,
//     uint8_t jeitaVset,
//     uint8_t jeita_IsetHot,
//     uint8_t jeita_IsetCold
// )
// {
//     // Validate the input values
//     if (jeitaVset > 7 || jeita_IsetHot > 3 || jeita_IsetCold > 3 ) {
//         // Invalid values, do not proceed
//         return;
//     }

//     // Calculate the register value
//     uint8_t reg_data = ((jeitaVset & 0x07) << 5) | ((jeita_IsetHot & 0x03) << 3) | (jeita_IsetCold << 1);

//     // Write the data to the register
//     I2C_Master_WriteReg(bus, BQ25798_ADDRESS, NTC_CTRL0, &reg_data, sizeof(reg_data));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, reg_data);
// #endif
// #ifdef ENABLE_PRINT
//     // Print the updated values
// #endif
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t ntcControl1Reg[1] = {0};
// uint8_t* getNTCControl1Param(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, NTC_CTRL1, sizeof(ntcControl1Reg));
//     CopyArray(ReceiveBuf, ntcControl1Reg, sizeof(ntcControl1Reg));

// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, ntcControl1Reg, sizeof(ntcControl1Reg));
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, ntcControl1Reg);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return ntcControl1Reg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// void setNTCControl1Param
// (
//     i2c_BaseAddress_t bus,
//     uint8_t ts_cool,
//     uint8_t ts_warm,
//     uint8_t bHot,
//     uint8_t bCold,
//     uint8_t ts_ignore
// )
// {
//     // Validate the input values
//     if (ts_cool > 3 || ts_warm > 3 || bHot > 3 || bCold > 1 || ts_ignore > 1 ) {
//         // Invalid values, do not proceed
//         return;
//     }

//     // Calculate the register value
//     uint8_t reg_data = ((ts_cool & 0x03) << 6) | ((ts_warm & 0x03) << 4) | ((bHot & 0x03) << 2) | (bCold << 1)| (ts_ignore);

//     // Write the data to the register
//     I2C_Master_WriteReg(bus, BQ25798_ADDRESS, NTC_CTRL1, &reg_data, sizeof(reg_data));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, reg_data);
// #endif
// #ifdef ENABLE_PRINT
//     // Print the updated values
// #endif
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t icoCurrentLimitReg[2] = {0, 0};
// uint8_t* getICOCurrentLimit(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, ICO_CURRENT_LIM, sizeof(icoCurrentLimitReg));
//     CopyArray(ReceiveBuf, icoCurrentLimitReg, sizeof(icoCurrentLimitReg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, icoCurrentLimitReg[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, icoCurrentLimitReg[1]);

// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return icoCurrentLimitReg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t chargerStatus0Reg[1] = {0};
// uint8_t* getChargerStatus0(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_STATUS0, sizeof(chargerStatus0Reg));
//     CopyArray(ReceiveBuf, chargerStatus0Reg, sizeof(chargerStatus0Reg));

// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, chargerStatus0Reg, sizeof(chargerStatus0Reg));
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerStatus0Reg);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return chargerStatus0Reg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************

// // Define the flags
// #define WD_STAT             (1 << 5)
// #define PG_STAT             (1 << 3)
// #define VBUS_PRESENT_STAT   (1 << 0)

// bool getChargerWDstat(i2c_BaseAddress_t bus)
// {
//     bool WD_stat_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_STATUS0, sizeof(chargerStatus0Reg));
//     CopyArray(ReceiveBuf, chargerStatus0Reg, sizeof(chargerStatus0Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerStatus0Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (chargerStatus0Reg & WD_STAT)
//     {
//         printk("I2C watch dog timer status: WD timer expired\n");
//         WD_stat_status = true;
//     }
// #endif

//     return WD_stat_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getChargerPGstat(i2c_BaseAddress_t bus)
// {
//     bool PG_stat_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_STATUS0, sizeof(chargerStatus0Reg));
//     CopyArray(ReceiveBuf, chargerStatus0Reg, sizeof(chargerStatus0Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerStatus0Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (chargerStatus0Reg & PG_STAT)
//     {
//         printk("Power Good Status: Power good\n");
//         PG_stat_status = true;
//     }
// #endif

//     return PG_stat_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getChargerVBUSstat(i2c_BaseAddress_t bus)
// {
//     bool VBUS_present_stat_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_STATUS0, sizeof(chargerStatus0Reg));
//     CopyArray(ReceiveBuf, chargerStatus0Reg, sizeof(chargerStatus0Reg));

// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart , chargerStatus0Reg, sizeof(chargerStatus0Reg));
// #endif

// #ifdef ENABLE_PRINT
//     if (chargerStatus0Reg & VBUS_PRESENT_STAT)
//     {
//         printk("VBUS present status: VBUS present (above present threshold)\n");
//         VBUS_present_stat_status = true;
//     }
// #endif

//     return VBUS_present_stat_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t chargerStatus1Reg = 0;
// uint8_t getChargerStatus1(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_STATUS1, sizeof(chargerStatus1Reg));
//     CopyArray(ReceiveBuf, &chargerStatus1Reg, sizeof(chargerStatus1Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, chargerStatus1Reg);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return chargerStatus1Reg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// // Define the flags
// #define CHG_STAT_MASK   0xE0 // Bits 7-5
// #define VBUS_STAT_MASK  0x0E // Bits 4-1

// #if DISPLAY_DEBUG_INFO
//     #pragma PERSISTENT (chg_stat_info)
//     char *chg_stat_info[] = {
//         "Not Charging",
//         "Trickle Charge",
//         "Pre-charge",
//         "Fast charge (CC mode)",
//         "Taper Charge (CV mode)",
//         "Reserved",
//         "Top-off Timer Active Charging",
//         "Charge Termination Done"
//     };
// #endif

// void getAllChargersChargingStat(
//     uint8_t* chg_stat_b0, 
//     uint8_t* chg_stat_b1, 
//     uint8_t* chg_stat_b2, 
//     volatile i2c_status_t* statuses
// )
// {
//     if (!chg_stat_b0 || !chg_stat_b1 || !chg_stat_b2 || !statuses) {
//         return; // TODO: handle error
//     }

//     SemaphoreHandle_t sem = xSemaphoreCreateCounting(NUM_OPS, 0);
//     if (sem == NULL) return;

//     uint8_t raw_status[3] = {0};

//     // read all three chargers asynchronously
//     i2c_read_async(CN28_B0_I2C, BQ25798_ADDRESS, CHARGER_STATUS1,
//         &raw_status[0], 1, sem, &statuses[0]);
//     i2c_read_async(CN32_B1_I2C, BQ25798_ADDRESS, CHARGER_STATUS1,
//         &raw_status[1], 1, sem, &statuses[1]);
//     i2c_read_async(CN42_B2_I2C, BQ25798_ADDRESS, CHARGER_STATUS1,
//         &raw_status[2], 1, sem, &statuses[2]);

//     // wait for all operations to complete
//     size_t i;
//     for (i = 0; i < NUM_OPS; i++) {
//         xSemaphoreTake(sem, pdMS_TO_TICKS(40)); // wait with a timeout of 40 ms
//     }
//     vSemaphoreDelete(sem);

//     // Process the results
//     uint8_t temp_stat_values[3]; // Temporary storage for CHG_STAT values
//     uint8_t* output_params[] = {chg_stat_b0, chg_stat_b1, chg_stat_b2};


//     for (i = 0; i < NUM_OPS; i++) {
//         if (statuses[i] == I2C_STATUS_SUCCESS) {
//             // Extract CHG_STAT bits (bits 7-5)
//             temp_stat_values[i] = (raw_status[i] & CHG_STAT_MASK) >> 5;
//             *output_params[i] = temp_stat_values[i];
            
//             #ifdef DISPLAY_DEBUG_INFO
//                 printk(KERN_DEBUG "Bus %d CHG_STAT = %s\n",
//                     i, chg_stat_info[temp_stat_values[i]]);
//             #endif

//         } else {
//             // Error handling: set to an invalid value or take other actions
//             *output_params[i] = 0xFF; 
//         }
//     }
// }



// uint8_t getChargerChargingStat(i2c_BaseAddress_t bus)
// {
//     uint8_t CHG_stat_value = 0;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_STATUS1, sizeof(chargerStatus1Reg));
//     CopyArray(ReceiveBuf, &chargerStatus1Reg, sizeof(chargerStatus1Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerStatus1Reg);
// #endif

//     // Extract CHG_STAT_2:0 bits
//     CHG_stat_value = (chargerStatus1Reg & CHG_STAT_MASK) >> 5;

//     // Display mode based on CHG_STAT value
//     switch (CHG_stat_value) {
//         case 0:
//             printk(KERN_DEBUG "Not Charging\n");
//             break;
//         case 1:
//             printk(KERN_DEBUG "Trickle Charge\n");
//             break;
//         case 2:
//             printk(KERN_DEBUG "Pre-charge\n");
//             break;
//         case 3:
//             printk(KERN_DEBUG "Fast charge (CC mode)\n");
//             break;
//         case 4:
//             printk(KERN_DEBUG "Taper Charge (CV mode)\n");
//             break;
//         case 6:
//             printk(KERN_DEBUG "Top-off Timer Active Charging\n");
//             break;
//         case 7:
//             printk(KERN_DEBUG "Charge Termination Done\n");
//             break;
//         default:
//             printk(KERN_DEBUG "Unknown CHG_STAT value\n");
//             break;
//     }
//     return CHG_stat_value;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t getChargerVbusStat(i2c_BaseAddress_t bus)
// {
//     uint8_t VBUS_stat_value = 0;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_STATUS1, sizeof(chargerStatus1Reg));
//     CopyArray(ReceiveBuf, &chargerStatus1Reg, sizeof(chargerStatus1Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerStatus1Reg);
// #endif

//     // Extract VBUS_STAT_3:0 bits
//     VBUS_stat_value = (chargerStatus1Reg & VBUS_STAT_MASK) >> 1;

//     // Display mode based on VBUS_STAT value
//     switch (VBUS_stat_value) {
//         case 0:
//             printk("No Input or BHOT or BCOLD in OTG mode\n");
//             break;
//         case 1:
//             printk("USB SDP (500mA)\n");
//             break;
//         case 2:
//             printk("USB CDP (1.5A)\n");
//             break;
//         case 3:
//             printk("USB DCP (3.25A)\n");
//             break;
//         case 4:
//             printk("Adjustable High Voltage DCP (HVDCP) (1.5A)\n");
//             break;
//         case 5:
//             printk("Unknown adaptor (3A)\n");
//             break;
//         case 6:
//             printk("Non-Standard Adapter (1A/2A/2.1A/2.4A)\n");
//             break;
//         case 7:
//             printk("In OTG mode\n");
//             break;
//         case 8:
//             printk("Not qualified adaptor\n");
//             break;
//         case 15:
//             printk("Device directly powered from VBUS\n");
//             break;
//         default:
//             printk("Unknown VBUS_STAT value\n");
//             break;
//     }
//     return VBUS_stat_value;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t chargerStatus2Reg[1] = {0};
// uint8_t* getChargerStatus2(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_STATUS2, sizeof(chargerStatus2Reg));
//     CopyArray(ReceiveBuf, chargerStatus2Reg, sizeof(chargerStatus2Reg));

// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, chargerStatus2Reg, sizeof(chargerStatus2Reg));
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerStatus2Reg);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return chargerStatus2Reg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// // Define the flags
// #define TREG_STAT           (1 << 2)
// #define VBAT_PRESENT_STAT   (1 << 0)

// bool getChargerTREGstat(i2c_BaseAddress_t bus)
// {
//     bool TREG_stat_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_STATUS2, sizeof(chargerStatus2Reg));
//     CopyArray(ReceiveBuf, chargerStatus2Reg, sizeof(chargerStatus2Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerStatus2Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (chargerStatus2Reg & TREG_STAT)
//     {
//         printk("IC thermal regulation status: Device in thermal regulation\n");
//         TREG_stat_status = true;
//     }
// #endif

//     return TREG_stat_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getChargerVBATstat(i2c_BaseAddress_t bus)
// {
//     bool VBAT_present_stat_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_STATUS2, sizeof(chargerStatus2Reg));
//     CopyArray(ReceiveBuf, chargerStatus2Reg, sizeof(chargerStatus2Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerStatus2Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (chargerStatus2Reg & VBAT_PRESENT_STAT)
//     {
//         printk("Battery present status: VBAT present\n");
//         VBAT_present_stat_status = true;
//     }
// #endif

//     return VBAT_present_stat_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t chargerStatus3Reg[1] = {0};
// uint8_t* getChargerStatus3(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_STATUS3, sizeof(chargerStatus3Reg));
//     CopyArray(ReceiveBuf, chargerStatus3Reg, sizeof(chargerStatus3Reg));

// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, chargerStatus3Reg, sizeof(chargerStatus3Reg));
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerStatus3Reg);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return chargerStatus3Reg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// // Define the flags
// #define VSYS_STAT           (1 << 4)

// bool getChargerVSYSstat(i2c_BaseAddress_t bus)
// {
//     bool VSYS_stat_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_STATUS3, sizeof(chargerStatus3Reg));
//     CopyArray(ReceiveBuf, chargerStatus3Reg, sizeof(chargerStatus3Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerStatus3Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (chargerStatus3Reg & VSYS_STAT)
//     {
//         printk("VSYS Regulation Status: In VSYSMIN regulation (VBAT < VSYSMIN)\n");
//         VSYS_stat_status = true;
//     }
//     else
//     {
//         printk("VSYS Regulation Status: Not in VSYSMIN regulation (VBAT > VSYSMIN)\n");
//     }
// #endif

//     return VSYS_stat_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t chargerStatus4Reg[1] = {0};
// uint8_t* getChargerStatus4(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_STATUS4, sizeof(chargerStatus4Reg));
//     CopyArray(ReceiveBuf, chargerStatus4Reg, sizeof(chargerStatus4Reg));

// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, chargerStatus4Reg, sizeof(chargerStatus4Reg));
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerStatus4Reg);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return chargerStatus4Reg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// // Define the flags
// #define TS_COOL_STAT        (1 << 2)
// #define TS_WARM_STAT        (1 << 1)

// bool getChargerTScoolStat(i2c_BaseAddress_t bus)
// {
//     bool TS_cool_stat_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_STATUS4, sizeof(chargerStatus4Reg));
//     CopyArray(ReceiveBuf, chargerStatus4Reg, sizeof(chargerStatus4Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerStatus4Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (chargerStatus4Reg & TS_COOL_STAT)
//     {
//         printk("The TS temperature is in the cool range: TS status is in cool range\n");
//         TS_cool_stat_status = true;
//     }
//     else
//     {
//         printk("The TS temperature is NOT in the cool range: TS status is NOT in cool range\n");
//     }
// #endif

//     return TS_cool_stat_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getChargerTSwarmStat(i2c_BaseAddress_t bus)
// {
//     bool TS_warm_stat_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_STATUS4, sizeof(chargerStatus4Reg));
//     CopyArray(ReceiveBuf, chargerStatus4Reg, sizeof(chargerStatus4Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerStatus4Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (chargerStatus4Reg & TS_WARM_STAT)
//     {
//         printk("The TS temperature is in the warm range: TS status is in warm range\n");
//         TS_warm_stat_status = true;
//     }
//     else
//     {
//         printk("The TS temperature is NOT in the warm range: TS status is NOT in warm range\n");
//     }
// #endif

//     return TS_warm_stat_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t faultStatus0Reg[1] = {0};
// uint8_t* getFault0stat(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_STATUS0, sizeof(faultStatus0Reg));
//     CopyArray(ReceiveBuf, faultStatus0Reg, sizeof(faultStatus0Reg));

// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, faultStatus0Reg, sizeof(faultStatus0Reg));
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultStatus0Reg);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return faultStatus0Reg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// // Define the flags
// #define IBAT_REG_STAT   (1 << 7)
// #define VBUS_OVP_STAT   (1 << 6)
// #define VBAT_OVP_STAT   (1 << 5)
// #define IBUS_OCP_STAT   (1 << 4)
// #define IBAT_OCP_STAT   (1 << 3)

// bool getIbatFaultStat(i2c_BaseAddress_t bus)
// {
//     bool IBAT_reg_stat_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_STATUS0, sizeof(faultStatus0Reg));
//     CopyArray(ReceiveBuf, faultStatus0Reg, sizeof(faultStatus0Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultStatus0Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (faultStatus0Reg & IBAT_REG_STAT)
//     {
//         printk("IBAT regulation status: Device in battery discharging current regulation\n");
//         IBAT_reg_stat_status = true;
//     }
//     else
//     {
//         printk("IBAT regulation status: Normal\n");
//     }
// #endif

//     return IBAT_reg_stat_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getVbusOvpFaultStat(i2c_BaseAddress_t bus)
// {
//     bool VBUS_OVP_stat_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_STATUS0, sizeof(faultStatus0Reg));
//     CopyArray(ReceiveBuf, faultStatus0Reg, sizeof(faultStatus0Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultStatus0Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (faultStatus0Reg & VBUS_OVP_STAT)
//     {
//         printk("VBUS over-voltage status: Device in over voltage protection\n");
//         VBUS_OVP_stat_status = true;
//     }
//     else
//     {
//         printk("VBUS over-voltage status: Normal\n");
//     }
// #endif

//     return VBUS_OVP_stat_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getVbatOvpFaultStat(i2c_BaseAddress_t bus)
// {
//     bool VBAT_OVP_stat_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_STATUS0, sizeof(faultStatus0Reg));
//     CopyArray(ReceiveBuf, faultStatus0Reg, sizeof(faultStatus0Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultStatus0Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (faultStatus0Reg & VBAT_OVP_STAT)
//     {
//         printk("VBAT over-voltage status: Device in over voltage protection\n");
//         VBAT_OVP_stat_status = true;
//     }
//     else
//     {
//         printk("VBAT over-voltage status: Normal\n");
//     }
// #endif

//     return VBAT_OVP_stat_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getIbusOcpFaultStat(i2c_BaseAddress_t bus)
// {
//     bool IBUS_OCP_stat_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_STATUS0, sizeof(faultStatus0Reg));
//     CopyArray(ReceiveBuf, faultStatus0Reg, sizeof(faultStatus0Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultStatus0Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (faultStatus0Reg & IBUS_OCP_STAT)
//     {
//         printk("BUS over-current status: Device in over current protection\n");
//         IBUS_OCP_stat_status = true;
//     }
//     else
//     {
//         printk("BUS over-current status: Normal\n");
//     }
// #endif

//     return IBUS_OCP_stat_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getIbatOcpFaultStat(i2c_BaseAddress_t bus)
// {
//     bool IBAT_OCP_stat_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_STATUS0, sizeof(faultStatus0Reg));
//     CopyArray(ReceiveBuf, faultStatus0Reg, sizeof(faultStatus0Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultStatus0Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (faultStatus0Reg & IBAT_OCP_STAT)
//     {
//         printk("IBAT over-current status: Device in over current protection\n");
//         IBAT_OCP_stat_status = true;
//     }
//     else
//     {
//         printk("IBAT over-current status: Normal\n");
//     }
// #endif

//     return IBAT_OCP_stat_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t faultStatus1Reg[1] = {0};
// uint8_t* getFault1stat(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_STATUS1, sizeof(faultStatus1Reg));
//     CopyArray(ReceiveBuf, faultStatus1Reg, sizeof(faultStatus1Reg));

// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, faultStatus1Reg, sizeof(faultStatus1Reg));
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultStatus1Reg);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return faultStatus1Reg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// // Define the flags
// #define VSYS_SHORT_STAT     (1 << 7)
// #define VSYS_OVP_STAT       (1 << 6)
// #define TSHUT_STAT          (1 << 2)

// bool getVsysShortFaultStat(i2c_BaseAddress_t bus)
// {
//     bool VSYS_short_stat_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_STATUS1, sizeof(faultStatus1Reg));
//     CopyArray(ReceiveBuf, faultStatus1Reg, sizeof(faultStatus1Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultStatus1Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (faultStatus1Reg & VSYS_SHORT_STAT)
//     {
//         printk("VSYS short circuit status: Device in SYS short circuit protection\n");
//         VSYS_short_stat_status = true;
//     }
//     else
//     {
//         printk("VSYS short circuit status: Normal\n");
//     }
// #endif

//     return VSYS_short_stat_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getVsysOvpFaultStat(i2c_BaseAddress_t bus)
// {
//     bool VSYS_OVP_stat_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_STATUS1, sizeof(faultStatus1Reg));
//     CopyArray(ReceiveBuf, faultStatus1Reg, sizeof(faultStatus1Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultStatus1Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (faultStatus1Reg & VSYS_OVP_STAT)
//     {
//         printk("VSYS over-voltage status: Device in SYS over-voltage protection\n");
//         VSYS_OVP_stat_status = true;
//     }
//     else
//     {
//         printk("VSYS over-voltage status: Normal\n");
//     }
// #endif

//     return VSYS_OVP_stat_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getTshutFaultStat(i2c_BaseAddress_t bus)
// {
//     bool TSHUT_stat_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_STATUS1, sizeof(faultStatus1Reg));
//     CopyArray(ReceiveBuf, faultStatus1Reg, sizeof(faultStatus1Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultStatus1Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (faultStatus1Reg & TSHUT_STAT)
//     {
//         printk("IC temperature shutdown status: Device in thermal shutdown protection\n");
//         TSHUT_stat_status = true;
//     }
//     else
//     {
//         printk("IC temperature shutdown status: Normal\n");
//     }
// #endif

//     return TSHUT_stat_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t chargerFlag0Reg[1] = {0};

// // Define the flags
// #define WD_FLAG           (1U << 5)
// #define PG_FLAG           (1U << 3)
// #define VBUS_PRESENT_FLAG (1U << 0)

// bool getChargerFlag0(i2c_BaseAddress_t bus)
// {
//     bool charger_flag_0_status = false;
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_FLAG0, sizeof(chargerFlag0Reg));
//     CopyArray(ReceiveBuf, chargerFlag0Reg, sizeof(chargerFlag0Reg));

// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, chargerFlag0Reg, sizeof(chargerFlag0Reg));
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerFlag0Reg);
// #endif

// //#ifdef ENABLE_PRINT
//     if ((chargerFlag0Reg[0] & WD_FLAG) || (chargerFlag0Reg[0] & PG_FLAG) || (chargerFlag0Reg[0] & VBUS_PRESENT_FLAG))
//     {
//         if (chargerFlag0Reg[0] & WD_FLAG)
//         {
//             printk("WD timer signal rising edge detected\n");
//         }
//         if (chargerFlag0Reg[0] & PG_FLAG)
//         {
//             printk("Any change in PG_STAT even\n");
//         }
//         if (chargerFlag0Reg[0] & VBUS_PRESENT_FLAG)
//         {
//             printk("VBUS present status changed\n");
//         }
//     }
//     else
//     {   
//         charger_flag_0_status = true;
//         printk("WD, PG, VBUS Normal\n");
//     }

// //#endif
//     return charger_flag_0_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getChargerWDFlag(i2c_BaseAddress_t bus)
// {
//     bool WD_flag_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_FLAG0, sizeof(chargerFlag0Reg));
//     CopyArray(ReceiveBuf, chargerFlag0Reg, sizeof(chargerFlag0Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerFlag0Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (chargerFlag0Reg & WD_FLAG)
//     {
//         printk("WD timer signal rising edge detected\n");
//         WD_flag_status = true;
//     }
// #endif

//     return WD_flag_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getChargerPGFlag(i2c_BaseAddress_t bus)
// {
//     bool PG_flag_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_FLAG0, sizeof(chargerFlag0Reg));
//     CopyArray(ReceiveBuf, chargerFlag0Reg, sizeof(chargerFlag0Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerFlag0Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (chargerFlag0Reg & PG_FLAG)
//     {
//         printk("Any change in PG_STAT even\n");
//         PG_flag_status = true;
//     }
// #endif

//     return PG_flag_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getChargerVBUSpresentFlag(i2c_BaseAddress_t bus)
// {
//     bool VBUS_present_flag_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_FLAG0, sizeof(chargerFlag0Reg));
//     CopyArray(ReceiveBuf, chargerFlag0Reg, sizeof(chargerFlag0Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerFlag0Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (chargerFlag0Reg & VBUS_PRESENT_FLAG)
//     {
//         printk("VBUS present status changed\n");
//         VBUS_present_flag_status = true;
//     }
// #endif

//     return VBUS_present_flag_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t chargerFlag1Reg[1] = {0};
// bool getChargerFlag1(i2c_BaseAddress_t bus)
// {
//     bool charger_flag_1_status = false;
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_FLAG1, sizeof(chargerFlag1Reg));
//     CopyArray(ReceiveBuf, chargerFlag1Reg, sizeof(chargerFlag1Reg));

// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, chargerFlag1Reg, sizeof(chargerFlag1Reg));
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerFlag1Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if ((chargerFlag1Reg & (1 << 7)) || (chargerFlag1Reg & (1 << 4)) || (chargerFlag1Reg & (1 << 2)) ||(chargerFlag1Reg & (1 << 1)))
//     {
//         if (chargerFlag1Reg & (1 << 7))
//         {
//             printk("Charge status changed\n");
//         }
//         if (chargerFlag1Reg & (1 << 4))
//         {
//             printk("VBUS status changed\n");
//         }
//         if (chargerFlag1Reg & (1 << 2))
//         {
//             printk("TREG signal rising threshold detected\n");
//         }
//         if (chargerFlag1Reg & (1 << 1))
//         {
//             printk("VBAT present status changed\n");
//         }
//     }
//     else
//     {
//         charger_flag_1_status = true;
//         printk("CHG_FLAG, VBUS_FLAG, TREG_FLAG, VBAT_PRESENT_FLAG Normal\n");
//     }

// #endif
//     return charger_flag_1_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// // Define the flags
// #define CHG_FLAG          (1 << 7)
// #define VBUS_FLAG         (1 << 4)
// #define TREG_FLAG         (1 << 2)
// #define VBAT_PRESENT_FLAG (1 << 1)

// bool getChargerChargingFlag(i2c_BaseAddress_t bus)
// {
//     bool CHG_flag_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_FLAG1, sizeof(chargerFlag1Reg));
//     CopyArray(ReceiveBuf, chargerFlag1Reg, sizeof(chargerFlag1Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerFlag1Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (chargerFlag1Reg & CHG_FLAG)
//     {
//         printk("Charge status changed\n");
//         CHG_flag_status = true;
//     }
// #endif

//     return CHG_flag_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getChargerVBUSFlag
// (i2c_BaseAddress_t bus)
// {
//     bool VBUS_flag_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_FLAG1, sizeof(chargerFlag1Reg));
//     CopyArray(ReceiveBuf, chargerFlag1Reg, sizeof(chargerFlag1Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerFlag1Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (chargerFlag1Reg & VBUS_FLAG)
//     {
//         printk("VBUS status changed\n");
//         VBUS_flag_status = true;
//     }
// #endif

//     return VBUS_flag_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getChargerTREGFlag
// (i2c_BaseAddress_t bus)
// {
//     bool TREG_flag_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_FLAG1, sizeof(chargerFlag1Reg));
//     CopyArray(ReceiveBuf, chargerFlag1Reg, sizeof(chargerFlag1Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerFlag1Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (chargerFlag1Reg & TREG_FLAG)
//     {
//         printk("TREG signal rising threshold detected\n");
//         TREG_flag_status = true;
//     }
// #endif

//     return TREG_flag_status;
// }

// bool getChargetVBATFlag(i2c_BaseAddress_t bus)
// {
//     bool VBAT_present_flag_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_FLAG1, sizeof(chargerFlag1Reg));
//     CopyArray(ReceiveBuf, chargerFlag1Reg, sizeof(chargerFlag1Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerFlag1Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (chargerFlag1Reg & VBAT_PRESENT_FLAG)
//     {
//         printk("VBAT present status changed\n");
//         VBAT_present_flag_status = true;
//     }
// #endif

//     return VBAT_present_flag_status;
// }


// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t chargerFlag2Reg[1] = {0};
// bool getChargerFlag2(i2c_BaseAddress_t bus)
// {
//     bool charger_flag_2_status = false;
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_FLAG2, sizeof(chargerFlag2Reg));
//     CopyArray(ReceiveBuf, chargerFlag2Reg, sizeof(chargerFlag2Reg));


// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, chargerFlag2Reg, sizeof(chargerFlag2Reg));
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerFlag2Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (chargerFlag2Reg & (1 << 4))
//     {
//         printk(" Entered or existed VSYSMIN regulation\n");
//     }
//     else
//     {
//         charger_flag_2_status = true;
//         printk(" VSYSMIN Normal\n");
//     }

// #endif
//     return charger_flag_2_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t chargerFlag3Reg[1] = {0};
// bool getChargerFlag3(i2c_BaseAddress_t bus)
// {
//     bool charger_flag_3_status = false;
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_FLAG3, sizeof(chargerFlag3Reg));
//     CopyArray(ReceiveBuf, chargerFlag3Reg, sizeof(chargerFlag3Reg));

// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, chargerFlag3Reg, sizeof(chargerFlag3Reg));
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerFlag3Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if ((chargerFlag3Reg & (1 << 2)) || (chargerFlag3Reg & (1 << 1)) )
//     {
//         if (chargerFlag3Reg & (1 << 2))
//         {
//             printk("TS across cool temperature (T2) is detected\n");
//         }
//         if (chargerFlag3Reg & (1 << 1))
//         {
//             printk("TS across warm temperature (T3) is detected\n");
//         }
//     }
//     else
//     {
//         charger_flag_3_status = true;
//         printk(" TS_COOL_FLAG, TS_WARM_FLAG Normal\n");
//     }

// #endif
//     return charger_flag_3_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// // Define the flags
// #define TS_COOL_FLAG  (1 << 2)
// #define TS_WARM_FLAG  (1 << 1)

// bool getChargerTScoolFlag(i2c_BaseAddress_t bus)
// {
//     bool TS_cool_flag_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_FLAG3, sizeof(chargerFlag3Reg));
//     CopyArray(ReceiveBuf, chargerFlag3Reg, sizeof(chargerFlag3Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerFlag3Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (chargerFlag3Reg & TS_COOL_FLAG)
//     {
//         printk("TS across cool temperature (T2) is detected\n");
//         TS_cool_flag_status = true;
//     }
// #endif

//     return TS_cool_flag_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getChargerTSwarmFlag(i2c_BaseAddress_t bus)
// {
//     bool TS_warm_flag_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_FLAG3, sizeof(chargerFlag3Reg));
//     CopyArray(ReceiveBuf, chargerFlag3Reg, sizeof(chargerFlag3Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerFlag3Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (chargerFlag3Reg & TS_WARM_FLAG)
//     {
//         printk("TS across warm temperature (T3) is detected\n");
//         TS_warm_flag_status = true;
//     }
// #endif

//     return TS_warm_flag_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t faultFlag0Reg[1] = {0};
// bool getFault0Flag(i2c_BaseAddress_t bus)
// {
//     bool fault_flag_0_status = false;
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_FLAG0, sizeof(faultFlag0Reg));
//     CopyArray(ReceiveBuf, faultFlag0Reg, sizeof(faultFlag0Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultFlag0Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if ((faultFlag0Reg & (1 << 7)) || (faultFlag0Reg & (1 << 6))|| (faultFlag0Reg & (1 << 5)) ||(faultFlag0Reg & (1 << 4)) ||(faultFlag0Reg & (1 << 3)))
//     {
//         if (faultFlag0Reg & (1 << 7))
//         {
//             printk(" Enter or exit IBAT regulation\n");
//         }
//         if (faultFlag0Reg & (1 << 6))
//         {
//             printk(" Enter VBUS OVP\n");
//         }
//         if (faultFlag0Reg & (1 << 5))
//         {
//             printk(" Enter VBAT OVP\n");
//         }
//         if (faultFlag0Reg & (1 << 4))
//         {
//             printk(" Enter IBUS OCP\n");
//         }
//         if (faultFlag0Reg & (1 << 3))
//         {
//             printk(" Enter discharged OCP\n");
//         }
//     }
//     else
//     {
//         fault_flag_0_status = true;
//         printk(" IBAT_REG_FLAG, VBUS_OVP_FLAG, VBAT_OVP_FLAG, IBUS_OCP_FLAG, IBAT_OCP_FLAG Normal\n");
//     }

// #endif
//     return fault_flag_0_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// // Define the flags
// #define IBAT_REG_FLAG   (1 << 7)
// #define VBUS_OVP_FLAG   (1 << 6)
// #define VBAT_OVP_FLAG   (1 << 5)
// #define IBUS_OCP_FLAG   (1 << 4)
// #define IBAT_OCP_FLAG   (1 << 3)

// bool getIbatFaultFlag(i2c_BaseAddress_t bus)
// {
//     bool IBAT_reg_flag_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_FLAG0, sizeof(faultFlag0Reg));
//     CopyArray(ReceiveBuf, faultFlag0Reg, sizeof(faultFlag0Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultFlag0Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (faultFlag0Reg & IBAT_REG_FLAG)
//     {
//         printk("Enter or exit IBAT regulation\n");
//         IBAT_reg_flag_status = true;
//     }
// #endif

//     return IBAT_reg_flag_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getVbusOvpFaultFlag(i2c_BaseAddress_t bus)
// {
//     bool VBUS_OVP_flag_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_FLAG0, sizeof(faultFlag0Reg));
//     CopyArray(ReceiveBuf, faultFlag0Reg, sizeof(faultFlag0Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, *faultFlag0Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (faultFlag0Reg & VBUS_OVP_FLAG)
//     {
//         printk("Enter VBUS OVP\n");
//         VBUS_OVP_flag_status = true;
//     }
// #endif

//     return VBUS_OVP_flag_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getVbatOvpFaultFlag(i2c_BaseAddress_t bus)
// {
//     bool VBAT_OVP_flag_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_FLAG0, sizeof(faultFlag0Reg));
//     CopyArray(ReceiveBuf, faultFlag0Reg, sizeof(faultFlag0Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultFlag0Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (faultFlag0Reg & VBAT_OVP_FLAG)
//     {
//         printk("Enter VBAT OVP\n");
//         VBAT_OVP_flag_status = true;
//     }
// #endif

//     return VBAT_OVP_flag_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getIbusOcpFaultFlag(i2c_BaseAddress_t bus)
// {
//     bool IBUS_OCP_flag_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_FLAG0, sizeof(faultFlag0Reg));
//     CopyArray(ReceiveBuf, faultFlag0Reg, sizeof(faultFlag0Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultFlag0Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (faultFlag0Reg & IBUS_OCP_FLAG)
//     {
//         printk("Enter IBUS OCP\n");
//         IBUS_OCP_flag_status = true;
//     }
// #endif

//     return IBUS_OCP_flag_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getVbatOcpFaultFlag(i2c_BaseAddress_t bus)
// {
//     bool IBAT_OCP_flag_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_FLAG0, sizeof(faultFlag0Reg));
//     CopyArray(ReceiveBuf, faultFlag0Reg, sizeof(faultFlag0Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultFlag0Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (faultFlag0Reg & IBAT_OCP_FLAG)
//     {
//         printk("Enter discharged OCP\n");
//         IBAT_OCP_flag_status = true;
//     }
// #endif

//     return IBAT_OCP_flag_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t faultFlag1Reg[1] = {0};
// bool getFault1Flag(i2c_BaseAddress_t bus)
// {
//     bool fault_flag_1_status = false;
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_FLAG1, sizeof(faultFlag1Reg));
//     CopyArray(ReceiveBuf, faultFlag1Reg, sizeof(faultFlag1Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultFlag1Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if ((faultFlag1Reg & (1 << 7)) || (faultFlag1Reg & (1 << 6))|| (faultFlag1Reg & (1 << 2)))
//     {
//         if (faultFlag1Reg & (1 << 7))
//         {
//             printk(" Stop switching due to system short\n");
//         }
//         if (faultFlag1Reg & (1 << 6))
//         {
//             printk(" Stop switching due to system over-voltage\n");
//         }
//         if (faultFlag1Reg & (1 << 2))
//         {
//             printk(" TS shutdown signal rising threshold detected\n");
//         }

//     }
//     else
//     {
//         fault_flag_1_status = true;
//         printk(" VSYS_SHORT_FLAG, VSYS_OVP_FLAG, TSHUT_FLAG Normal\n");
//     }

// #endif
//     return fault_flag_1_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// // Define the flags
// #define VSYS_SHORT_FLAG (1 << 7)
// #define VSYS_OVP_FLAG   (1 << 6)
// #define TSHUT_FLAG      (1 << 2)

// bool getVsysShortFaultFlag(i2c_BaseAddress_t bus)
// {
//     bool VSYS_short_flag_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_FLAG1, sizeof(faultFlag1Reg));
//     CopyArray(ReceiveBuf, faultFlag1Reg, sizeof(faultFlag1Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultFlag1Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (faultFlag1Reg & VSYS_SHORT_FLAG)
//     {
//         printk("Stop switching due to system short\n");
//         VSYS_short_flag_status = true;
//     }
// #endif

//     return VSYS_short_flag_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getVsysOvpFaultFlag(i2c_BaseAddress_t bus)
// {
//     bool VSYS_OVP_flag_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_FLAG1, sizeof(faultFlag1Reg));
//     CopyArray(ReceiveBuf, faultFlag1Reg, sizeof(faultFlag1Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultFlag1Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (faultFlag1Reg & VSYS_OVP_FLAG)
//     {
//         printk("Stop switching due to system over-voltage\n");
//         VSYS_OVP_flag_status = true;
//     }
// #endif

//     return VSYS_OVP_flag_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// bool getTshutFaultFlag(i2c_BaseAddress_t bus)
// {
//     bool TSHUT_flag_status = false;

//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_FLAG1, sizeof(faultFlag1Reg));
//     CopyArray(ReceiveBuf, faultFlag1Reg, sizeof(faultFlag1Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultFlag1Reg);
// #endif

// #ifdef ENABLE_PRINT
//     if (faultFlag1Reg & TSHUT_FLAG)
//     {
//         printk("TS shutdown signal rising threshold detected\n");
//         TSHUT_flag_status = true;
//     }
// #endif

//     return TSHUT_flag_status;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t chargerMask0Reg[1] = {0};
// uint8_t* getChargerMask0(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_MASK0, sizeof(chargerMask0Reg));
//     CopyArray(ReceiveBuf, chargerMask0Reg, sizeof(chargerMask0Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerMask0Reg);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return chargerMask0Reg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// void setChargerMask0
// (
//     i2c_BaseAddress_t bus, 
//     uint8_t iInDpm_mask,
//     uint8_t vInDpm_mask,
//     uint8_t wd_mask,
//     uint8_t poorSrc_mask,
//     uint8_t pg_mask,
//     uint8_t ac2_present_mask,
//     uint8_t ac1_present_mask,
//     uint8_t vBus_present_mask
// )
// {
//     // Validate the input values
//     if (iInDpm_mask > 1 || vInDpm_mask > 1 || wd_mask > 1 || poorSrc_mask > 1 || pg_mask > 1 || ac2_present_mask > 1 || ac1_present_mask > 1 || vBus_present_mask > 1) {
//         // Invalid values, do not proceed
//         return;
//     }

//     // Calculate the register value
//     uint8_t reg_data = (iInDpm_mask << 7) | (vInDpm_mask << 6) | (wd_mask << 5) | (poorSrc_mask << 4) | (pg_mask << 3) | (ac2_present_mask << 2) | (ac1_present_mask << 1) | (vBus_present_mask);

//     // Write the data to the register
//     I2C_Master_WriteReg(bus, BQ25798_ADDRESS, CHARGER_MASK0, &reg_data, sizeof(reg_data));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, reg_data);
// #endif
// #ifdef ENABLE_PRINT
//     // Print the updated values
// #endif
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t chargerMask1Reg[1] = {0};
// uint8_t* getChargerMask1(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_MASK1, sizeof(chargerMask1Reg));
//     CopyArray(ReceiveBuf, chargerMask1Reg, sizeof(chargerMask1Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerMask1Reg);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return chargerMask1Reg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// void setChargerMask1
// (
//     i2c_BaseAddress_t bus,
//     uint8_t chg_mask,
//     uint8_t ico_mask,
//     uint8_t vbus_mask,
//     uint8_t treg_mask,
//     uint8_t vbat_present_mask,
//     uint8_t bc12_done_mask
// )
// {
//     // Validate the input values
//     if (chg_mask > 1 || ico_mask > 1 || vbus_mask > 1 || treg_mask > 1 || vbat_present_mask > 1 || bc12_done_mask > 1) {
//         // Invalid values, do not proceed
//         return;
//     }

//     // Calculate the register value
//     uint8_t reg_data = (chg_mask << 7) | (ico_mask << 6) | (vbus_mask << 4) | (treg_mask << 2) | (vbat_present_mask << 1) | bc12_done_mask;

//     // Write the data to the register
//     I2C_Master_WriteReg(bus, BQ25798_ADDRESS, CHARGER_MASK1, &reg_data, sizeof(reg_data));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, reg_data);
// #endif
// #ifdef ENABLE_PRINT
//     // Print the updated values
// #endif
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t chargerMask2Reg[1] = {0};
// uint8_t* getChargerMask2(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_MASK2, sizeof(chargerMask2Reg));
//     CopyArray(ReceiveBuf, chargerMask2Reg, sizeof(chargerMask2Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerMask2Reg);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return chargerMask2Reg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t chargerMask3Reg[1] = {0};
// uint8_t* getChargerMask3(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, CHARGER_MASK3, sizeof(chargerMask3Reg));
//     CopyArray(ReceiveBuf, chargerMask3Reg, sizeof(chargerMask3Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, chargerMask3Reg);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return chargerMask3Reg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// void setChargerMask3
// (
//     i2c_BaseAddress_t bus,
//     uint8_t vbatOtg_low_mask,
//     uint8_t ts_cold_mask,
//     uint8_t ts_cool_mask,
//     uint8_t ts_warm_mask,
//     uint8_t ts_hot_mask
// )
// {
//     // Validate the input values
//     if (vbatOtg_low_mask > 1 || ts_cold_mask > 1 || ts_cool_mask > 1 || ts_warm_mask > 1 || ts_hot_mask > 1) {
//         // Invalid values, do not proceed
//         return;
//     }

//     // Calculate the register value
//     uint8_t reg_data = (vbatOtg_low_mask << 4) | (ts_cold_mask << 3) | (ts_cool_mask << 2) | (ts_warm_mask << 1) | ts_hot_mask;

//     // Write the data to the register
//     I2C_Master_WriteReg(bus, BQ25798_ADDRESS, CHARGER_MASK3, &reg_data, sizeof(reg_data));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, reg_data);
// #endif
// #ifdef ENABLE_PRINT
//     // Print the updated values
// #endif
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t faultMask0Reg[1] = {0};
// uint8_t* getChargerFaultMask0(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_MASK0, sizeof(faultMask0Reg));
//     CopyArray(ReceiveBuf, faultMask0Reg, sizeof(faultMask0Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultMask0Reg);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return faultMask0Reg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// void setChargerFaultMask0
// (
//     i2c_BaseAddress_t bus,
//     uint8_t ibat_reg_mask,
//     uint8_t vbus_ovp_mask,
//     uint8_t vbat_ovp_mask,
//     uint8_t ibus_ocp_mask,
//     uint8_t ibat_ocp_mask,
//     uint8_t conv_ocp_mask,
//     uint8_t vac2_ovp_mask,
//     uint8_t vac1_ovp_mask
// )
// {
//     // Validate the input values
//     if (ibat_reg_mask > 1 || vbus_ovp_mask > 1 || vbat_ovp_mask > 1 || ibus_ocp_mask > 1 || ibat_ocp_mask > 1 || conv_ocp_mask > 1 || vac2_ovp_mask > 1 || vac1_ovp_mask > 1) {
//         // Invalid values, do not proceed
//         return;
//     }

//     // Calculate the register value
//     uint8_t reg_data = (ibat_reg_mask << 7) | (vbus_ovp_mask << 6) | (vbat_ovp_mask << 5) | (ibus_ocp_mask << 4) | (ibat_ocp_mask << 3) | (conv_ocp_mask << 2) | (vac2_ovp_mask << 1) | vac1_ovp_mask;

//     // Write the data to the register
//     I2C_Master_WriteReg(bus, BQ25798_ADDRESS, FAULT_MASK0, &reg_data, sizeof(reg_data));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, reg_data);
// #endif
// #ifdef ENABLE_PRINT
//     // Print the updated values
// #endif
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t faultMask1Reg[1] = {0};
// uint8_t* getChargerFaultMask1(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, FAULT_MASK1, sizeof(faultMask1Reg));
//     CopyArray(ReceiveBuf, faultMask1Reg, sizeof(faultMask1Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, faultMask1Reg);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return faultMask1Reg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// void setChargerFaultMask1
// (
//     i2c_BaseAddress_t bus,
//     uint8_t vsys_short_mask,
//     uint8_t vsys_ovp_mask,
//     uint8_t otg_ovp_mask,
//     uint8_t otg_uvp_mask,
//     uint8_t tshut_mask
// )
// {
//     // Validate the input values
//     if (vsys_short_mask > 1 || vsys_ovp_mask > 1 || otg_ovp_mask > 1 || otg_uvp_mask > 1 || tshut_mask > 1) {
//         // Invalid values, do not proceed
//         return;
//     }

//     // Calculate the register value
//     uint8_t reg_data = (vsys_short_mask << 7) | (vsys_ovp_mask << 6) | (otg_ovp_mask << 5) | (otg_uvp_mask << 4) | (tshut_mask << 2);

//     // Write the data to the register
//     I2C_Master_WriteReg(bus, BQ25798_ADDRESS, FAULT_MASK1, &reg_data, sizeof(reg_data));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, reg_data);
// #endif
// #ifdef ENABLE_PRINT
//     // Print the updated values
// #endif
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t adcControlReg[1] = {0};
// uint8_t* getAdcControlParam(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, ADC_CTRL, sizeof(adcControlReg));
//     CopyArray(ReceiveBuf, adcControlReg, sizeof(adcControlReg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, adcControlReg);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return adcControlReg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// void setAdcControlParam
// (
//     i2c_BaseAddress_t bus,
//     uint8_t adc_en,
//     uint8_t adc_rate,
//     uint8_t adc_sample,
//     uint8_t adc_avg,
//     uint8_t adc_avg_init
// )
// {
//     // Validate the input values
//     if (adc_en > 1 || adc_rate > 1 || adc_sample > 3 || adc_avg > 1 || adc_avg_init > 1) {
//         // Invalid values, do not proceed
//         return;
//     }

//     // Calculate the register value
//     uint8_t reg_data = (adc_en << 7) | (adc_rate << 6) | (adc_sample << 4) | (adc_avg << 3) | (adc_avg_init << 2);

//     // Write the data to the register
//     I2C_Master_WriteReg(bus, BQ25798_ADDRESS, ADC_CTRL, &reg_data, sizeof(reg_data));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, reg_data);
// #endif
// #ifdef ENABLE_PRINT
//     // Print the updated values
// #endif
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t adcFunctionDisable0Reg[1] = {0};
// uint8_t* getAdcEnable0stat(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, ADC_FUNCTION_DISABLE0, sizeof(adcFunctionDisable0Reg));
//     CopyArray(ReceiveBuf, adcFunctionDisable0Reg, sizeof(adcFunctionDisable0Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, adcFunctionDisable0Reg);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return adcFunctionDisable0Reg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// void setAdcEnable0stat
// (
//     i2c_BaseAddress_t bus,
//     uint8_t ibus_adc_dis,
//     uint8_t ibat_adc_dis,
//     uint8_t vbus_adc_dis,
//     uint8_t vbat_adc_dis,
//     uint8_t vsys_adc_dis,
//     uint8_t ts_adc_dis,
//     uint8_t tdie_adc_dis
// )
// {
//     // Validate the input values
//     if (ibus_adc_dis > 1 || ibat_adc_dis > 1 || vbus_adc_dis > 1 || vbat_adc_dis > 1 || vsys_adc_dis > 1 || ts_adc_dis > 1 || tdie_adc_dis > 1) {
//         // Invalid values, do not proceed
//         return;
//     }

//     // Calculate the register value
//     uint8_t reg_data = (ibus_adc_dis << 7) | (ibat_adc_dis << 6) | (vbus_adc_dis << 5) | (vbat_adc_dis << 4) | (vsys_adc_dis << 3) | (ts_adc_dis << 2) | (tdie_adc_dis << 1);

//     // Write the data to the register
//     I2C_Master_WriteReg(bus, BQ25798_ADDRESS, ADC_FUNCTION_DISABLE0, &reg_data, sizeof(reg_data));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, reg_data);
// #endif
// #ifdef ENABLE_PRINT
//     // Print the updated values
// #endif
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t adcFunctionDisable1Reg[1] = {0};
// uint8_t* getAdcEnable1stat(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, ADC_FUNCTION_DISABLE1, sizeof(adcFunctionDisable1Reg));
//     CopyArray(ReceiveBuf, adcFunctionDisable1Reg, sizeof(adcFunctionDisable1Reg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, adcFunctionDisable1Reg[0]);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return adcFunctionDisable1Reg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t ibusADCReg[2] = {0, 0};
// uint8_t* getIbus(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, IBUS_ADC, sizeof(ibusADCReg));
//     CopyArray(ReceiveBuf, ibusADCReg, sizeof(ibusADCReg));

// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, ibusADCReg, sizeof(ibusADCReg));
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, ibusADCReg[0]);
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, ibusADCReg[1]);
// #endif


// #ifdef ENABLE_PRINT
// #endif
//     return ibusADCReg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t ibatADCReg[2] = {0, 0};
// uint8_t* getIbat(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, IBAT_ADC, sizeof(ibatADCReg));
//     CopyArray(ReceiveBuf, ibatADCReg, sizeof(ibatADCReg));

// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, ibatADCReg, sizeof(ibatADCReg));
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, ibatADCReg[0]);
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, ibatADCReg[1]);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return ibatADCReg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t vbusADCReg[2] = {0, 0};
// uint8_t* getVbus(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, VBUS_ADC, sizeof(vbusADCReg));
//     CopyArray(ReceiveBuf, vbusADCReg, sizeof(vbusADCReg));

// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, vbusADCReg, sizeof(vbusADCReg));
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, vbusADCReg[0]);
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, vbusADCReg[1]);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return vbusADCReg;

// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t vac1ADCReg[2] = {0, 0};
// uint8_t* getVac1(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, VAC1_ADC, sizeof(vac1ADCReg));
//     CopyArray(ReceiveBuf, vac1ADCReg, sizeof(vac1ADCReg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, vac1ADCReg[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, vac1ADCReg[1]);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return vac1ADCReg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t vac2ADCReg[2] = {0, 0};
// uint8_t* getVac2(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, VAC2_ADC, sizeof(vac2ADCReg));
//     CopyArray(ReceiveBuf, vac2ADCReg, sizeof(vac2ADCReg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, vac2ADCReg[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, vac2ADCReg[1]);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return vac2ADCReg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t vbatADCReg[2] = {0, 0};
// // uint16_t  read_vbat_adc_reg()
// uint8_t* getVbat(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, VBAT_ADC, sizeof(vbatADCReg));
//     CopyArray(ReceiveBuf, vbatADCReg, sizeof(vbatADCReg));

// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, vbatADCReg, sizeof(vbatADCReg));
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, vbatADCReg[0]);
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, vbatADCReg[1]);
// #endif

// #ifdef ENABLE_PRINT
//     // hex2dec_withOffset("VBAT", vbatADCReg[0], vbatADCReg[1], 1, 0, "mV");
// #endif
//     // return (vbatADCReg[0] << 8) | vbatADCReg[1];
//     return vbatADCReg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t vsysADCReg[2] = {0, 0};
// uint8_t* getVsys(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, VSYS_ADC, sizeof(vsysADCReg));
//     CopyArray(ReceiveBuf, vsysADCReg, sizeof(vsysADCReg));

// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, vsysADCReg, sizeof(vsysADCReg));
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, vsysADCReg[0]);
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, vsysADCReg[1]);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return vsysADCReg;

// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t tsADCReg[2] = {0, 0};
// uint8_t* getBatTemp(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, TS_ADC, sizeof(tsADCReg));
//     CopyArray(ReceiveBuf, tsADCReg, sizeof(tsADCReg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, tsADCReg[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, tsADCReg[1]);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return tsADCReg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t tdieADCReg[2] = {0, 0};
// uint8_t* getDieTemp(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, TDIE_ADC, sizeof(tdieADCReg));
//     CopyArray(ReceiveBuf, tdieADCReg, sizeof(tdieADCReg));

// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, tdieADCReg, sizeof(tdieADCReg));
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, tdieADCReg[0]);
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, tdieADCReg[1]);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return tdieADCReg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t dPlusADCReg[2] = {0, 0};
// uint8_t* getVdplus(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, DPLUS_ADC, sizeof(dPlusADCReg));
//     CopyArray(ReceiveBuf, dPlusADCReg, sizeof(dPlusADCReg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, dPlusADCReg[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, dPlusADCReg[1]);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return dPlusADCReg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t dMinusADCReg[2] = {0, 0};
// uint8_t* getVdminus(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, DMINUS_ADC, sizeof(dMinusADCReg));
//     CopyArray(ReceiveBuf, dMinusADCReg, sizeof(dMinusADCReg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, dMinusADCReg[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, dMinusADCReg[1]);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return dMinusADCReg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t dpdmDriverReg[1];
// uint8_t* getDpdmDriver(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, DPDM_DRIVER, sizeof(dpdmDriverReg));
//     CopyArray(ReceiveBuf, dpdmDriverReg, sizeof(dpdmDriverReg));

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, dpdmDriverReg[0]);
// #endif

// #ifdef ENABLE_PRINT
// #endif
//     return dpdmDriverReg;
// }

// //*****************************************************************************
// // See bq25798.h for details of how to use this function.
// //*****************************************************************************
// uint8_t partInformationReg[1];
// uint8_t* getChargerInfo(i2c_BaseAddress_t bus)
// {
//     I2C_Master_ReadReg(bus, BQ25798_ADDRESS, PART_INFO, sizeof(partInformationReg));
//     CopyArray(ReceiveBuf, partInformationReg, sizeof(partInformationReg));

// //uint8_t partNumber = (partInformationReg[0] >> 3) & 0x07;
// //uint8_t deviceRevision = partInformationReg[0] & 0x07;
// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, partInformationReg, sizeof(partInformationReg));
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, partInformationReg[0]);
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, partNumber);
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, deviceRevision);
// #endif

// #ifdef ENABLE_PRINT
//     if (partNumber == 0x03 && deviceRevision == 0x01) {
//         printk("right Part Number and deviceRevision\n");
//     } else {
//         printk("error Part_Information\n");
//     }


//     // if (partNumber == 0x03) {
//     //     printk("Part Number: BQ25798\n");
//     // } else {
//     //     printk("Unknown Part Number\n");
//     // }
//     // if (deviceRevision == 0x01) {
//     //     printk("Device Revision: BQ2579\n");
//     // } else {
//     //     printk("Unknown Device Revision\n");
//     // }

// #endif
//     return partInformationReg;
// }

// /******************************************************************************
//  * @brief Convert hex to dec with offset
//  */
// void hex2dec_withOffset(const char* name, uint8_t value2, uint8_t value1, uint8_t bit_size, uint16_t offset, const char* unit) {
//     int decValue = (value2 * 256 + value1)*bit_size+offset;
//     char decValue_string[20];
//     sprintf(decValue_string, "%d", decValue);
//     printk(name);
//     printk(": ");
//     printk(decValue_string);
//     printk(unit);
//     printk("\n");

// }
