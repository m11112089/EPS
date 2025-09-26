// /*
//  * bq40z50.c
//  *
//  *  Created on: June 13, 2023
//  *      Author: FreddieJ
//  *      Code formatting: Wayne
//  */

// #include <bq40z50.h>
// #include "liscoDriver/msp430_i2c.h"
// #include <msp430_uart.h>
// #define NUM_OPS 3
// bool CAPM_Flag = false;
// extern uint8_t ReceiveBuf[MAX_BUFFER_SIZE];

// /******************************************************************************
//  * @brief Initialize TI bq40z50 battery manager
//  */
// // void battteryMonitorInit(void) {
// //     UCB2CTLW0 = UCSWRST;                      // Enable SW reset
// //     UCB2CTLW0 |= UCMODE_3 | UCMST | UCSSEL__SMCLK | UCSYNC; // I2C master mode, SMCLK
// //     UCB2BRW = 160;                            // fSCL = SMCLK/160 = ~100kHz
// //     UCB2I2CSA = BQ40Z50_ADDRESS;                   // Slave Address
// //     UCB2CTLW0 &= ~UCSWRST;                    // Clear SW reset, resume operation
// //     UCB2IE |= UCNACKIE;
// // }

// /******************************************************************************
//  * @brief Reads a low capacity alarm threshold for the battery pack.
//  * @param bq40z50 address
//  * @param register address (0x01)
//  * @return The pack voltage threshold (in mAh "CAPM=0" or 10mWh "CAPM=1")
//  */
// uint8_t RemainingCapacityAlarm[2] = {0, 0};

// void batteryRemainingCapacityAlarm(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, REMAINING_CAPACITY_ALARM, sizeof(RemainingCapacityAlarm));
//     CopyArray(ReceiveBuf, RemainingCapacityAlarm, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, RemainingCapacityAlarm[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, RemainingCapacityAlarm[0]);
// #endif
// #ifdef ENABLE_PRINT
//     if (CAPM_Flag == true) {
//         hex2dec("Average Power",RemainingCapacityAlarm[1],RemainingCapacityAlarm[0],"cWh");
//     } else {
//         hex2dec("Average Power",RemainingCapacityAlarm[1],RemainingCapacityAlarm[0],"mAh");
//     }
// #endif
// }

// /******************************************************************************
//  * @brief Reads a remaining time to fully discharge alarm threshold for the battery pack.
//  * @param bq40z50 address
//  * @param register address (0x02)
//  * @return The pack discharge time threshold (in min)
//  */
// uint8_t RemainingTimeAlarm[2] = {0, 0};

// void batteryRemainingTimeAlarm(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, REMAINING_TIME_ALARM, sizeof(RemainingTimeAlarm));
//     CopyArray(ReceiveBuf, RemainingTimeAlarm, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, RemainingTimeAlarm[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, RemainingTimeAlarm[0]);
// #endif
// #ifdef ENABLE_PRINT
//     //todo
// #endif
// }

// /******************************************************************************
//  * @brief Reads the battery mode configuration
//  * @param bq40z50 address
//  * @param register address (0x03)
//  * @return Battery mode configuration
//  */
// uint8_t BatteryMode[2] = {0, 0};


// void batteryMode(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, BATTERY_MODE, sizeof(BatteryMode));
//     CopyArray(ReceiveBuf, BatteryMode, 2);

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, BatteryMode[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, BatteryMode[0]);
// #endif
// #ifdef ENABLE_PRINT
//     // Bit 0: ICC (Internal Charge Controller)
//     if ((BatteryMode[0] & 0x01) == 0x01) {
//         printk("Internal Charge Controller supported\n");
//     } else {
//         printk("Internal Charge Controller not supported\n");
//     }

//     // Bit 1: PBS (Primary Battery Support)
//     if ((BatteryMode[0] & 0x02) == 0x02) {
//         printk("Primary or Secondary Battery Support\n");
//     } else {
//         printk("Function is not supported\n");
//     }

//     // Bits 2-6: Reserved (RSVD)

//     // Bit 7: CF (Condition Flag)
//     if ((BatteryMode[0] & 0x80) == 0x80) {
//         printk("Conditioning cycle requested\n");
//     } else {
//         printk("Battery OK\n");
//     }

//     // Bit 8: CC (Charge Controller Enabled)
//     if ((BatteryMode[1] & 0x01) == 0x01) {
//         printk("Internal charge controller enabled\n");
//     } else {
//         printk("Internal charge controller disabled\n");
//     }
//     // Bit 9: PB ( Primary Battery)
//     if ((BatteryMode[1] & 0x01) == 0x02) {
//         printk(" Battery operating in its primary roled\n");
//     } else {
//         printk("Battery operating in its secondary role\n");
//     }

//     // Bits 10-12: Reserved (RSVD)

//     // Bit 13: AM (ALARM Mode)
//     if ((BatteryMode[1] & 0x20) == 0x20) {
//         printk("Disables alarm warning broadcasts\n");
//     } else {
//         printk("Enables alarm warning broadcasts\n");
//     }

//     // Bit 14: CHGM (CHARGER Mode)
//     if ((BatteryMode[1] & 0x40) == 0x40) {
//         printk("Disables ChargingVoltage() and ChargingCurrent() broadcasts\n");
//     } else {
//         printk("Enables ChargingVoltage() and ChargingCurrent() broadcasts\n");
//     }

//     // Bit 15: CAPM (CAPACITY Mode)
//     if ((BatteryMode[1] & 0x80) == 0x80) {
//         printk("Reports in cW or cWh\n");
//         CAPM_Flag = true;
//     } else {
//         printk("Reports in mA or mAh\n");
//         CAPM_Flag = false;
//     }

// #endif
//     wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads the value used in calculating AtRateTimeToFull() and AtRateTimeToEmpty()
//  * @param bq40z50 address
//  * @param register address (0x04)
//  * @return The value used in AtRateTime -toFull -toEmpty (mA "CAPM=0" or 10mW "CAPM=1")
//  */
// uint8_t AtRate[2] = {0, 0};

// void batteryAtRate(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, AT_RATE, sizeof(AtRate));
//     CopyArray(ReceiveBuf, AtRate, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AtRate[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AtRate[0]);
// #endif
// #ifdef ENABLE_PRINT
//     if (CAPM_Flag == true) {
//         hex2dec("Average Power",AtRate[1],AtRate[0],"cWh");
//     } else {
//         hex2dec("Average Power",AtRate[1],AtRate[0],"mAh");
//     }
// #endif
//     wait_ms(1000);
// }


// /******************************************************************************
//  *                                                                            *
//  *                           Callable API functions                           *
//  *                                                                            *
//  ******************************************************************************/


// /******************************************************************************
//  * @brief Reads the remaining time-to-fully charge the battery pack. (in minutes)
//  *
//  * @note 65535 denotes not being charged
//  */
// uint8_t rateTimeToFull[2] = {0, 0};

// void batteryRateTimeToFull(i2c_BaseAddress_t bus) {
//     // Master reads the remaining time-to-fully charge the battery pack (minutes)
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, AT_RATE_TIME_TO_FULL, sizeof(rateTimeToFull));
//     // Copy the received register value (stored in FRAM) to the rateTimeToFull array
//     CopyArray(ReceiveBuf, rateTimeToFull, 2);
//     // Transmit the data via UART (debugging mode)
//     #ifdef UART_transmitData
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, rateTimeToFull[1]);
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, rateTimeToFull[0]);
//     #endif
//     // Print the value if enabled
//     #ifdef ENABLE_PRINT
//         hex2dec("batteryRateTimeToFull",rateTimeToFull[1],rateTimeToFull[0],"min");
//     #endif
//     wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads the remaining time-to-fully discharge the battery pack. (in minutes)
//  *
//  * @note 65535 denotes not being charged
//  */
// uint8_t rateTimeToEmpty[2] = {0, 0};

// void batteryRateTimeToEmpty(i2c_BaseAddress_t bus) {
//     // Master reads the remaining time-to-fully discharge the battery pack (minutes)
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, AT_RATE_TIME_TO_EMPTY, sizeof(rateTimeToEmpty));
//     // Copy the received register value (stored in FRAM) to the rateTimeToEmpty array
//     CopyArray(ReceiveBuf, rateTimeToEmpty, 2);
//     // Transmit the data via UART (debugging mode)
//     #ifdef UART_transmitData
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, rateTimeToEmpty[1]);
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, rateTimeToEmpty[0]);
//     #endif
//     // Print the value if enabled
//     #ifdef ENABLE_PRINT
//         hex2dec("rateTimeToEmpty",rateTimeToEmpty[1],rateTimeToEmpty[0],"min");
//     #endif
//     wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads TI BQ40z50 IC temperature
//  * @param BQ40Z50 address
//  * @param Temperature Register (0x08)
//  * @return Temp value in hex (0.1 degrees Kelvin)
//  */
// uint8_t ic_temperature[2] = {0, 0};

// void batteryMonitorTemperature(i2c_BaseAddress_t bus) {
//     // Master reads the temperature of the BQ40z50 IC
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, TEMPERATURE, sizeof(ic_temperature));
//     // Copy the received register value (stored in FRAM) to the ic_temperature array
//     CopyArray(ReceiveBuf, ic_temperature, 2);
//     // Transmit the data via UART (debugging mode)
//     #ifdef UART_transmitData
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, ic_temperature[1]);
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, ic_temperature[0]);
//     #endif
//     // Print the value if enabled
//     #ifdef ENABLE_PRINT
//         // Hex2dec
//         int decimalValue = (ic_temperature[1]) * 256 + (ic_temperature[0]);
//         // Change to celsius and print
//         float celsiusValue = decimalValue / 10.0 - 273.15;
//         char buffer[20];
//         sprintf(buffer, "%d", (int)celsiusValue);
//         printk(buffer);
//         printk(" degC\n");
//     #endif
//     wait_ms(1000);
// }

// /******************************************************************************
//  * @brief This cmd reads battery pack voltage
//  * @param bq40z50 address
//  * @param Temperature Register (0x09)
//  * @return Pack voltage in mV
//  */
// uint8_t pack_voltage[2] = {0, 0};

// uint8_t* batteryPackVoltage(i2c_BaseAddress_t bus) {
//     // Master reads the battery pack voltage
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, PACK_VOLTAGE, sizeof(pack_voltage));
//     // Wait for slave response
//     wait_ms(1);
//     // Copy the received register value (stored in FRAM) to the pack_voltage array
//     CopyArray(ReceiveBuf, pack_voltage, 2);
//     // Transmit the data via UART (debugging mode)
//     #ifdef UART_transmitData
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, pack_voltage[1]);
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, pack_voltage[0]);
//     #endif
//     // Print the value if enabled
//     #ifdef ENABLE_PRINT
//         hex2dec("pack_voltage",pack_voltage[1],pack_voltage[0],"mV");
//     #endif
//     // Clear
//     ReceiveBuf[0] = 0;
//     ReceiveBuf[1] = 0;
//     // Delay for 50ms (why use vTaskDelay instead of wait_ms?)


//     return pack_voltage;
// }

// /******************************************************************************
//  * @brief Reads the measured current from the coulumb counter
//  * @param bq40z50 address
//  * @param register address (0x0A)
//  * @return Pack current in mA
//  */
// uint8_t pack_current[2] = {0, 0};

// uint8_t* batteryPackCurrent(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, CURRENT, sizeof(pack_current));
//     wait_ms(1);
//     CopyArray(ReceiveBuf, pack_current, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, pack_current[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, pack_current[0]);
// #endif
// #ifdef ENABLE_PRINT
//     hex2dec("pack_voltage",pack_current[1],pack_current[0],"mA");
// #endif
// //    vTaskDelay(50);
//     ReceiveBuf[0] = 0;
//     ReceiveBuf[1] = 0;

//     return pack_current;
// }

// /******************************************************************************
//  * @brief Reads the measured average current
//  * @param bq40z50 address
//  * @param register address (0x0B)
//  * @return Average Current in mA
//  */
// uint8_t pack_averagecurrent[2] = {0, 0};

// void batteryPackAverageCurrent(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, AVERAGE_CURRENT, sizeof(pack_averagecurrent));
//     CopyArray(ReceiveBuf, pack_averagecurrent, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, pack_averagecurrent[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, pack_averagecurrent[0]);
// #endif
// #ifdef ENABLE_PRINT
//     hex2dec("pack_voltage",pack_averagecurrent[1],pack_averagecurrent[0],"mA");
// #endif
//     wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads the battery relative SOC
//  * @param bq40z50 address
//  * @param register address (0x0D)
//  * @return Relative SoC (in %)
//  */
// uint8_t relative_SOC[1] = {0};

// uint8_t* batteryRelativeSOC(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, RELATIVE_SOC, sizeof(relative_SOC));
//     CopyArray(ReceiveBuf, relative_SOC, 1);
//     ReceiveBuf[0] = 0;
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, relative_SOC[0]);
// #endif
// #ifdef ENABLE_PRINT
//     hex2dec("pack_voltage",0,relative_SOC[0],"mA");
// #endif
// //    vTaskDelay(50);
//     return relative_SOC;
// }

// /******************************************************************************
//  * @brief Reads the battery absolute SOC
//  * @param bq40z50 address
//  * @param register address (0x0E)
//  * @return Absolute SoC (in %)
//  */
// uint8_t absolute_SOC[1] = {0};

// void batteryAbsoluteSOC(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, ABSOLUTE_SOC, sizeof(absolute_SOC));
//     CopyArray(ReceiveBuf, absolute_SOC, 1);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, absolute_SOC[0]);

// #endif
// #ifdef ENABLE_PRINT
//     hex2dec("pack_voltage",0,absolute_SOC[0],"mA");
// #endif
//     wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Predicts the remaining battery capacity
//  * @param bq40z50 address
//  * @param register address (0x0F)
//  * @return The remaining capacity (mAh "CAPM=0" or 10wWh "CAPM=1")
//  */
// uint8_t remaining_capacity[2] = {0, 0};

// void batteryRemainingCapacity(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, REMAINING_CAPACITY, sizeof(remaining_capacity));
//     CopyArray(ReceiveBuf, remaining_capacity, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, remaining_capacity[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, remaining_capacity[0]);
// #endif
// #ifdef ENABLE_PRINT
//     if (CAPM_Flag == true) {
//         hex2dec("RemainingCapacity",remaining_capacity[1],remaining_capacity[0],"cWh");
//     } else {
//         hex2dec("RemainingCapacity",remaining_capacity[1],remaining_capacity[0],"mAh");
//     }
// #endif
//     wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Estimates the full charged battery capacity after cycling (in mA)
//  * @param bq40z50 address
//  * @param register address (0x10)
//  * @return The full capacity (mAh "CAPM=0" or 10mWh "CAPM=1")
//  */
// uint8_t fullCharge_capacity[2] = {0, 0};

// void batteryFullChargeCapacity(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, FULL_CHARGE_CAPACITY, sizeof(fullCharge_capacity));
//     CopyArray(ReceiveBuf, fullCharge_capacity, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, fullCharge_capacity[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, fullCharge_capacity[0]);
// #endif
// #ifdef ENABLE_PRINT
//     if (CAPM_Flag == true) {
//         hex2dec("RemainingCapacity",fullCharge_capacity[1],fullCharge_capacity[0],"cWh");
//     } else {
//         hex2dec("RemainingCapacity",fullCharge_capacity[1],fullCharge_capacity[0],"mAh");
//     }
// #endif
//     wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Predicts the remaining battery capacity based on the present discharging rate
//  * @param bq40z50 address
//  * @param register address (0x11)
//  * @return The remaining battery capacity (in min)
//  *
//  * @note 65535 is not being discharged
//  */
// uint8_t RunTimeToEmpty[2] = {0, 0};

// void batteryRunTimeToEmpty(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, RUN_TIME_TO_EMPTY, sizeof(RunTimeToEmpty));
//     CopyArray(ReceiveBuf, RunTimeToEmpty, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, RunTimeToEmpty[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, RunTimeToEmpty[0]);
// #endif
// #ifdef ENABLE_PRINT
//     hex2dec("RemainingCapacity",RunTimeToEmpty[1],RunTimeToEmpty[0],"min");
// #endif
//     wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Predicts the remaining battery capacity based on AverageCurrent
//  * @param bq40z50 address
//  * @param register address (0x12)
//  * @return The remaining battery capacity (in min)
//  *
//  * @note 65535 is not being discharged
//  */
// uint8_t AverateTimeToEmpty[2] = {0, 0};

// void batteryAverateTimeToEmpty(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, AVERAGE_TIME_TO_EMPTY, sizeof(AverateTimeToEmpty));
//     CopyArray(ReceiveBuf, AverateTimeToEmpty, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AverateTimeToEmpty[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AverateTimeToEmpty[0]);
// #endif
// #ifdef ENABLE_PRINT
//     hex2dec("AverateTimeToEmpty",AverateTimeToEmpty[1],AverateTimeToEmpty[0],"min");
// #endif
//     wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads the desired charging current
//  * @param bq40z50 address
//  * @param register address (0x14)
//  * @return The desired charging current (in mA)
//  *
//  * @note 65535 is the maximum current
//  */
// uint8_t ChargingCurrent[2] = {0, 0};

// void batteryChargingCurrent(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, CHARGING_CURRENT, sizeof(ChargingCurrent));
//     CopyArray(ReceiveBuf, ChargingCurrent, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, ChargingCurrent[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, ChargingCurrent[0]);
// #endif
// #ifdef ENABLE_PRINT
//     hex2dec("ChargingCurrent",ChargingCurrent[1],ChargingCurrent[0],"mA");
// #endif
//     wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads the desired charging voltage
//  * @param bq40z50 address
//  * @param register address (0x15)
//  * @return The desired charging voltage (in mV)
//  *
//  * @note 65535 is the maximum voltage
//  */
// uint8_t ChargingVoltage[2] = {0, 0};

// void batteryChargingVoltage(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, CHARGING_VOLTAGE, sizeof(ChargingVoltage));
//     CopyArray(ReceiveBuf, ChargingVoltage, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, ChargingVoltage[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, ChargingVoltage[0]);
// #endif
// #ifdef ENABLE_PRINT
//     hex2dec("ChargingVoltage",ChargingVoltage[1],ChargingVoltage[0],"mV");
// #endif
//     wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads the battery status information
//  * @param bq40z50 address
//  * @param register address (0x16)
//  * @return Battery status info
//  */
// uint8_t BatteryStatus[2] = {0, 0};

// void batteryStatus(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, BATTERY_STATUS, sizeof(BatteryStatus));
//     CopyArray(ReceiveBuf, BatteryStatus, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, BatteryStatus[1]);//bit 8~15
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, BatteryStatus[0]);//bit 0~7
// #endif
// #ifdef ENABLE_PRINT
//     if ((BatteryStatus[0] & 0x00) == 0x00) { // Bit 0~3
//             printk("OK\n");
//         } else if ((BatteryStatus[0] & 0x01) == 0x01) {
//             printk("Busy\n");
//         } else if ((BatteryStatus[0] & 0x02) == 0x02) {
//             printk("Reserved Command\n");
//         } else if ((BatteryStatus[0] & 0x03) == 0x03) {
//             printk("Unsupported Command\n");
//         } else if ((BatteryStatus[0] & 0x04) == 0x04) {
//             printk("Access Denied\n");
//         } else if ((BatteryStatus[0] & 0x05) == 0x05) {
//             printk("Overflow/Underflow\n");
//         } else if ((BatteryStatus[0] & 0x06) == 0x06) {
//             printk("Bad Size\n");
//         } else if ((BatteryStatus[0] & 0x07) == 0x07) {
//             printk("Unknown Error\n");
//         }

//         if ((BatteryStatus[0] & 0x10) == 0x10) { // Bit 4
//             printk("Battery fully depleted\n");
//         } else {
//             printk("Battery not depleted\n");
//         }

//         if ((BatteryStatus[0] & 0x20) == 0x20) { // Bit 5
//             printk("Battery fully charged when GaugingStatus()[FC]=1\n");
//         } else {
//             printk("Battery not fully charged\n");
//         }

//         if ((BatteryStatus[0] & 0x40) == 0x40) { // Bit 6
//             printk("Battery in Discharge or Relax mode\n");
//         } else {
//             printk("Battery is in Charge mode\n");
//         }

//         if ((BatteryStatus[0] & 0x80) == 0x80) { // Bit 7
//             printk("Gauge Init is complete\n");
//         } else {
//             printk("Init is in progress\n");
//         }

//         if ((BatteryStatus[1] & 0x01) == 0x01) { // Bit 8
//             printk("AverageTimeToEmpty() < RemainingTimeAlarm()\n");
//         } else {
//             printk("AverageTimeToEmpty() >= RemainingTimeAlarm()\n");
//         }

//         if ((BatteryStatus[1] & 0x02) == 0x02) { // Bit 9
//             printk("RemainingCapacity() < RemainingCapacityAlarm()\n");
//         } else {
//             printk("RemainingCapacity() >= RemainingCapacityAlarm()\n");
//         }

//         if ((BatteryStatus[1] & 0x04) == 0x04) { // Bit 10
//             printk("Internal Charge Controller supported\n");
//         } else {
//             printk("Internal Charge Controller not supported\n");
//         }

//         if ((BatteryStatus[1] & 0x08) == 0x08) { // Bit 11
//             printk("Terminate Discharge Alarm Detected\n");
//         } else {
//             printk("Terminate Discharge Alarm not Detected\n");
//         }

//         if ((BatteryStatus[1] & 0x10) == 0x10) { // Bit 12
//             printk("Overtemperature Alarm Detected\n");
//         } else {
//             printk("Overtemperature Alarm not Detected\n");
//         }

//         if ((BatteryStatus[1] & 0x20) == 0x20) { // Bit 13
//             printk("Primary/Secondary Battery supported\n");
//         } else {
//             printk("Primary/Secondary Battery not supported\n");
//         }

//         if ((BatteryStatus[1] & 0x40) == 0x40) { // Bit 14
//             printk("Terminate Charge Alarm Detected\n");
//         } else {
//             printk("Terminate Charge Alarm not Detected\n");
//         }

//         if ((BatteryStatus[1] & 0x80) == 0x80) { // Bit 15
//             printk("Overcharged Alarm Detected\n");
//         } else {
//             printk("Overcharged Alarm not Detected\n");
//         }
// #endif

//     wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads the number of discharge cycles the battery has experienced.
//  * @param bq40z50 address
//  * @param register address (0x17)
//  * @return The number of discharge cycles
//  *
//  * @note: The default value is stored in the data flash value "Cycle Count"
//  */
// uint8_t CycleCount[2] = {0, 0};

// uint8_t* batteryCycleCount(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, CYCLE_COUNT, sizeof(CycleCount));
//     CopyArray(ReceiveBuf, CycleCount, 2);
//     ReceiveBuf[0] = 0;
//     ReceiveBuf[1] = 0;

// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CycleCount[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CycleCount[0]);
// #endif
// #ifdef ENABLE_PRINT
//     hex2dec("CycleCount",CycleCount[1],CycleCount[0],"");
// #endif
// //    vTaskDelay(50);
//     return CycleCount;
// }

// /******************************************************************************
//  * @brief Reads the theoretical pack capacity.
//  * @param bq40z50 address
//  * @param register address (0x18)
//  * @return Theoretical pack capacity (mAh "CAPM=0" or 10mWh "CAPM=1")
//  *
//  * @note: The default value is stored in the data flash value
//  * "Design Capacity mAh" or "Design Capacity mWh"
//  */
// uint8_t DesignCapacity[2] = {0, 0};

// void batteryDesignCapacity(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, DESIGN_CAPACITY, sizeof(DesignCapacity));
//     CopyArray(ReceiveBuf, DesignCapacity, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DesignCapacity[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DesignCapacity[0]);
// #endif
// #ifdef ENABLE_PRINT
//     hex2dec("DesignCapacity",DesignCapacity[1],DesignCapacity[0],"mAh/cWh");
// #endif
//     wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads the theoretical pack voltage
//  * @param bq40z50 address
//  * @param register address (0x19)
//  * @return Theoretical pack voltage (in mV)
//  *
//  * @note: The default value is stored in the data flash value "Design Voltage"
//  */
// uint8_t DesignVoltage[2] = {0, 0};

// void batteryDesignVoltage(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, DESIGN_VOLTAGE, sizeof(DesignVoltage));
//     CopyArray(ReceiveBuf, DesignVoltage, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DesignVoltage[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DesignVoltage[0]);
// #endif
// #ifdef ENABLE_PRINT
//     hex2dec("DesignVoltage",DesignVoltage[1],DesignVoltage[0],"mV");
// #endif
//     wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads the DEVICE_NAME
//  * @param bq40z50 address
//  * @param register address (0x21)
//  * @return DEVICE_NAME
//  *

//  */
// uint8_t DEVICE_Name[4] = {};

// void batteryDEVICE_NAME(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, DEVICE_NAME, sizeof(DEVICE_Name));
//     CopyArray(ReceiveBuf, DEVICE_Name, 4);
// #ifdef UART_transmitData
//     uartTransmitData(CN45_A3_uart, DEVICE_Name, sizeof(DEVICE_Name));
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DEVICE_Name[3]);
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DEVICE_Name[2]);
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DEVICE_Name[1]);
//     //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DEVICE_Name[0]);
// #endif
// #ifdef ENABLE_PRINT
//     hex2dec("DesignVoltage",DesignVoltage[1],DesignVoltage[0],"mV");
// #endif
//     wait_ms(1000);
// }



// /******************************************************************************
//  * @brief Reads the specification info.
//  * @param bq40z50 address
//  * @param register address (0x1A)
//  * @return Info
//  */
// uint8_t SpecificationInfo[2] = {0, 0};

// void batterySpecificationInfo(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, SPECIFICATION, sizeof(SpecificationInfo));
//     CopyArray(ReceiveBuf, SpecificationInfo, 2);
// #ifdef ENABLE_PRINT
//     // To DO
// #endif
//     wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads the fourth cell voltage of a battery pack
//  * @param bq40z50 addr
//  * @param register addr
//  * @return Cell #4 Voltage (in mV)
//  */
// uint8_t Cell4Voltage[2] = {0, 0};

// uint8_t* batteryCell4Voltage(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, CELL_VOLTAGE4, sizeof(Cell4Voltage));
//     wait_ms(1);
//     CopyArray(ReceiveBuf, Cell4Voltage, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, 4);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, Cell4Voltage[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, Cell4Voltage[0]);
// #endif
// #ifdef ENABLE_PRINT
//     hex2dec("Cell4Voltage",Cell4Voltage[1],Cell4Voltage[0],"mV");
// #endif
// //    vTaskDelay(50);
//     ReceiveBuf[0] = 0;
//     ReceiveBuf[1] = 0;


//     return Cell4Voltage;
// }

// /******************************************************************************
//  * @brief Reads the third cell voltage of a battery pack
//  * @param bq40z50 addr
//  * @param register addr
//  * @return Cell #3 Voltage (in mV)
//  */
// uint8_t Cell3Voltage[2] = {0, 0};

// uint8_t* batteryCell3Voltage(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, CELL_VOLTAGE3, sizeof(Cell3Voltage));
//     wait_ms(1);
//     CopyArray(ReceiveBuf, Cell3Voltage, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, 3);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, Cell3Voltage[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, Cell3Voltage[0]);
// #endif
// #ifdef ENABLE_PRINT
//     hex2dec("Cell3Voltage",Cell3Voltage[1],Cell3Voltage[0],"mV");
// #endif
// //    vTaskDelay(50);
//     ReceiveBuf[0] = 0;
//     ReceiveBuf[1] = 0;


//     return Cell3Voltage;
// }

// /******************************************************************************
//  * @brief Reads the second cell voltage of a battery pack
//  * @param bq40z50 addr
//  * @param register addr
//  * @return Cell #2 Voltage (in mV)
//  */
// uint8_t Cell2Voltage[2] = {0, 0};

// uint8_t* batteryCell2Voltage(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, CELL_VOLTAGE2, sizeof(Cell2Voltage));
//     wait_ms(1);
//     CopyArray(ReceiveBuf, Cell2Voltage, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, 2);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, Cell2Voltage[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, Cell2Voltage[0]);
// #endif
// #ifdef ENABLE_PRINT
//     hex2dec("Cell2Voltage",Cell2Voltage[1],Cell2Voltage[0],"mV");
// #endif
// //    vTaskDelay(50);

//     ReceiveBuf[0] = 0;
//     ReceiveBuf[1] = 0;


//     return Cell2Voltage;
// }

// /******************************************************************************
//  * @brief Reads the first cell voltage of a battery pack
//  * @param bq40z50 addr
//  * @param register addr
//  * @return Cell #1 Voltage (in mV)
//  */
// uint8_t Cell1Voltage[2] = {0, 0};

// uint8_t* batteryCell1Voltage(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, CELL_VOLTAGE1, sizeof(Cell1Voltage));
//     wait_ms(1);
//     CopyArray(ReceiveBuf, Cell1Voltage, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, 1);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, Cell1Voltage[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, Cell1Voltage[0]);
// #endif
// #ifdef ENABLE_PRINT
//     hex2dec("Cell1Voltage",Cell1Voltage[1],Cell1Voltage[0],"mV");
// #endif

//     ReceiveBuf[0] = 0;
//     ReceiveBuf[1] = 0;



//     return Cell1Voltage;
// }

// /******************************************************************************
//  * @brief Reads the BTP set threshold for DISCHARGE mode for the next BTP interrupt.
//  * @param bq40z50 address
//  * @param register address (0x4A)
//  * @return BTPDischargeSet
//  */
// uint8_t BTPDischargeSet[2] = {0, 0};

// void batteryBTPDischargeSet(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, BTP_DISCHARGE_SET, sizeof(BTPDischargeSet));
//     CopyArray(ReceiveBuf, BTPDischargeSet, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, BTPDischargeSet[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, BTPDischargeSet[0]);
// #endif
// #ifdef ENABLE_PRINT
//     hex2dec("BTPDischargeSet",BTPDischargeSet[1],BTPDischargeSet[0],"mAh");
// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads the BTP set threshold for CHARGE mode for the next BTP interrupt.
//  * @param bq40z50 address
//  * @param register address (0x4A)
//  * @return BTPchargeSet
//  */
// uint8_t BTPChargeSet[2] = {0, 0};

// void batteryBTPChargeSet(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, BTP_CHARGE_SET, sizeof(BTPChargeSet));
//     CopyArray(ReceiveBuf, BTPChargeSet, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, BTPChargeSet[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, BTPChargeSet[0]);
// #endif
// #ifdef ENABLE_PRINT
//     hex2dec("BTPChargeSet",BTPChargeSet[1],BTPChargeSet[0],"mAh");
// #endif
// //    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads percentage of Design Capacity and Design Capacity cWh.
//  * @param bq40z50 address
//  * @param register address (0x4F)
//  * @return STATE_OF_HEALTH
//  */
// uint8_t State_of_heatlh[2] = {0, 0};

// void batterySTATE_OF_HEALTH(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, STATE_OF_HEALTH, sizeof(State_of_heatlh));
//     CopyArray(ReceiveBuf, State_of_heatlh, 2);
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, State_of_heatlh[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, State_of_heatlh[0]);
// #endif
// #ifdef ENABLE_PRINT
//     hex2dec("BTPChargeSet",State_of_heatlh[1],State_of_heatlh[0],"%");;
// #endif
// //    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads batterySAFETY_ALERT (Manufacturer Access)
//  * @param bq40z50 addr
//  * @param register addr (0x50)
//  * @return SAFETY_ALERT
//  */
// uint8_t SAFETY_ALERT_Data[4] = {};

// void batterySAFETY_ALERT(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, SAFETY_ALERT, sizeof(SAFETY_ALERT_Data));
//     CopyArray(ReceiveBuf, SAFETY_ALERT_Data, 4);
// #ifdef UART_transmitData
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SAFETY_ALERT_Data[3]);
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SAFETY_ALERT_Data[2]);
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SAFETY_ALERT_Data[1]);
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SAFETY_ALERT_Data[0]);
//     //    // Cell Undervoltage
//     // if (SAFETY_ALERT_Data[0] & (1 << 0))
//     //     printk("Cell Undervoltage Detected\n");
//     // else
//         // printk("Cell Undervoltage Not Detected\n");
// #endif

// #ifdef ENABLE_PRINT
//     // Overcurrent in Discharge
//     if (SAFETY_ALERT_Data[3] & (1 << 5))
//         printk("Overcurrent in Discharge Detected\n");
//     else
//         printk("Overcurrent in Discharge Not Detected\n");

//     // Cell Overvoltage Latch
//     if (SAFETY_ALERT_Data[3] & (1 << 4))
//         printk("Cell Overvoltage Latch Detected\n");
//     else
//         printk("Cell Overvoltage Latch Not Detected\n");

//     // Undertemperature During Discharge
//     if (SAFETY_ALERT_Data[3] & (1 << 3))
//         printk("Undertemperature During Discharge Detected\n");
//     else
//         printk("Undertemperature During Discharge Not Detected\n");

//     // Undertemperature During Charge
//     if (SAFETY_ALERT_Data[3] & (1 << 2))
//         printk("Undertemperature During Charge Detected\n");
//     else
//         printk("Undertemperature During Charge Not Detected\n");

//     // Over-Precharge Current
//     if (SAFETY_ALERT_Data[3] & (1 << 1))
//         printk("Over-Precharge Current Detected\n");
//     else
//         printk("Over-Precharge Current Not Detected\n");

//     // Overcharging Voltage
//     if (SAFETY_ALERT_Data[3] & (1 << 0))
//         printk("Overcharging Voltage Detected\n");
//     else
//         printk("Overcharging Voltage Not Detected\n");

//     // Overcharging Current
//     if (SAFETY_ALERT_Data[2] & (1 << 7))
//         printk("Overcharging Current Detected\n");
//     else
//         printk("Overcharging Current Not Detected\n");

//     // Overcharge
//     if (SAFETY_ALERT_Data[2] & (1 << 6))
//         printk("Overcharge Detected\n");
//     else
//         printk("Overcharge Not Detected\n");

//     // Charge Timeout Suspend
//     if (SAFETY_ALERT_Data[2] & (1 << 5))
//         printk("Charge Timeout Suspend Detected\n");
//     else
//         printk("Charge Timeout Suspend Not Detected\n");

//     // Charge Timeout
//     if (SAFETY_ALERT_Data[2] & (1 << 4))
//         printk("Charge Timeout Detected\n");
//     else
//         printk("Charge Timeout Not Detected\n");

//     // Precharge Timeout Suspend
//     if (SAFETY_ALERT_Data[2] & (1 << 3))
//         printk("Precharge Timeout Suspend Detected\n");
//     else
//         printk("Precharge Timeout Suspend Not Detected\n");

//     // Precharge Timeout
//     if (SAFETY_ALERT_Data[2] & (1 << 2))
//         printk("Precharge Timeout Detected\n");
//     else
//         printk("Precharge Timeout Not Detected\n");

//     // Overtemperature FET
//     if (SAFETY_ALERT_Data[2] & (1 << 0))
//         printk("Overtemperature FET Detected\n");
//     else
//         printk("Overtemperature FET Not Detected\n");

//     // Cell Undervoltage Compensated
//     if (SAFETY_ALERT_Data[1] & (1 << 6))
//         printk("Cell Undervoltage Compensated Detected\n");
//     else
//         printk("Cell Undervoltage Compensated Not Detected\n");

//     // Overtemperature During Discharge
//     if (SAFETY_ALERT_Data[1] & (1 << 5))
//         printk("Overtemperature During Discharge Detected\n");
//     else
//         printk("Overtemperature During Discharge Not Detected\n");

//     // Overtemperature During Charge
//     if (SAFETY_ALERT_Data[1] & (1 << 4))
//         printk("Overtemperature During Charge Detected\n");
//     else
//         printk("Overtemperature During Charge Not Detected\n");

//     // Short-Circuit During Discharge Latch
//     if (SAFETY_ALERT_Data[1] & (1 << 3))
//         printk("Short-Circuit During Discharge Latch Detected\n");
//     else
//         printk("Short-Circuit During Discharge Latch Not Detected\n");

//     // Short-Circuit During Charge Latch
//     if (SAFETY_ALERT_Data[1] & (1 << 1))
//         printk("Short-Circuit During Charge Latch Detected\n");
//     else
//         printk("Short-Circuit During Charge Latch Not Detected\n");

//     // Overload During Discharge Latch
//     if (SAFETY_ALERT_Data[1] & (1 << 0))
//         printk("Overload During Discharge Latch Detected\n");
//     else
//         printk("Overload During Discharge Latch Not Detected\n");

//     // Overcurrent During Discharge 2
//     if (SAFETY_ALERT_Data[0] & (1 << 7))
//         printk("Overcurrent During Discharge 2 Detected\n");
//     else
//         printk("Overcurrent During Discharge 2 Not Detected\n");

//     // Overcurrent During Discharge 1
//     if (SAFETY_ALERT_Data[0] & (1 << 6))
//         printk("Overcurrent During Discharge 1 Detected\n");
//     else
//         printk("Overcurrent During Discharge 1 Not Detected\n");

//     // Overcurrent During Charge 2
//     if (SAFETY_ALERT_Data[0] & (1 << 5))
//         printk("Overcurrent During Charge 2 Detected\n");
//     else
//         printk("Overcurrent During Charge 2 Not Detected\n");

//     // Overcurrent During Charge 1
//     if (SAFETY_ALERT_Data[0] & (1 << 4))
//         printk("Overcurrent During Charge 1 Detected\n");
//     else
//         printk("Overcurrent During Charge 1 Not Detected\n");

//     // Cell Overvoltage
//     if (SAFETY_ALERT_Data[0] & (1 << 1))
//         printk("Cell Overvoltage Detected\n");
//     else
//         printk("Cell Overvoltage Not Detected\n");

//     // Cell Undervoltage
//     if (SAFETY_ALERT_Data[0] & (1 << 0))
//         printk("Cell Undervoltage Detected\n");
//     else
//         printk("Cell Undervoltage Not Detected\n");


// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads batterySAFETY_STATUS (Manufacturer Access)
//  * @param bq40z50 addr
//  * @param register addr (0x51)
//  * @return SAFETY_STATUS
//  */
// uint8_t SAFETY_STATUS_Data[4] = {};

// void batterySAFETY_STATUS(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, SAFETY_STATUS, sizeof(SAFETY_STATUS_Data));
//     CopyArray(ReceiveBuf, SAFETY_STATUS_Data, 4);
// #ifdef UART_transmitData
// //   EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SAFETY_STATUS_Data[4]);
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SAFETY_STATUS_Data[3]);
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SAFETY_STATUS_Data[2]);
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SAFETY_STATUS_Data[1]);
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SAFETY_STATUS_Data[0]);
// #endif

// #ifdef ENABLE_PRINT
//     // Overcurrent in Discharge
//     if (SAFETY_STATUS_Data[3] & (1 << 5))
//         printk("Overcurrent in Discharge Detected\n");
//     else
//         printk("Overcurrent in Discharge Not Detected\n");

//     // Cell Overvoltage Latch
//     if (SAFETY_STATUS_Data[3] & (1 << 4))
//         printk("Cell Overvoltage Latch Detected\n");
//     else
//         printk("Cell Overvoltage Latch Not Detected\n");

//     // Undertemperature During Discharge
//     if (SAFETY_STATUS_Data[3] & (1 << 3))
//         printk("Undertemperature During Discharge Detected\n");
//     else
//         printk("Undertemperature During Discharge Not Detected\n");

//     // Undertemperature During Charge
//     if (SAFETY_STATUS_Data[3] & (1 << 2))
//         printk("Undertemperature During Charge Detected\n");
//     else
//         printk("Undertemperature During Charge Not Detected\n");

//     // Over-Precharge Current
//     if (SAFETY_STATUS_Data[3] & (1 << 1))
//         printk("Over-Precharge Current Detected\n");
//     else
//         printk("Over-Precharge Current Not Detected\n");

//     // Overcharging Voltage
//     if (SAFETY_STATUS_Data[3] & (1 << 0))
//         printk("Overcharging Voltage Detected\n");
//     else
//         printk("Overcharging Voltage Not Detected\n");

//     // Overcharging Current
//     if (SAFETY_STATUS_Data[2] & (1 << 7))
//         printk("Overcharging Current Detected\n");
//     else
//         printk("Overcharging Current Not Detected\n");

//     // Overcharge
//     if (SAFETY_STATUS_Data[2] & (1 << 6))
//         printk("Overcharge Detected\n");
//     else
//         printk("Overcharge Not Detected\n");

//     // Charge Timeout Suspend
//     if (SAFETY_STATUS_Data[2] & (1 << 5))
//         printk("Charge Timeout Suspend Detected\n");
//     else
//         printk("Charge Timeout Suspend Not Detected\n");

//     // Charge Timeout
//     if (SAFETY_STATUS_Data[2] & (1 << 4))
//         printk("Charge Timeout Detected\n");
//     else
//         printk("Charge Timeout Not Detected\n");

//     // Precharge Timeout Suspend
//     if (SAFETY_STATUS_Data[2] & (1 << 3))
//         printk("Precharge Timeout Suspend Detected\n");
//     else
//         printk("Precharge Timeout Suspend Not Detected\n");

//     // Precharge Timeout
//     if (SAFETY_STATUS_Data[2] & (1 << 2))
//         printk("Precharge Timeout Detected\n");
//     else
//         printk("Precharge Timeout Not Detected\n");

//     // Overtemperature FET
//     if (SAFETY_STATUS_Data[2] & (1 << 0))
//         printk("Overtemperature FET Detected\n");
//     else
//         printk("Overtemperature FET Not Detected\n");

//     // Cell Undervoltage Compensated
//     if (SAFETY_STATUS_Data[1] & (1 << 6))
//         printk("Cell Undervoltage Compensated Detected\n");
//     else
//         printk("Cell Undervoltage Compensated Not Detected\n");

//     // Overtemperature During Discharge
//     if (SAFETY_STATUS_Data[1] & (1 << 5))
//         printk("Overtemperature During Discharge Detected\n");
//     else
//         printk("Overtemperature During Discharge Not Detected\n");

//     // Overtemperature During Charge
//     if (SAFETY_STATUS_Data[1] & (1 << 4))
//         printk("Overtemperature During Charge Detected\n");
//     else
//         printk("Overtemperature During Charge Not Detected\n");

//     // Short-Circuit During Discharge Latch
//     if (SAFETY_STATUS_Data[1] & (1 << 3))
//         printk("Short-Circuit During Discharge Latch Detected\n");
//     else
//         printk("Short-Circuit During Discharge Latch Not Detected\n");

//     // Short-Circuit During Charge Latch
//     if (SAFETY_STATUS_Data[1] & (1 << 1))
//         printk("Short-Circuit During Charge Latch Detected\n");
//     else
//         printk("Short-Circuit During Charge Latch Not Detected\n");

//     // Overload During Discharge Latch
//     if (SAFETY_STATUS_Data[1] & (1 << 0))
//         printk("Overload During Discharge Latch Detected\n");
//     else
//         printk("Overload During Discharge Latch Not Detected\n");

//     // Overcurrent During Discharge 2
//     if (SAFETY_STATUS_Data[0] & (1 << 7))
//         printk("Overcurrent During Discharge 2 Detected\n");
//     else
//         printk("Overcurrent During Discharge 2 Not Detected\n");

//     // Overcurrent During Discharge 1
//     if (SAFETY_STATUS_Data[0] & (1 << 6))
//         printk("Overcurrent During Discharge 1 Detected\n");
//     else
//         printk("Overcurrent During Discharge 1 Not Detected\n");

//     // Overcurrent During Charge 2
//     if (SAFETY_STATUS_Data[0] & (1 << 5))
//         printk("Overcurrent During Charge 2 Detected\n");
//     else
//         printk("Overcurrent During Charge 2 Not Detected\n");

//     // Overcurrent During Charge 1
//     if (SAFETY_STATUS_Data[0] & (1 << 4))
//         printk("Overcurrent During Charge 1 Detected\n");
//     else
//         printk("Overcurrent During Charge 1 Not Detected\n");

//     // Cell Overvoltage
//     if (SAFETY_STATUS_Data[0] & (1 << 1))
//         printk("Cell Overvoltage Detected\n");
//     else
//         printk("Cell Overvoltage Not Detected\n");

//     // Cell Undervoltage
//     if (SAFETY_STATUS_Data[0] & (1 << 0))
//         printk("Cell Undervoltage Detected\n");
//     else
//         printk("Cell Undervoltage Not Detected\n");
// #endif
//     // wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads batteryPFAlert (Manufacturer Access)
//  * @param bq40z50 addr
//  * @param register addr (0x52)
//  * @return PFAlert
//  */
// uint8_t PFAlert_Data[4] = {};

// void batteryPFAlert(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus,BQ40Z50_ADDRESS, PF_ALERT, sizeof(PFAlert_Data));
//     CopyArray(ReceiveBuf, PFAlert_Data, 4);
// #ifdef UART_transmitData
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, PFAlert_Data[3]);
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, PFAlert_Data[2]);
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, PFAlert_Data[1]);
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, PFAlert_Data[0]);
// #endif

// #ifdef ENABLE_PRINT
//     // Open ThermistorVTS4 Failure
//     if (PFAlert_Data[3] & (1 << 7))
//         printk("Open Thermistor VTS4 Failure Detected\n");
//     else
//         printk("Open Thermistor VTS4 Failure Not Detected\n");

//     // Open ThermistorVTS3 Failure
//     if (PFAlert_Data[3] & (1 << 6))
//         printk("Open Thermistor VTS3 Failure Detected\n");
//     else
//         printk("Open Thermistor VTS3 Failure Not Detected\n");

//     // Open ThermistorVTS2 Failure
//     if (PFAlert_Data[3] & (1 << 5))
//         printk("Open Thermistor VTS2 Failure Detected\n");
//     else
//         printk("Open Thermistor VTS2 Failure Not Detected\n");

//     // Open ThermistorVTS1 Failure
//     if (PFAlert_Data[3] & (1 << 4))
//         printk("Open Thermistor VTS1 Failure Detected\n");
//     else
//         printk("Open Thermistor VTS1 Failure Not Detected\n");

//     // Second Level Protector Failure
//     if (PFAlert_Data[3] & (1 << 2))
//         printk("Second Level Protector Failure Detected\n");
//     else
//         printk("Second Level Protector Failure Not Detected\n");

//     // AFE Communication Failure
//     if (PFAlert_Data[3] & (1 << 1))
//         printk("AFE Communication Failure Detected\n");
//     else
//         printk("AFE Communication Failure Not Detected\n");

//     // AFE Register Failure
//     if (PFAlert_Data[3] & (1 << 0))
//         printk("AFE Register Failure Detected\n");
//     else
//         printk("AFE Register Failure Not Detected\n");

//     // Chemical Fuse Failure
//     if (PFAlert_Data[2] & (1 << 7))
//         printk("Chemical Fuse Failure Detected\n");
//     else
//         printk("Chemical Fuse Failure Not Detected\n");

//     // Overcurrent in Discharge
//     if (PFAlert_Data[2] & (1 << 6))
//         printk("Overcurrent in Discharge Detected\n");
//     else
//         printk("Overcurrent in Discharge Not Detected\n");

//     // Discharge FET Failure
//     if (PFAlert_Data[2] & (1 << 5))
//         printk("Discharge FET Failure Detected\n");
//     else
//         printk("Discharge FET Failure Not Detected\n");

//     // Charge FET Failure
//     if (PFAlert_Data[2] & (1 << 4))
//         printk("Charge FET Failure Detected\n");
//     else
//         printk("Charge FET Failure Not Detected\n");

//     // Short Circuit in Discharge
//     if (PFAlert_Data[2] & (1 << 3))
//         printk("Short Circuit in Discharge Detected\n");
//     else
//         printk("Short Circuit in Discharge Not Detected\n");

//     // Short Circuit in Charge
//     if (PFAlert_Data[2] & (1 << 2))
//         printk("Short Circuit in Charge Detected\n");
//     else
//         printk("Short Circuit in Charge Not Detected\n");

//     // Overload in Discharge
//     if (PFAlert_Data[2] & (1 << 1))
//         printk("Overload in Discharge Detected\n");
//     else
//         printk("Overload in Discharge Not Detected\n");

//     // Voltage Imbalance While Pack Is Active Failure
//     if (PFAlert_Data[2] & (1 << 0))
//         printk("Voltage Imbalance While Pack Is Active Failure Detected\n");
//     else
//         printk("Voltage Imbalance While Pack Is Active Failure Not Detected\n");

//     // Voltage Imbalance While Pack Is At Rest Failure
//     if (PFAlert_Data[1] & (1 << 7))
//         printk("Voltage Imbalance While Pack Is At Rest Failure Detected\n");
//     else
//         printk("Voltage Imbalance While Pack Is At Rest Failure Not Detected\n");

//     // Capacity Degradation Failure
//     if (PFAlert_Data[1] & (1 << 6))
//         printk("Capacity Degradation Failure Detected\n");
//     else
//         printk("Capacity Degradation Failure Not Detected\n");

//     // Impedance Failure
//     if (PFAlert_Data[1] & (1 << 5))
//         printk("Impedance Failure Detected\n");
//     else
//         printk("Impedance Failure Not Detected\n");

//     // Cell Balancing Failure
//     if (PFAlert_Data[1] & (1 << 4))
//         printk("Cell Balancing Failure Detected\n");
//     else
//         printk("Cell Balancing Failure Not Detected\n");

//     // QMax Imbalance Failure
//     if (PFAlert_Data[1] & (1 << 3))
//         printk("QMax Imbalance Failure Detected\n");
//     else
//         printk("QMax Imbalance Failure Not Detected\n");

//     // Safety Overtemperature FET Failure
//     if (PFAlert_Data[1] & (1 << 2))
//         printk("Safety Overtemperature FET Failure Detected\n");
//     else
//         printk("Safety Overtemperature FET Failure Not Detected\n");

//     // Cell Overvoltage Latch
//     if (PFAlert_Data[1] & (1 << 1))
//         printk("Cell Overvoltage Latch Detected\n");
//     else
//         printk("Cell Overvoltage Latch Not Detected\n");

//     // Safety Overtemperature Cell Failure
//     if (PFAlert_Data[1] & (1 << 0))
//         printk("Safety Overtemperature Cell Failure Detected\n");
//     else
//         printk("Safety Overtemperature Cell Failure Not Detected\n");

//     // Safety Overcurrent in Discharge
//     if (PFAlert_Data[0] & (1 << 7))
//         printk("Safety Overcurrent in Discharge Detected\n");
//     else
//         printk("Safety Overcurrent in Discharge Not Detected\n");

//     // Safety Overcurrent in Charge
//     if (PFAlert_Data[0] & (1 << 6))
//         printk("Safety Overcurrent in Charge Detected\n");
//     else
//         printk("Safety Overcurrent in Charge Not Detected\n");

//     // Safety Cell Overvoltage Failure
//     if (PFAlert_Data[0] & (1 << 1))
//         printk("Safety Cell Overvoltage Failure Detected\n");
//     else
//         printk("Safety Cell Overvoltage Failure Not Detected\n");

//     // Safety Cell Undervoltage Failure
//     if (PFAlert_Data[0] & (1 << 0))
//         printk("Safety Cell Undervoltage Failure Detected\n");
//     else
//         printk("Safety Cell Undervoltage Failure Not Detected\n");


// #endif
// //    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads batteryPFStatus (Manufacturer Access)
//  * @param bq40z50 addr
//  * @param register addr (0x53)
//  * @return PFStatus
//  */
// uint8_t PFStatus_Data[4] = {};

// void batteryPFStatus(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, PF_STATUS, sizeof(PFStatus_Data));
//     CopyArray(ReceiveBuf, PFStatus_Data, 4);
// #ifdef UART_transmitData
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, PFStatus_Data[3]);
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, PFStatus_Data[2]);
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, PFStatus_Data[1]);
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, PFStatus_Data[0]);
// #endif

// #ifdef ENABLE_PRINT
//     // Open Thermistorï¿½VTS4 Failure
//     if (PFStatus_Data[3] & (1 << 7))
//         printk("Open Thermistorï¿½VTS4 Failure Detected\n");
//     else
//         printk("Open Thermistorï¿½VTS4 Failure Not Detected\n");

//     // Open Thermistorï¿½VTS3 Failure
//     if (PFStatus_Data[3] & (1 << 6))
//         printk("Open Thermistorï¿½VTS3 Failure Detected\n");
//     else
//         printk("Open Thermistorï¿½VTS3 Failure Not Detected\n");

//     // Open Thermistorï¿½VTS2 Failure
//     if (PFStatus_Data[3] & (1 << 5))
//         printk("Open Thermistorï¿½VTS2 Failure Detected\n");
//     else
//         printk("Open Thermistorï¿½VTS2 Failure Not Detected\n");

//     // Open Thermistorï¿½VTS1 Failure
//     if (PFStatus_Data[3] & (1 << 4))
//         printk("Open Thermistorï¿½VTS1 Failure Detected\n");
//     else
//         printk("Open Thermistorï¿½VTS1 Failure Not Detected\n");

//     // Data Flash Wearout Failure
//     if (PFStatus_Data[3] & (1 << 2))
//         printk("Data Flash Wearout Failure Detected\n");
//     else
//         printk("Data Flash Wearout Failure Not Detected\n");

//     // Instruction Flash Checksum Failure
//     if (PFStatus_Data[3] & (1 << 0))
//         printk("Instruction Flash Checksum Failure Detected\n");
//     else
//         printk("Instruction Flash Checksum Failure Not Detected\n");

//     // PTC Failure
//     if (PFStatus_Data[2] & (1 << 7))
//         printk("PTC Failure Detected\n");
//     else
//         printk("PTC Failure Not Detected\n");

//     // Second Level Protector Failure
//     if (PFStatus_Data[2] & (1 << 6))
//         printk("Second Level Protector Failure Detected\n");
//     else
//         printk("Second Level Protector Failure Not Detected\n");

//     // AFE Communication Failure
//     if (PFStatus_Data[2] & (1 << 5))
//         printk("AFE Communication Failure Detected\n");
//     else
//         printk("AFE Communication Failure Not Detected\n");

//     // AFE Register Failure
//     if (PFStatus_Data[2] & (1 << 4))
//         printk("AFE Register Failure Detected\n");
//     else
//         printk("AFE Register Failure Not Detected\n");

//     // Chemical Fuse Failure
//     if (PFStatus_Data[2] & (1 << 3))
//         printk("Chemical Fuse Failure Detected\n");
//     else
//         printk("Chemical Fuse Failure Not Detected\n");

//     // Overcurrent in Discharge
//     if (PFStatus_Data[2] & (1 << 2))
//         printk("Overcurrent in Discharge Detected\n");
//     else
//         printk("Overcurrent in Discharge Not Detected\n");

//     // Discharge FET Failure
//     if (PFStatus_Data[2] & (1 << 1))
//         printk("Discharge FET Failure Detected\n");
//     else
//         printk("Discharge FET Failure Not Detected\n");

//     // Charge FET Failure
//     if (PFStatus_Data[2] & (1 << 0))
//         printk("Charge FET Failure Detected\n");
//     else
//         printk("Charge FET Failure Not Detected\n");

//     // Short Circuit in Discharge
//     if (PFStatus_Data[1] & (1 << 7))
//         printk("Short Circuit in Discharge Detected\n");
//     else
//         printk("Short Circuit in Discharge Not Detected\n");

//     // Short Circuit in Charge
//     if (PFStatus_Data[1] & (1 << 6))
//         printk("Short Circuit in Charge Detected\n");
//     else
//         printk("Short Circuit in Charge Not Detected\n");

//     // Overload in Discharge
//     if (PFStatus_Data[1] & (1 << 5))
//         printk("Overload in Discharge Detected\n");
//     else
//         printk("Overload in Discharge Not Detected\n");

//     // Voltage Imbalance While Pack Is Active Failure
//     if (PFStatus_Data[1] & (1 << 4))
//         printk("Voltage Imbalance While Pack Is Active Failure Detected\n");
//     else
//         printk("Voltage Imbalance While Pack Is Active Failure Not Detected\n");

//     // Voltage Imbalance While Pack At Rest Failure
//     if (PFStatus_Data[1] & (1 << 3))
//         printk("Voltage Imbalance While Pack At Rest Failure Detected\n");
//     else
//         printk("Voltage Imbalance While Pack At Rest Failure Not Detected\n");

//     // Capacity Degradation Failure
//     if (PFStatus_Data[1] & (1 << 2))
//         printk("Capacity Degradation Failure Detected\n");
//     else
//         printk("Capacity Degradation Failure Not Detected\n");

//     // Impedance Failure
//     if (PFStatus_Data[1] & (1 << 1))
//         printk("Impedance Failure Detected\n");
//     else
//         printk("Impedance Failure Not Detected\n");

//     // Cell Balancing Failure
//     if (PFStatus_Data[1] & (1 << 0))
//         printk("Cell Balancing Failure Detected\n");
//     else
//         printk("Cell Balancing Failure Not Detected\n");

//     // QMax Imbalance Failure
//     if (PFStatus_Data[0] & (1 << 7))
//         printk("QMax Imbalance Failure Detected\n");
//     else
//         printk("QMax Imbalance Failure Not Detected\n");

//     // Safety Overtemperature FET Failure
//     if (PFStatus_Data[0] & (1 << 6))
//         printk("Safety Overtemperature FET Failure Detected\n");
//     else
//         printk("Safety Overtemperature FET Failure Not Detected\n");

//     // Cell Overvoltage Latch
//     if (PFStatus_Data[0] & (1 << 5))
//         printk("Cell Overvoltage Latch Detected\n");
//     else
//         printk("Cell Overvoltage Latch Not Detected\n");

//     // Safety Overtemperature Cell Failure
//     if (PFStatus_Data[0] & (1 << 4))
//         printk("Safety Overtemperature Cell Failure Detected\n");
//     else
//         printk("Safety Overtemperature Cell Failure Not Detected\n");

//     // Safety Overcurrent in Discharge
//     if (PFStatus_Data[0] & (1 << 3))
//         printk("Safety Overcurrent in Discharge Detected\n");
//     else
//         printk("Safety Overcurrent in Discharge Not Detected\n");

//     // Safety Overcurrent in Charge
//     if (PFStatus_Data[0] & (1 << 2))
//         printk("Safety Overcurrent in Charge Detected\n");
//     else
//         printk("Safety Overcurrent in Charge Not Detected\n");

//     // Safety Cell Overvoltage Failure
//     if (PFStatus_Data[0] & (1 << 1))
//         printk("Safety Cell Overvoltage Failure Detected\n");
//     else
//         printk("Safety Cell Overvoltage Failure Not Detected\n");

//     // Safety Cell Undervoltage Failure
//     if (PFStatus_Data[0] & (1 << 0))
//         printk("Safety Cell Undervoltage Failure Detected\n");
//     else
//         printk("Safety Cell Undervoltage Failure Not Detected\n");
// #endif
//    wait_ms(1000);
// }


// /******************************************************************************
//  * @brief Reads OPERATION_STATUS (Manufacturer Access)
//  * @param bq40z50 addr
//  * @param register addr (0x54)
//  * @return OPERATION_STATUS_Data
//  */
// uint8_t OPERATION_STATUS_Data[4] = {};

// void batteryOPERATION_STATUS(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, OPERATION_STATUS, sizeof(OPERATION_STATUS_Data));
//     CopyArray(ReceiveBuf, OPERATION_STATUS_Data, 4);
// #ifdef UART_transmitData
// //    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, OPERATION_STATUS_Data[4]);
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, OPERATION_STATUS_Data[3]);
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, OPERATION_STATUS_Data[2]);
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, OPERATION_STATUS_Data[1]);
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, OPERATION_STATUS_Data[0]);
// #endif

// #ifdef ENABLE_PRINT
//     // Emergency FET Shutdown
//     if (OPERATION_STATUS_Data[3] & (1 << 5))
//         printk("Emergency FET Shutdown: Active\n");
//     else
//         printk("Emergency FET Shutdown: Inactive\n");

//     // Cell balancing status
//     if (OPERATION_STATUS_Data[3] & (1 << 4))
//         printk("Cell Balancing Status: Active\n");
//     else
//         printk("Cell Balancing Status: Inactive\n");

//     // CC Measurement in SLEEP mode
//     if (OPERATION_STATUS_Data[3] & (1 << 3))
//         printk("CC Measurement in SLEEP mode: Active\n");
//     else
//         printk("CC Measurement in SLEEP mode: Inactive\n");

//     // ADC Measurement in SLEEP mode
//     if (OPERATION_STATUS_Data[3] & (1 << 2))
//         printk("ADC Measurement in SLEEP mode: Active\n");
//     else
//         printk("ADC Measurement in SLEEP mode: Inactive\n");

//     // Auto CC calibration when the bus is low
//     if (OPERATION_STATUS_Data[3] & (1 << 1))
//         printk("Auto CC calibration when the bus is low: Active\n");
//     else
//         printk("Auto CC calibration when the bus is low: Inactive\n");

//     // Initialization after full reset
//     if (OPERATION_STATUS_Data[3] & (1 << 0))
//         printk("Initialization after full reset: Active\n");
//     else
//         printk("Initialization after full reset: Inactive\n");

//     // SLEEP mode triggered via command
//     if (OPERATION_STATUS_Data[2] & (1 << 7))
//         printk("SLEEP mode triggered via command: Active\n");
//     else
//         printk("SLEEP mode triggered via command: Inactive\n");

//     // 400-kHz SMBus mode
//     if (OPERATION_STATUS_Data[2] & (1 << 6))
//         printk("400-kHz SMBus mode: Active\n");
//     else
//         printk("400-kHz SMBus mode: Inactive\n");

//     // Calibration Output (raw CC offset data)
//     if (OPERATION_STATUS_Data[2] & (1 << 5))
//         printk("Calibration Output (raw CC offset data): Active\n");
//     else
//         printk("Calibration Output (raw CC offset data): Inactive\n");

//     // Calibration Output (raw ADC and CC data)
//     if (OPERATION_STATUS_Data[2] & (1 << 4))
//         printk("Calibration Output (raw ADC and CC data): Active\n");
//     else
//         printk("Calibration Output (raw ADC and CC data): Inactive\n");

//     // Auto CC Offset Calibration by MAC AutoCCOffset()
//     if (OPERATION_STATUS_Data[2] & (1 << 3))
//         printk("Auto CC Offset Calibration by MAC AutoCCOffset(): Active\n");
//     else
//         printk("Auto CC Offset Calibration by MAC AutoCCOffset(): Inactive\n");

//     // Authentication in progress
//     if (OPERATION_STATUS_Data[2] & (1 << 2))
//         printk("Authentication in progress: Active\n");
//     else
//         printk("Authentication in progress: Inactive\n");

//     // LED Display
//     if (OPERATION_STATUS_Data[2] & (1 << 1))
//         printk("LED Display: On\n");
//     else
//         printk("LED Display: Off\n");

//     // Shutdown triggered via command
//     if (OPERATION_STATUS_Data[2] & (1 << 0))
//         printk("Shutdown triggered via command: Active\n");
//     else
//         printk("Shutdown triggered via command: Inactive\n");

//     // SLEEP mode conditions met
//     if (OPERATION_STATUS_Data[1] & (1 << 7))
//         printk("SLEEP mode conditions met: Active\n");
//     else
//         printk("SLEEP mode conditions met: Inactive\n");

//     // Charging disabled
//     if (OPERATION_STATUS_Data[1] & (1 << 6))
//         printk("Charging disabled: Active\n");
//     else
//         printk("Charging disabled: Inactive\n");

//     // Discharging disabled
//     if (OPERATION_STATUS_Data[1] & (1 << 5))
//         printk("Discharging disabled: Active\n");
//     else
//         printk("Discharging disabled: Inactive\n");

//     // PERMANENT FAILURE mode status
//     if (OPERATION_STATUS_Data[1] & (1 << 4))
//         printk("PERMANENT FAILURE mode status: Active\n");
//     else
//         printk("PERMANENT FAILURE mode status: Inactive\n");

//     // SAFETY status
//     if (OPERATION_STATUS_Data[1] & (1 << 3))
//         printk("SAFETY status: Active\n");
//     else
//         printk("SAFETY status: Inactive\n");

//     // Shutdown triggered via low pack voltage
//     if (OPERATION_STATUS_Data[1] & (1 << 2))
//         printk("Shutdown triggered via low pack voltage: Active\n");
//     else
//         printk("Shutdown triggered via low pack voltage: Inactive\n");

//     // SECURITY mode
//     uint8_t secMode = (OPERATION_STATUS_Data[1] >> 0) & 0x03;
//     switch (secMode) {
//         case 0:
//             printk("SECURITY mode: Reserved\n");
//             break;
//         case 1:
//             printk("SECURITY mode: Full Access\n");
//             break;
//         case 2:
//             printk("SECURITY mode: Unsealed\n");
//             break;
//         case 3:
//             printk("SECURITY mode: Sealed\n");
//             break;
//         default:
//             printk("SECURITY mode: Unknown\n");
//             break;
//     }

//     // Battery Trip Point Interrupt
//     if (OPERATION_STATUS_Data[0] & (1 << 7))
//         printk("Battery Trip Point Interrupt: Active\n");
//     else
//         printk("Battery Trip Point Interrupt: Inactive\n");

//     // Fuse status
//     if (OPERATION_STATUS_Data[0] & (1 << 5))
//         printk("Fuse status: Active\n");
//     else
//         printk("Fuse status: Inactive\n");

//     // Precharge FET status
//     if (OPERATION_STATUS_Data[0] & (1 << 3))
//         printk("Precharge FET status: Active\n");
//     else
//         printk("Precharge FET status: Inactive\n");

//     // CHG FET status
//     if (OPERATION_STATUS_Data[0] & (1 << 2))
//         printk("CHG FET status: Active\n");
//     else
//         printk("CHG FET status: Inactive\n");

//     // DSG FET status
//     if (OPERATION_STATUS_Data[0] & (1 << 1))
//         printk("DSG FET status: Active\n");
//     else
//         printk("DSG FET status: Inactive\n");

//     // System present low
//     if (OPERATION_STATUS_Data[0] & (1 << 0))
//         printk("System present low: Active\n");
//     else
//         printk("System present low: Inactive\n");
// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads ChargingStatus (Manufacturer Access)
//  * @param bq40z50 addr
//  * @param register addr (0x55)
//  * @return ChargingStatus
//  */
// uint8_t ChargingStatus_Data[3] = {};

// void batteryChargingStatus(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, CHARGING_STATUS, sizeof(ChargingStatus_Data));
//     CopyArray(ReceiveBuf, ChargingStatus_Data, 3);
// #ifdef UART_transmitData
// //    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, ChargingStatus_Data[3]);
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, ChargingStatus_Data[2]);//Bit 23~8(ChargingStatus)
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, ChargingStatus_Data[1]);//Bit 7~0(Temp Range)
// //    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, ChargingStatus_Data[0]);
// #endif

// #ifdef ENABLE_PRINT
//     // Charging Status Flags
//     // Near Charge Termination
//     if (ChargingStatus_Data[2] & (1 << 3))
//         printk("Near Charge Termination: Active\n");
//     else
//         printk("Near Charge Termination: Inactive\n");

//     // Charging Loss Compensation
//     if (ChargingStatus_Data[2] & (1 << 2))
//         printk("Charging Loss Compensation: Active\n");
//     else
//         printk("Charging Loss Compensation: Inactive\n");

//     // Charging Voltage Rate of Change
//     if (ChargingStatus_Data[2] & (1 << 1))
//         printk("Charging Voltage Rate of Change: Active\n");
//     else
//         printk("Charging Voltage Rate of Change: Inactive\n");

//     // Charging Current Rate of Change
//     if (ChargingStatus_Data[2] & (1 << 0))
//         printk("Charging Current Rate of Change: Active\n");
//     else
//         printk("Charging Current Rate of Change: Inactive\n");

//     // Charge Termination
//     if (ChargingStatus_Data[1] & (1 << 7))
//         printk("Charge Termination: Active\n");
//     else
//         printk("Charge Termination: Inactive\n");

//     // Maintenance Charge
//     if (ChargingStatus_Data[1] & (1 << 6))
//         printk("Maintenance Charge: Active\n");
//     else
//         printk("Maintenance Charge: Inactive\n");

//     // Suspend Charge
//     if (ChargingStatus_Data[1] & (1 << 5))
//         printk("Suspend Charge: Active\n");
//     else
//         printk("Suspend Charge: Inactive\n");

//     // Charge Inhibit
//     if (ChargingStatus_Data[1] & (1 << 4))
//         printk("Charge Inhibit: Active\n");
//     else
//         printk("Charge Inhibit: Inactive\n");

//     // High Voltage Region
//     if (ChargingStatus_Data[1] & (1 << 3))
//         printk("High Voltage Region: Active\n");
//     else
//         printk("High Voltage Region: Inactive\n");

//     // Mid Voltage Region
//     if (ChargingStatus_Data[1] & (1 << 2))
//         printk("Mid Voltage Region: Active\n");
//     else
//         printk("Mid Voltage Region: Inactive\n");

//     // Low Voltage Region
//     if (ChargingStatus_Data[1] & (1 << 1))
//         printk("Low Voltage Region: Active\n");
//     else
//         printk("Low Voltage Region: Inactive\n");

//     // Precharge Voltage Region
//     if (ChargingStatus_Data[1] & (1 << 0))
//         printk("Precharge Voltage Region: Active\n");
//     else
//         printk("Precharge Voltage Region: Inactive\n");

//     // Temperature Range Flags
//     // Overtemperature Region
//     if (ChargingStatus_Data[0] & (1 << 6))
//         printk("Overtemperature Region: Active\n");
//     else
//         printk("Overtemperature Region: Inactive\n");

//     // High Temperature Region
//     if (ChargingStatus_Data[0] & (1 << 5))
//         printk("High Temperature Region: Active\n");
//     else
//         printk("High Temperature Region: Inactive\n");

//     // Standard Temperature High Region
//     if (ChargingStatus_Data[0] & (1 << 4))
//         printk("Standard Temperature High Region: Active\n");
//     else
//         printk("Standard Temperature High Region: Inactive\n");

//     // Recommended Temperature Region
//     if (ChargingStatus_Data[0] & (1 << 3))
//         printk("Recommended Temperature Region: Active\n");
//     else
//         printk("Recommended Temperature Region: Inactive\n");

//     // Standard Temperature Low Region
//     if (ChargingStatus_Data[0] & (1 << 2))
//         printk("Standard Temperature Low Region: Active\n");
//     else
//         printk("Standard Temperature Low Region: Inactive\n");

//     // Low Temperature Region
//     if (ChargingStatus_Data[0] & (1 << 1))
//         printk("Low Temperature Region: Active\n");
//     else
//         printk("Low Temperature Region: Inactive\n");

//     // Undertemperature Region
//     if (ChargingStatus_Data[0] & (1 << 0))
//         printk("Undertemperature Region: Active\n");
//     else
//         printk("Undertemperature Region: Inactive\n");
// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads GaugingStatus (Manufacturer Access)
//  * @param bq40z50 addr
//  * @param register addr (0x56)
//  * @return GaugingStatus
//  */
// uint8_t GaugingStatus_Data[3] = {};

// void batteryGaugingStatus(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, GAUGING_STATUS, sizeof(GaugingStatus_Data));
//     CopyArray(ReceiveBuf, GaugingStatus_Data, 3);
// #ifdef UART_transmitData
// //    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, ChargingStatus_Data[3]);
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugingStatus_Data[2]);//Bit 23~8(IT Status)
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugingStatus_Data[1]);//Bit 7~0(GaugingStatus)
// //    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugingStatus_Data[0]);
// #endif

// #ifdef ENABLE_PRINT
// // todo
// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads ManufacturingStatus (Manufacturer Access)
//  * @param bq40z50 addr
//  * @param register addr (0x57)
//  * @return ManufacturingStatus
//  */
// uint8_t ManufacturingStatus_Data[2] = {};

// void batteryManufacturingStatus(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, MANUFACTURING_STATUS, sizeof(ManufacturingStatus_Data));
//     CopyArray(ReceiveBuf, ManufacturingStatus_Data, 2);
// #ifdef UART_transmitData
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, ManufacturingStatus_Data[0]);//Bit 15~8
//    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, ManufacturingStatus_Data[1]);//Bit 7~0
// #endif

// #ifdef ENABLE_PRINT
// // todo
// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads  AFE Register (Manufacturer Access)
//  * @param bq40z50 addr
//  * @param register addr (0x58)
//  * @return  AFE Register
//  */
// uint8_t  AFE_Register_Data[33] = {};

// void batterAFE_Register(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, AFE_REGISTER, sizeof(AFE_Register_Data));
//     CopyArray(ReceiveBuf, AFE_Register_Data, sizeof(AFE_Register_Data));
// #ifdef UART_transmitData
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[2]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[4]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[3]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[6]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[5]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[8]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[7]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[10]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[9]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[12]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[11]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[14]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[13]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[16]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[15]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[18]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[17]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[20]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[19]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[22]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[21]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[24]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[23]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[26]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[25]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[28]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[27]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[30]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[29]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[32]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, AFE_Register_Data[31]);
// #endif

// #ifdef ENABLE_PRINT
// // todo
// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads the maximal peak power value for 10-ms pulse occurring on top of 10-s 2 C-rate
// pulse.
//  * @param bq40z50 addr
//  * @param register addr (0x59)
//  * @return MaxTurboPwr (in cW)
//  */
// uint8_t MaxTurboPwr[2] = {};

// void batteryMaxTurboPwr(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, TURBO_POWER, sizeof(MaxTurboPwr));
//     CopyArray(ReceiveBuf, MaxTurboPwr, 2);
// #ifdef UART_transmitData

//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, MaxTurboPwr[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, MaxTurboPwr[0]);
// #endif
// #ifdef ENABLE_PRINT

// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads the maximal peak power value for 10-s pulse, sustained turbo power
//  * @param bq40z50 addr
//  * @param register addr (0x5A)
//  * @return SusTurboPwr (in cW)
//  */
// uint8_t SusTurboPwr[2] = {};

// void batterSusTurboPwr(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, TURBO_FINAL, sizeof(SusTurboPwr));
//     CopyArray(ReceiveBuf, SusTurboPwr, 2);
// #ifdef UART_transmitData

//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SusTurboPwr[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SusTurboPwr[0]);
// #endif
// #ifdef ENABLE_PRINT

// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief sets the Pack Resistance value of the battery pack serial resistance
//  * @param bq40z50 addr
//  * @param register addr (0x5B)
//  * @return TURBO_PACK_R(mohm)
//  */
// uint8_t TURBO_PACK_R_Data[2] = {};

// void batterTURBO_PACK_R(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, TURBO_PACK_R, sizeof(TURBO_PACK_R_Data));
//     CopyArray(ReceiveBuf, TURBO_PACK_R_Data, 2);
// #ifdef UART_transmitData

//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, TURBO_PACK_R_Data[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, TURBO_PACK_R_Data[0]);
// #endif
// #ifdef ENABLE_PRINT

// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief sets the System Resistance value of the system serial resistance along the path from
// battery to system power converter input that includes FETs, traces, sense resistors, and so on
// TURBO_SYS_R() accesses to the data flash value System Resistance.
//  * @param bq40z50 addr
//  * @param register addr (0x5C)
//  * @return TURBO_SYS_R_Data(mohm)
//  */
// uint8_t TURBO_SYS_R_Data[2] = {};

// void batterTURBO_SYS_R(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, TURBO_SYS_R, sizeof(TURBO_SYS_R_Data));
//     CopyArray(ReceiveBuf, TURBO_SYS_R_Data, 2);
// #ifdef UART_transmitData

//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, TURBO_SYS_R_Data[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, TURBO_SYS_R_Data[0]);
// #endif
// #ifdef ENABLE_PRINT

// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief  sets the minimal voltage at the system power converter input at which the system will still
// operate. TURBO_EDV() is written to the data flash value Terminate Voltage
//  * @param bq40z50 addr
//  * @param register addr (0x5D)
//  * @return TURBO_EDV(mV)
//  */
// uint8_t TURBO_EDV_Data[2] = {};

// void batterTURBO_EDV(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, TURBO_EDV, sizeof(TURBO_EDV_Data));
//     CopyArray(ReceiveBuf, TURBO_EDV_Data, 2);
// #ifdef UART_transmitData

//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, TURBO_EDV_Data[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, TURBO_EDV_Data[0]);
// #endif
// #ifdef ENABLE_PRINT

// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief  reads the maximal peak current value, max turbo current, in mA.
//  * @param bq40z50 addr
//  * @param register addr (0x5E)
//  * @return MaxTurboCurr(mA)
//  */
// uint8_t MaxTurboCurr_Data[2] = {};

// void batterMaxTurboCur(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, TURBO_CURRENT, sizeof(MaxTurboCurr_Data));
//     CopyArray(ReceiveBuf, MaxTurboCurr_Data, 2);
// #ifdef UART_transmitData

//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, MaxTurboCurr_Data[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, MaxTurboCurr_Data[0]);
// #endif
// #ifdef ENABLE_PRINT

// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief  reads the maximal peak current value, max turbo current, in mA.
//  * @param bq40z50 addr
//  * @param register addr (0x5F)
//  * @return MaxTurboCurr(mA)
//  */
// uint8_t SusTurboCurr_Data[2] = {};

// void batterSusTurboCurr(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, TURBO_SUBCURRENT, sizeof(SusTurboCurr_Data));
//     CopyArray(ReceiveBuf, SusTurboCurr_Data, 2);
// #ifdef UART_transmitData

//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SusTurboCurr_Data[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SusTurboCurr_Data[0]);
// #endif
// #ifdef ENABLE_PRINT

// #endif
//    wait_ms(1000);
// }


// /******************************************************************************
//  * @brief Reads Lifetime Data Block 1 (Manufacturer Access)
//  * @param bq40z50 addr
//  * @param register addr (0x60)
//  * @return Lifetime Data1
//  */
// uint8_t LIFETIME_DATA_BLOCK1_Data[33] = {};
// void batteryLIFETIME_DATA_BLOCK1(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, LIFETIME_DATA_BLOCK1, sizeof(LIFETIME_DATA_BLOCK1_Data));
//     CopyArray(ReceiveBuf, LIFETIME_DATA_BLOCK1_Data, sizeof(LIFETIME_DATA_BLOCK1_Data));
// #ifdef UART_transmitData
//     // EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[2]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[4]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[3]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[6]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[5]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[8]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[7]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[10]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[9]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[12]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[11]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[14]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[13]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[16]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[15]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[18]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[17]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[20]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[19]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[22]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[21]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[24]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[23]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[26]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[25]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[27]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[28]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[29]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[30]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[31]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK1_Data[32]);

// #endif
// #ifdef ENABLE_PRINT

// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads Lifetime Data Block 2 (Manufacturer Access)
//  * @param bq40z50 addr
//  * @param register addr (0x61)
//  * @return Lifetime Data2
//  */
// uint8_t LIFETIME_DATA_BLOCK2_Data[9] = {};
// void batteryLIFETIME_DATA_BLOCK2(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, LIFETIME_DATA_BLOCK2, sizeof(LIFETIME_DATA_BLOCK2_Data));
//     CopyArray(ReceiveBuf, LIFETIME_DATA_BLOCK2_Data, sizeof(LIFETIME_DATA_BLOCK2_Data));
// #ifdef UART_transmitData
//     // EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK2_Data[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK2_Data[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK2_Data[2]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK2_Data[3]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK2_Data[4]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK2_Data[5]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK2_Data[6]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK2_Data[7]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK2_Data[8]);

// #endif
// #ifdef ENABLE_PRINT

// #endif
//    wait_ms(1000);
// }


// /******************************************************************************
//  * @brief Reads Lifetime Data Block 3 (Manufacturer Access)
//  * @param bq40z50 addr
//  * @param register addr (0x62)
//  * @return Lifetime Data3
//  */
// uint8_t LIFETIME_DATA_BLOCK3_Data[17] = {};
// void batteryLIFETIME_DATA_BLOCK3(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, LIFETIME_DATA_BLOCK3, sizeof(LIFETIME_DATA_BLOCK3_Data));
//     CopyArray(ReceiveBuf, LIFETIME_DATA_BLOCK3_Data, sizeof(LIFETIME_DATA_BLOCK3_Data));
// #ifdef UART_transmitData
//     // EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK3_Data[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK3_Data[2]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK3_Data[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK3_Data[4]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK3_Data[3]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK3_Data[6]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK3_Data[5]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK3_Data[8]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK3_Data[7]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK3_Data[10]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK3_Data[9]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK3_Data[12]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK3_Data[11]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK3_Data[14]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK3_Data[13]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK3_Data[16]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK3_Data[15]);

// #endif
// #ifdef ENABLE_PRINT

// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads Lifetime Data Block 4 (Manufacturer Access)
//  * @param bq40z50 addr
//  * @param register addr (0x63)
//  * @return Lifetime Data4
//  */
// uint8_t LIFETIME_DATA_BLOCK4_Data[32] = {};
// void batteryLIFETIME_DATA_BLOCK4(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, LIFETIME_DATA_BLOCK4, 32);
//     CopyArray(ReceiveBuf, LIFETIME_DATA_BLOCK4_Data, 32);
// #ifdef UART_transmitData

//     // EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[2]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[4]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[3]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[6]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[5]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[8]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[7]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[10]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[9]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[12]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[11]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[14]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[13]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[16]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[15]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[18]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[17]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[20]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[19]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[22]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[21]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[24]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[23]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[26]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[25]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[28]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[27]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[30]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[29]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[32]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK4_Data[31]);

// #endif
// #ifdef ENABLE_PRINT

// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads Lifetime Data Block 5 (Manufacturer Access)
//  * @param bq40z50 addr
//  * @param register addr (0x64)
//  * @return Lifetime Data5
//  */
// uint8_t LIFETIME_DATA_BLOCK5_Data[33] = {};
// void batteryLIFETIME_DATA_BLOCK5(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, LIFETIME_DATA_BLOCK5, sizeof(LIFETIME_DATA_BLOCK5_Data));
//     CopyArray(ReceiveBuf, LIFETIME_DATA_BLOCK5_Data, sizeof(LIFETIME_DATA_BLOCK5_Data));
// #ifdef UART_transmitData

//     // EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[2]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[4]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[3]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[6]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[5]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[8]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[7]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[10]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[9]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[12]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[11]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[14]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[13]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[16]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[15]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[18]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[17]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[20]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[19]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[22]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[21]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[24]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[23]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[26]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[25]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[28]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[27]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[30]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[29]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[32]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, LIFETIME_DATA_BLOCK5_Data[31]);

// #endif
// #ifdef ENABLE_PRINT

// #endif
//    wait_ms(1000);
// }


// /******************************************************************************
//  * @brief  returns the cell voltages, pack voltage, bat voltage, cell currents, cell powers, power, and
// average power on ManufacturerBlockAccess() or ManufacturerData().
//  * @param bq40z50 addr
//  * @param register addr
//  * @return DAStatus1
//  */
// uint8_t DAStatus1_Data[33] = {};
// uint8_t* batteryDAstatus1(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, DA_STATUS1, sizeof(DAStatus1_Data));
//     CopyArray(ReceiveBuf, DAStatus1_Data, sizeof(DAStatus1_Data));
// #ifdef UART_transmitData

//     // EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[2]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[4]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[3]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[6]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[5]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[8]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[7]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[10]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[9]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[12]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[11]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[14]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[13]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[16]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[15]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[18]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[17]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[20]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[19]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[22]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[21]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[24]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[23]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[26]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[25]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[28]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[27]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[30]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[29]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[32]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[31]);

// #endif
// #ifdef ENABLE_PRINT
//     //    Cell Voltage 1
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[2]);
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[1]);
//         hex2dec("Cell Voltage 1",DAStatus1_Data[2],DAStatus1_Data[1],"mV");
//     //    Cell Voltage 2
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[4]);
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[3]);
//         hex2dec("Cell Voltage 2",DAStatus1_Data[4],DAStatus1_Data[3],"mV");
//     //    Cell Voltage 3
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[6]);
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[5]);
//         hex2dec("Cell Voltage 3",DAStatus1_Data[6],DAStatus1_Data[5],"mV");
//     //    Cell Voltage 4
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[8]);
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[7]);
//         hex2dec("Cell Voltage 4",DAStatus1_Data[8],DAStatus1_Data[7],"mV");
//     //    BAT Voltage. Voltage at the BAT pin.
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[10]);
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[9]);
//         hex2dec("BAT Voltage",DAStatus1_Data[10],DAStatus1_Data[9],"mV");
// //        PACK Voltage
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[12]);
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[11]);
//         hex2dec("PACK Voltage",DAStatus1_Data[12],DAStatus1_Data[11],"mV");
// //        Cell Current 1
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[14]);
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[13]);
//         hex2dec("Cell Current 1",DAStatus1_Data[14],DAStatus1_Data[13],"mA");
// //        Cell Current 2
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[16]);
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[15]);
//         hex2dec("Cell Current 2",DAStatus1_Data[16],DAStatus1_Data[15],"mA");
// //        Cell Current 3
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[18]);
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[17]);
//         hex2dec("Cell Current 3",DAStatus1_Data[18],DAStatus1_Data[17],"mA");
// //        Cell Current 4
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[20]);
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[19]);
//         hex2dec("Cell Current 4",DAStatus1_Data[20],DAStatus1_Data[19],"mA");
// //       Cell Power 1.
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[22]);
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[21]);
//         hex2dec("Cell Power 1",DAStatus1_Data[22],DAStatus1_Data[21],"cW");
// //       Cell Power 2.
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[24]);
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[23]);
//         hex2dec("Cell Power 2",DAStatus1_Data[24],DAStatus1_Data[23],"cW");
// //       Cell Power 3.
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[26]);
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[25]);
//         hex2dec("Cell Power 3",DAStatus1_Data[26],DAStatus1_Data[25],"cW");
// //       Cell Power 4.
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[28]);
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[27]);
//         hex2dec("Cell Power 4",DAStatus1_Data[28],DAStatus1_Data[27],"cW");
// //       Power calculated by Voltage() Current()
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[30]);
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[29]);
//         hex2dec("Voltage() x Current()",DAStatus1_Data[30],DAStatus1_Data[29],"cW");
// //       Average Power
// //        EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[32]);
// //        EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus1_Data[31]);
// //        hex2dec("Average Power",DAStatus1_Data[32],DAStatus1_Data[31],"cW");

// #endif
//    return DAStatus1_Data;
// }


// void getAllBatteryDAStatus2(
//     uint8_t bat_stat2_b0[17], 
//     uint8_t bat_stat2_b1[17], 
//     uint8_t bat_stat2_b2[17], 
//     volatile i2c_status_t* statuses
// )
// {
//     if (!bat_stat2_b0 || !bat_stat2_b1 || !bat_stat2_b2 || !statuses) {
//         return; // TODO: handle error
//     }

//     SemaphoreHandle_t sem = xSemaphoreCreateCounting(NUM_OPS, 0);
//     if (sem == NULL) return;

//     // read all three chargers asynchronously
//     i2c_read_async(CN28_B0_I2C, BQ40Z50_ADDRESS, DA_STATUS2, bat_stat2_b0,
//         sizeof(bat_stat2_b0), sem, &statuses[0]
//     );
//     i2c_read_async(CN32_B1_I2C, BQ40Z50_ADDRESS, DA_STATUS2, bat_stat2_b1,
//         sizeof(bat_stat2_b1), sem, &statuses[1]
//     );
//     i2c_read_async(CN42_B2_I2C, BQ40Z50_ADDRESS, DA_STATUS2, bat_stat2_b2,
//         sizeof(bat_stat2_b2), sem, &statuses[2]
//     );

//     // wait for all operations to complete
//     size_t i;
//     for (i = 0; i < NUM_OPS; i++) {
//         xSemaphoreTake(sem, pdMS_TO_TICKS(40)); // wait with a timeout of 40 ms
//     }
//     vSemaphoreDelete(sem);
// }


// /******************************************************************************
//  * @brief returns the internal temperature sensor, TS1, TS2, TS3, TS4, cell temperature, FET
// temperature, and gauging temperature on ManufacturerBlockAccess() or ManufacturerData().
//  * @param bq40z50 addr
//  * @param register addr (0x72)
//  * @return DAStatus2_Data
//  */
// uint8_t DAStatus2_Data[17] = {};
// uint8_t* batteryDAStatus2(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, DA_STATUS2, sizeof(DAStatus2_Data));
//     // It needs about 150 us to transmit a byte via SMBus
//     wait_ms(3);
//     CopyArray(ReceiveBuf, DAStatus2_Data, sizeof(DAStatus2_Data));
// #ifdef UART_transmitData

//     // EUSCI_A_UART_transmitData(EUSCI_A0_BASE, DAStatus2_Data[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, DAStatus2_Data[2]);
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, DAStatus2_Data[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, DAStatus2_Data[4]);
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, DAStatus2_Data[3]);
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, DAStatus2_Data[6]);
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, DAStatus2_Data[5]);
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, DAStatus2_Data[8]);
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, DAStatus2_Data[7]);
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, DAStatus2_Data[10]);
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, DAStatus2_Data[9]);
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, DAStatus2_Data[12]);
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, DAStatus2_Data[11]);
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, DAStatus2_Data[14]);
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, DAStatus2_Data[13]);
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, DAStatus2_Data[16]);
//     EUSCI_A_UART_transmitData(EUSCI_A3_BASE, DAStatus2_Data[15]);

// #endif
// #ifdef ENABLE_PRINT

// #endif
// //    vTaskDelay(50);
//     int ii = 0;
//     for (ii = 0; ii < sizeof(DAStatus2_Data); ii++){
//         ReceiveBuf[ii] = 0;
//     }



//     return DAStatus2_Data;
// }

// /******************************************************************************
//  * @brief  instructs the device to return Impedance Track related gauging information on
// ManufacturerBlockAccess() or ManufacturerData().
//  * @param bq40z50 addr
//  * @param register addr (0x73)
//  * @return GAUGE_STATUS1
//  */
// uint8_t GaugeStatus1_Data[33] = {};
// void batteryGaugeStatus1(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, GAUGE_STATUS1, sizeof(GaugeStatus1_Data));
//     CopyArray(ReceiveBuf, GaugeStatus1_Data, sizeof(GaugeStatus1_Data));
// #ifdef UART_transmitData

//     // EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[2]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[4]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[3]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[6]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[5]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[8]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[7]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[10]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[9]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[12]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[11]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[14]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[13]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[16]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[15]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[18]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[17]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[20]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[19]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[22]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[21]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[24]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[23]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[26]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[25]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[28]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[27]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[30]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[29]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[32]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus1_Data[31]);

// #endif
// #ifdef ENABLE_PRINT

// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief instructs the device to return Impedance Track related gauging information on
// ManufacturerBlockAccess() or ManufacturerData().
//  * @param bq40z50 addr
//  * @param register addr (0x74)
//  * @return GAUGE_STATUS2
//  */
// uint8_t GaugeStatus2_Data[33] = {};
// void batteryGaugeStatus2(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, GAUGE_STATUS2,sizeof(GaugeStatus2_Data));
//     CopyArray(ReceiveBuf, GaugeStatus2_Data, sizeof(GaugeStatus2_Data));
// #ifdef UART_transmitData

//     // EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[1]);//AA
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[2]);//BB
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[3]);//CC
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[4]);//DD
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[5]);//EE
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[6]);//FF
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[8]);//GG
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[7]);//gg
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[10]);//HH
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[9]);//hh
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[12]);//II
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[11]);//ii
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[14]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[13]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[16]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[15]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[18]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[17]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[20]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[19]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[22]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[21]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[24]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[23]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[26]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[25]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[28]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[27]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[30]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[29]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[32]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus2_Data[31]);

// #endif
// #ifdef ENABLE_PRINT

// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief  instructs the device to return Impedance Track related gauging information on
// ManufacturerBlockAccess() or ManufacturerData()
//  * @param bq40z50 addr
//  * @param register addr (0x75)
//  * @return GAUGE_STATUS3
//  */
// uint8_t GaugeStatus3_Data[33] = {};
// void batteryGaugeStatus3(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, GAUGE_STATUS3, sizeof(GaugeStatus3_Data));
//     CopyArray(ReceiveBuf, GaugeStatus3_Data, sizeof(GaugeStatus3_Data));
// #ifdef UART_transmitData

//     // EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[2]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[4]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[3]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[6]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[5]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[8]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[7]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[10]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[9]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[12]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[11]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[14]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[13]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[16]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[15]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[18]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[17]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[20]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[19]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[22]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[21]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[24]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[23]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[26]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[25]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[28]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[27]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[30]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[29]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[32]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, GaugeStatus3_Data[31]);

// #endif
// #ifdef ENABLE_PRINT

// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief instructs the device to return cell balance time information on ManufacturerBlockAccess()
// or ManufacturerData().
//  * @param bq40z50 addr
//  * @param register addr (0x76)
//  * @return CBStatus
//  */
// uint8_t CBStatus_Data[19] = {};
// void batteryCBStatus(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, CB_STATUS, sizeof(CBStatus_Data));
//     CopyArray(ReceiveBuf, CBStatus_Data, sizeof(CBStatus_Data));
// #ifdef UART_transmitData

//     // EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CBStatus_Data[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CBStatus_Data[2]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CBStatus_Data[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CBStatus_Data[4]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CBStatus_Data[3]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CBStatus_Data[6]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CBStatus_Data[5]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CBStatus_Data[8]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CBStatus_Data[7]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CBStatus_Data[10]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CBStatus_Data[9]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CBStatus_Data[12]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CBStatus_Data[11]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CBStatus_Data[14]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CBStatus_Data[13]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CBStatus_Data[16]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CBStatus_Data[15]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CBStatus_Data[18]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, CBStatus_Data[17]);


// #endif
// #ifdef ENABLE_PRINT

// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads state-of-health FCC in mAh and energy in cWh (Manufacturer Access)
//  * @param bq40z50 addr
//  * @param register addr (0x77)
//  * @return  State-of-Health
//  */

// uint8_t SOH2_Data[5] = {};
// uint8_t test2[4] = {0x02,0x77,0x00,0xA5};
// uint8_t test1[2] = {0x77,0x00};


// void batterySOH2(i2c_BaseAddress_t bus) {
//     // I2C_Master_WriteReg(BQ40Z50_ADDRESS,0x44,test2,4);
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, STATE_OF_HEALTH2, sizeof(SOH2_Data));
//     CopyArray(ReceiveBuf, SOH2_Data, sizeof(SOH2_Data));
// #ifdef UART_transmitData

//     // EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SOH2_Data[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SOH2_Data[2]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SOH2_Data[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SOH2_Data[4]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SOH2_Data[3]);

// #endif
// #ifdef ENABLE_PRINT
//     //TO DO
// #endif
//    wait_ms(1000);
// }

// /******************************************************************************
//  * @brief Reads the filtered remaining capacity and full charge capacity even if
// [SMOOTH] = 0 on ManufacturerBlockAccess() or ManufacturerData().
//  * @param bq40z50 addr
//  * @param register addr (0x78)
//  * @return FilterCapacity
//  */
// uint8_t FilterCapacity_Data[8+1] = {};
// void batteryFilterCapacity(i2c_BaseAddress_t bus) {
//     I2C_Master_ReadReg(bus, BQ40Z50_ADDRESS, FILTERED_CAPACITY, sizeof(FilterCapacity_Data));
//     CopyArray(ReceiveBuf, FilterCapacity_Data, sizeof(FilterCapacity_Data));
// #ifdef UART_transmitData

//     // EUSCI_A_UART_transmitData(EUSCI_A0_BASE, FilterCapacity_Data[0]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, FilterCapacity_Data[2]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, FilterCapacity_Data[1]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, FilterCapacity_Data[4]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, FilterCapacity_Data[3]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, FilterCapacity_Data[6]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, FilterCapacity_Data[5]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, FilterCapacity_Data[8]);
//     EUSCI_A_UART_transmitData(EUSCI_A0_BASE, FilterCapacity_Data[7]);

// #endif
// #ifdef ENABLE_PRINT

// #endif
//    wait_ms(1000);
// }



// /******************************************************************************
//  * @brief Enables or disables the individual bits in the Enabled Protections A register (Address: 0x4938)
//  * @param bit7 AOLDL (Overload in Discharge latch) - 1 to enable, 0 to disable
//  * @param bit6 RSVD_ONE (Reserved and programmed to 1) - 1 to enable, 0 to disable
//  * @param bit5 OCD2 (Overcurrent in Discharge 2nd Tier) - 1 to enable, 0 to disable
//  * @param bit4 OCD1 (Overcurrent in Discharge 1st Tier) - 1 to enable, 0 to disable
//  * @param bit3 OCC2 (Overcurrent in Charge 2nd Tier) - 1 to enable, 0 to disable
//  * @param bit2 OCC1 (Overcurrent in Charge 1st Tier) - 1 to enable, 0 to disable
//  * @param bit1 COV (Cell Overvoltage) - 1 to enable, 0 to disable
//  * @param bit0 CUV (Cell Undervoltage) - 1 to enable, 0 to disable
//  */
// void enable_protections_A()
// {
//     uint8_t add[2] = {0x38,0x49};
//     uint8_t data[1] = {0x03};
//     I2C_Master_WriteBlock(BQ40Z50_ADDRESS,0x44,add,data,1);

//     #ifdef UART_transmitData
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, sizeof(data));
        
//     #endif    
// }

// void set_CUV_threshold(uint16_t threshold)
// {
//     // Check if the threshold exceeds the maximum value
//     if (threshold > 32767) {
//         // Set the threshold to the maximum value
//         threshold = 32767;
//     }
    
//     uint8_t add[2] = {0x3C, 0x49};
//     uint8_t data[2] = {(uint8_t)(threshold & 0xFF), (uint8_t)((threshold >> 8) & 0xFF)};
    
//     I2C_Master_WriteBlock(BQ40Z50_ADDRESS, 0x44, add, data, 2);

//     #ifdef UART_transmitData
//         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, sizeof(data));
//     #endif
// }



// // /******************************************************************************
// //  * @brief Sets the Cell Undervoltage (CUV) threshold in the Enabled Protections A register (Address: 0x493C)
// //  * @param threshold The threshold value to set (0-255)
// //  */
// // void set_CUV_threshold()
// // {
// //     uint8_t add[2] = {0x3C, 0x49};
// //     uint16_t data16[1] = {2300};
// //     uint8_t data8[2];
// //     data8[0] = (uint8_t)(data16[0] & 0xFF); 
// //     data8[1] = (uint8_t)((data16[0] >> 8) & 0xFF); 
// //     I2C_Master_WriteBlock(BQ40Z50_ADDRESS, 0x44, add, data8, 2);

// //     #ifdef UART_transmitData
// //         EUSCI_A_UART_transmitData(EUSCI_A0_BASE, 1);
// //     #endif
// // }





// /******************************************************************************
//  * @brief Copy from the source data to the destination data.
//  */
// void CopyChar
// (
//         uint8_t *source,
//         unsigned char *dest,
//         uint8_t count
// )
// {
//     uint8_t copyIndex = 0;
//     for (copyIndex = 0; copyIndex < count; copyIndex++)
//     {
//         dest[copyIndex] = source[copyIndex];
//     }
// }

// /******************************************************************************
//  * @brief Convert hex to dec
//  */
// void hex2dec(const char* name, uint8_t value2, uint8_t value1, const char* unit) {
//     int decValue = value2 * 256 + value1;
//     char decValue_string[20];
//     sprintf(decValue_string, "%d", decValue);
//     printk(name);
//     printk(": ");
//     printk(decValue_string);
//     printk(unit);
//     printk("\n");

// }
