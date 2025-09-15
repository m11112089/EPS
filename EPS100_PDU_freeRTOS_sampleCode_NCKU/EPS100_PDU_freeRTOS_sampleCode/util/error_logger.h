/**
 * *****************************************************************************
 * 
 * @file error_codes.h
 * @brief Definition of error codes for the EPS100 PDU FreeRTOS sample code.
 * @details 
 * @author Wayne Lee
 * @date 2025-09-14
 * @version 0.1
 * 
 * *****************************************************************************
 * @copyright Copyright (c) 2025 Liscotech. All rights reserved.
 * *****************************************************************************
 */

#ifndef ERROR_CODES_H
#define ERROR_CODES_H

/* Includes standard libraries */
#include <stdint.h>
#include "FreeRTOS.h"
#include "source/printk.h"

typedef enum {
    /* --- No Error --- */
    ERR_NONE = 0,
    
    /* --- Level 0: Reset Catchup --- */ 
    ERR_SYS_POWER_ON_RESET, // Level 0: Power-on reset
    ERR_SYS_SW_RESET,       // Level 0: Software reset
    ERR_SYS_EXT_WDT,        // Level 0: External watchdog reset

    /* --- Level 1: Communication Interface Errors --- */
    ERR_UART_UNKNOWN,
    ERR_UART_TIMEOUT,
    ERR_UART_FRAMING,
    ERR_UART_MAX_PAYLOAD_EXCEEDED,
    ERR_UART_CHECKSUM,
    ERR_I2C_NACK,
    ERR_SPI_MODE_FAULT,

    /* --- Level 2: MSP430 Module Errors --- */
    ERR_ADC_CONV_TIMEOUT,
    ERR_TIMER_CONFIG_INVALID,
    ERR_GPIO_ISR_UNHANDLED,

    /* --- Level 3: External Device Errors --- */
    ERR_SENSOR_SELF_TEST_FAILED,
    ERR_MOTOR_OVERCURRENT,
    ERR_EEPROM_WRITE_VERIFY_FAILED,

    /* --- Level 4: Function Errors --- */
    ERR_APP_INVALID_STATE,
    ERR_APP_CMD_UNKNOWN,
    ERR_APP_CALIBRATION_FAILED,

    /* --- Level 5: Critical Errors --- */
    ERR_MAX_CODE
} ErrorCode_t;


typedef struct {
    uint32_t timestamp;     
    ErrorCode_t code;       
    uint16_t param;         
} ErrorLogEntry_t;

/**
 * *****************************************************************************
 * @brief Initializes the error logger.
 * @details This function must be called before the FreeRTOS scheduler is started.
 * It checks the reset reason and logs it as the first entry if it was
 * a fault (like a WDT reset).
 * @author Wayne Lee
 * @date 2025-09-14
 * 
 * *****************************************************************************
 * 
 * 
 * *****************************************************************************
 */
void error_logger_init(void);

/**
 * *****************************************************************************
 * @brief Logs an error from a FreeRTOS task.
 * @details This function is thread-safe.
 * @author Wayne Lee
 * @date 2025-09-14
 * 
 * *****************************************************************************
 * 
 * @param[in] code The error code to log.
 * @param[in] param An optional parameter providing additional context.
 * 
 * *****************************************************************************
 */
void log_error(ErrorCode_t code, uint16_t param);

/**
 * *****************************************************************************
 * @brief Logs an error from an ISR.
 * @details This function is not thread-safe and should be used with caution.
 * @author Wayne Lee
 * @date 2025-09-14
 * 
 * *****************************************************************************
 * 
 * @param[in] code The error code to log. 
 * @param[in] param An optional parameter providing additional context.
 * 
 * @return BaseType_t Returns pdTRUE if a higher priority task was unblocked,
 *         requiring a context switch. This should be used with portYIELD_FROM_ISR().
 *         In most logging cases, this will be pdFALSE.
 * @todo 
 * 
 * *****************************************************************************
 */
BaseType_t log_error_from_isr(ErrorCode_t code, uint16_t param);


/**
 * *****************************************************************************
 * @brief Prints the entire error log from FRAM to a debug console (e.g., UART).
 * @details This function is thread-safe. This function is designed to be called
 *          from a low-priority debug/CLI task.
 * @author Wayne Lee
 * @date 2025-09-14
 * 
 * *****************************************************************************
 * 
 * 
 * *****************************************************************************
 */
void print_error_log(void);


#endif /* ERROR_CODES_H */