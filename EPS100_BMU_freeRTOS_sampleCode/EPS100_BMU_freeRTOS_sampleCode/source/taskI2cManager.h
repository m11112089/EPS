/**
 * *****************************************************************************
 * 
 * @file taskI2cManager.h
 * @brief FreeRTOS-based non-blocking I2C driver for MSP430FR5994.
 * @details This driver manages multiple I2C buses (B0, B1, B2) using a single
 *          manager task, allowing for pipelined, thread-safe I2C transactions.
 * @author Wayne Lee
 * @date 2025-09-26
 * @version 0.1
 * 
 * *****************************************************************************
 * @copyright Copyright (c) 2025 Liscotech. All rights reserved.
 * *****************************************************************************
 */


#ifndef TASKI2CMANAGER_H_
#define TASKI2CMANAGER_H_


/* Standard includes */
#include <stdint.h>
#include <stdbool.h>


/* Include the base hardware definitions from your original file */
#include "liscoDriver/msp430_i2c.h"
#include "semphr.h"


/**
 * *****************************************************************************
 * @brief Enumeration of I2C status codes.
 * @details This enumeration defines the various status codes that can be returned
 *          by the I2C driver functions, indicating the outcome of I2C transactions.
 * @author Wayne Lee
 * @date 2025-09-26
 * 
 * *****************************************************************************
 */
typedef enum I2C_STATUS {
    I2C_STATUS_SUCCESS = 0,    // Transaction completed successfully.
    I2C_STATUS_ERROR_NACK,     // Slave did not acknowledge.
    I2C_STATUS_ERROR_TIMEOUT,  // Transaction timed out.
    I2C_STATUS_ERROR_BUSY,     // The bus is busy, or the request queue is full.
    I2C_STATUS_INVALID_PARAM   // Invalid parameter provided.
} i2c_status_t;


/**
 * *****************************************************************************
 * @brief Initializes the I2C driver and configures all three I2C buses.
 * @details This function must be called once before any other I2C operations.
 *          It configures all three I2C buses (B0, B1, B2) to 100kHz.
 * @author Wayne Lee
 * @date 2025-09-26
 * 
 * *****************************************************************************
 * 
 * 
 * *****************************************************************************
 */
void i2c_init(void); 


/**
 * *****************************************************************************
 * @brief Initializes the I2C driver and manager task.
 * @details This function must be called once before any other I2C operations.
 *          It configures all three I2C buses (B0, B1, B2) to 100kHz.
 * @author Wayne Lee
 * @date 2025-09-26
 * 
 * *****************************************************************************
 * 
 * @return pdPASS if initialization is successful, pdFAIL otherwise.
 * 
 * *****************************************************************************
 */
BaseType_t i2c_task_init(void);


/**
 * *****************************************************************************`
 * @brief Executes a non-blocking write transaction on a specified I2C bus.
 * @details This function initiates a non-blocking write transaction on the
 *          specified I2C bus. The transaction will be processed in the background
 *          task, and the calling task can be optionally notified upon completion
 *          via a semaphore. This function is thread-safe and can be called from
 *          interrupt context.
 * @author Wayne Lee
 * @date 2025-09-26
 * 
 * *****************************************************************************
 * 
 * @param[in] bus            The I2C bus to use (e.g., CN28_B0_I2C).
 * @param[in] dev_addr       The 7-bit slave device address.
 * @param[in] reg_addr       The register address to write to.
 * @param[in] data           Pointer to the data buffer to write.
 * @param[in] count          Number of bytes to write from the buffer.
 * @param[in] completion_sem Semaphore to signal completion.
 * @param[out] result_status Pointer to store the result status.
 * 
 * @return An i2c_status_t code indicating the result of queuing the transaction.
 *         Note: This does not indicate the final transaction result, which will
 *         be provided via the result_status pointer once the transaction completes.
 *
 * *****************************************************************************
 */
i2c_status_t i2c_write_async(
    i2c_BaseAddress_t bus,
    uint8_t dev_addr,
    uint8_t reg_addr,
    const uint8_t *data,
    uint8_t count,
    SemaphoreHandle_t completion_sem,
    volatile i2c_status_t *result_status
);


/**
 * *****************************************************************************
 * @brief Queues and executes a write transaction on a specified I2C bus.
 * @details This function is thread-safe and blocking. The calling task will be
 *          blocked until the transaction is complete, times out, or fails.
 * @author Wayne Lee
 * @date 2025-09-26
 * 
 * *****************************************************************************
 * 
 * @param[in] bus           The I2C bus to use (e.g., CN28_B0_I2C).
 * @param[in] dev_addr      The 7-bit slave device address.
 * @param[in] reg_addr      The register address to write to.
 * @param[in] data          Pointer to the data buffer to write.
 * @param[in] count         Number of bytes to write from the buffer.
 * @param[in] ticks_to_wait The maximum time in RTOS ticks to wait for the
 *                          transaction to complete.
 * @return                  An i2c_status_t code indicating the result.
 * 
 * *****************************************************************************
 */
i2c_status_t i2c_write(
    i2c_BaseAddress_t bus,
    uint8_t dev_addr,
    uint8_t reg_addr,
    uint8_t *data,
    uint8_t count,
    TickType_t ticks_to_wait
);


/**
 * *****************************************************************************
 * @brief Executes a non-blocking read transaction on a specified I2C bus.
 * @details This function initiates a non-blocking read transaction on the
 *          specified I2C bus. The transaction will be processed in the background
 *          task, and the calling task can be optionally notified upon completion
 *          via a semaphore. This function is thread-safe and can be called from
 *          interrupt context.
 * @author Wayne Lee
 * @date 2025-09-26
 * 
 * *****************************************************************************
 * 
 * @param[in] bus               The I2C bus to use (e.g., CN28_B0_I2C).
 * @param[in] dev_addr          The 7-bit slave device address.
 * @param[in] reg_addr          The register address to read from.
 * @param[out] data             Pointer to a buffer where the read data will be 
 *                              stored.
 * @param[in] count             Number of bytes to read.
 * @param[in] completion_sem    Semaphore to signal completion.
 * @param[out] result_status    Pointer to store the result status.
 * 
 * @return                      An i2c_status_t code indicating the result.
 * 
 * *****************************************************************************
 */
i2c_status_t i2c_read_async(
    i2c_BaseAddress_t bus,
    uint8_t dev_addr,
    uint8_t reg_addr,
    uint8_t *data,
    uint8_t count,
    SemaphoreHandle_t completion_sem,
    volatile i2c_status_t *result_status
);


/**
 * *****************************************************************************
 * @brief Executes a blocking read transaction on a specified I2C bus.
 * @details This function is thread-safe and blocking. The calling task will be
 * blocked until the transaction is complete, times out, or fails.
 * @author Wayne Lee
 * @date 2025-09-26
 * 
 * *****************************************************************************
 * 
 * @param[in] bus           The I2C bus to use (e.g., CN28_B0_I2C).
 * @param[in] dev_addr      The 7-bit slave device address.
 * @param[in] reg_addr      The register address to read from.
 * @param[out] data         Pointer to a buffer where the read data will be stored.
 * @param[in] count         Number of bytes to read.
 * @param[in] ticks_to_wait The maximum time in RTOS ticks to wait for the
 *                          transaction to complete.
 * @return                  An i2c_status_t code indicating the result.
 * 
 * *****************************************************************************
 */
i2c_status_t i2c_read(
    i2c_BaseAddress_t bus,
    uint8_t dev_addr,
    uint8_t reg_addr,
    uint8_t *data,
    uint8_t count,
    TickType_t ticks_to_wait
);


/**
 * *****************************************************************************
 * @brief Executes batch write operations to all three I2C buses.
 * @details This function initiates non-blocking write transactions on all three
 *          I2C buses (B0, B1, B2) for the specified device and register address.
 *          The function will return immediately, and the actual I2C transactions
 *          will be processed in the background. The calling task can be notified
 *          of completion via the provided semaphore.
 * @author Wayne Lee
 * @date 2025-09-26
 * 
 * *****************************************************************************
 * 
 * @param[in] device_addr  The 7-bit slave device address.
 * @param[in] reg_addr     The register address to write to.
 * @param[in] data         An array of three pointers, each pointing to the data
 *                         buffer for the respective bus (B0, B1, B2).
 * @param[in] data_len     Number of bytes to write from each buffer.
 * @param[out] statuses    An array of three volatile i2c_status_t variables
 *                         where the result status for each bus will be stored.
 *                  
 * *****************************************************************************
 */
void batch_write_i2c_buses(
    uint8_t device_addr, 
    uint8_t reg_addr, 
    uint8_t *data[3], 
    uint8_t data_len, 
    volatile i2c_status_t *statuses
);


/**
 * *****************************************************************************
 * @brief Executes batch read operations from all three I2C buses.
 * @details This function initiates non-blocking read transactions on all three
 *          I2C buses (B0, B1, B2) for the specified device and register address.
 *          The function will return immediately, and the actual I2C transactions
 *          will be processed in the background. The calling task can be notified
 *          of completion via the provided semaphore.
 * @author Wayne Lee
 * @date 2025-09-26
 * 
 * *****************************************************************************
 * 
 * @param[in] device_addr  The 7-bit slave device address.
 * @param[in] reg_addr     The register address to read from.
 * @param[out] data_b0     Pointer to a buffer where the read data from bus B0
 *                         will be stored.
 * @param[out] data_b1     Pointer to a buffer where the read data from bus B1
 *                         will be stored.
 * @param[out] data_b2     Pointer to a buffer where the read data from bus B2
 *                         will be stored.
 * @param[in] data_len     Number of bytes to read into each buffer.
 * @param[out] statuses    An array of three volatile i2c_status_t variables
 *                         where the result status for each bus will be stored.
 * 
 * *****************************************************************************
 */
void batch_read_i2c_buses(
    uint8_t device_addr, 
    uint8_t reg_addr, 
    uint8_t* data_b0, 
    uint8_t* data_b1, 
    uint8_t* data_b2, 
    uint8_t data_len, 
    volatile i2c_status_t* statuses
);


#endif /* I2C_FREERTOS_H_ */
