/**
 * *****************************************************************************
 * @file    i2c_freertos.c
 * @brief   Implementation of the FreeRTOS-based non-blocking I2C driver.
 * @author  Gemini AI based on user's code
 * @date    2025-09-23
 * @version 2.0
 * @note    This version uses Event Groups for efficient, event-driven task
 * synchronization instead of polling.
 * *****************************************************************************
 */

/* Standard includes */
#include <string.h> // For memcpy

/* FreeRTOS includes */
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "event_groups.h"

/* User includes */
#include "source/taskI2cManager.h"

/* Private Constants */
#define I2C_BUS_COUNT               3
#define I2C_QUEUE_LENGTH            4   // Max pending transactions per bus
#define I2C_MANAGER_STACK_SIZE      configMINIMAL_STACK_SIZE
#define I2C_MANAGER_PRIORITY        (tskIDLE_PRIORITY + 3)
#define I2C_TRANSACTION_BUF_SIZE    16  // Max bytes per transaction

/* Event Group Bit Definitions */
// Bits to signal a new request is available in the queue for a bus
#define BUS0_REQ_NEW    (1 << 0)
#define BUS1_REQ_NEW    (1 << 1)
#define BUS2_REQ_NEW    (1 << 2)
// Bits to signal a request has been completed on a bus
#define BUS0_REQ_DONE   (1 << 3)
#define BUS1_REQ_DONE   (1 << 4)
#define BUS2_REQ_DONE   (1 << 5)

#define ALL_BUS_EVENTS  (BUS0_REQ_NEW | BUS1_REQ_NEW | BUS2_REQ_NEW | \
                         BUS0_REQ_DONE | BUS1_REQ_DONE | BUS2_REQ_DONE)

/* Private Type Definitions */
typedef enum {
    I2C_OP_WRITE,
    I2C_OP_READ
} i2c_operation_t;

// Structure to hold all information for a single transaction.
// This is what gets sent to the queues.
typedef struct {
    i2c_operation_t   operation;
    uint8_t           dev_addr;
    uint8_t           reg_addr;
    uint8_t           data_len;
    uint8_t           buffer[I2C_TRANSACTION_BUF_SIZE]; // Holds data to be written
    uint8_t* read_data_ptr;                             // Points to user buffer for reads
    SemaphoreHandle_t completion_sem;                   // Signals completion to the calling task
    volatile i2c_status_t* result_status;               // Pointer to store the final result
} i2c_transaction_t;

// Structure to hold the runtime state of a single I2C bus.
typedef struct {
    const i2c_hw_regs_t* hw_regs;
    volatile bool is_busy;
    volatile I2C_Mode state_machine;
    i2c_transaction_t current_transaction;
    volatile uint8_t tx_index;
    volatile uint8_t rx_index;
    volatile uint8_t tx_byte_ctr;
    volatile uint8_t rx_byte_ctr;
} i2c_bus_state_t;


/* Private Variables */
static TaskHandle_t i2c_manager_task_handle = NULL;
static QueueHandle_t i2c_queues[I2C_BUS_COUNT];
static i2c_bus_state_t bus_states[I2C_BUS_COUNT];
static EventGroupHandle_t i2c_event_group = NULL; // Event group handle

/* Private Function Prototypes */
static void i2c_manager_task(void *pvParameters);
static void i2c_hw_start_transaction(uint8_t bus_index);
static void i2c_common_isr_handler(uint8_t bus_index);
static void complete_transaction(uint8_t bus_index, i2c_status_t status);

/* Public API Implementation */
void i2c_init(void){
    bus_states[0].hw_regs = get_i2c_hw_instance(CN28_B0_I2C);
    bmu_i2c_init(bus_states[0].hw_regs,
        CN28_B0_I2C, 
        I2C_BAUDRATE_100KHZ, 
        MASTER_MODE);

    bus_states[1].hw_regs = get_i2c_hw_instance(CN32_B1_I2C);
    bmu_i2c_init(bus_states[1].hw_regs,
        CN32_B1_I2C, 
        I2C_BAUDRATE_100KHZ, 
        MASTER_MODE);

    bus_states[2].hw_regs = get_i2c_hw_instance(CN42_B2_I2C);
    bmu_i2c_init(bus_states[2].hw_regs,
        CN42_B2_I2C, 
        I2C_BAUDRATE_100KHZ, 
        MASTER_MODE);
} 


BaseType_t i2c_task_init(void) {
    i2c_event_group = xEventGroupCreate();
    if (i2c_event_group == NULL) {
        return pdFAIL; // Failed to create event group
    }

    size_t i;
    for (i = 0; i < I2C_BUS_COUNT; i++) {
        bus_states[i].is_busy = false;
        i2c_queues[i] = xQueueCreate(I2C_QUEUE_LENGTH, sizeof(i2c_transaction_t));
        if (i2c_queues[i] == NULL) return pdFAIL;
    }

    if (xTaskCreate(i2c_manager_task, "I2C_Manager", I2C_MANAGER_STACK_SIZE,
                    NULL, I2C_MANAGER_PRIORITY, &i2c_manager_task_handle) != pdPASS) {
        return pdFAIL;
    }

    return pdPASS;
}

i2c_status_t i2c_write_async(
    i2c_BaseAddress_t bus, 
    uint8_t dev_addr, 
    uint8_t reg_addr, 
    const uint8_t *data, 
    uint8_t count, 
    SemaphoreHandle_t completion_sem, 
    volatile i2c_status_t *result_status
) 
{
    if (bus >= I2C_BUS_COUNT 
        || data == NULL 
        || count == 0 
        || count > I2C_TRANSACTION_BUF_SIZE) {
        return I2C_STATUS_INVALID_PARAM;
    }

    i2c_transaction_t transaction;
    transaction.operation = I2C_OP_WRITE;
    transaction.dev_addr = dev_addr;
    transaction.reg_addr = reg_addr;
    transaction.data_len = count;
    transaction.completion_sem = completion_sem;
    transaction.result_status = result_status;

    memcpy(transaction.buffer, data, count);
    
    if (result_status) *result_status = I2C_STATUS_ERROR_TIMEOUT; // Default result

    if (xQueueSend(i2c_queues[bus], &transaction, (TickType_t)10) != pdPASS) {
        return I2C_STATUS_ERROR_BUSY;
    }

    xEventGroupSetBits(i2c_event_group, (1 << bus));
    return I2C_STATUS_SUCCESS;
}

i2c_status_t i2c_write(
    i2c_BaseAddress_t bus, 
    uint8_t dev_addr, 
    uint8_t reg_addr, 
    uint8_t *data, 
    uint8_t count, 
    TickType_t ticks_to_wait
) {
    volatile i2c_status_t result;
    SemaphoreHandle_t sem = xSemaphoreCreateBinary();
    if (sem == NULL) return I2C_STATUS_ERROR_BUSY;

    i2c_status_t queue_status = i2c_write_async(bus, dev_addr, reg_addr, data, count, sem, &result);
    if (queue_status != I2C_STATUS_SUCCESS) {
        vSemaphoreDelete(sem);
        return queue_status;
    }

    if (xSemaphoreTake(sem, ticks_to_wait) == pdFALSE) {
        result = I2C_STATUS_ERROR_TIMEOUT;
    }
    vSemaphoreDelete(sem);
    return result;
}

i2c_status_t i2c_read_async(
    i2c_BaseAddress_t bus, 
    uint8_t dev_addr, 
    uint8_t reg_addr, 
    uint8_t *data, 
    uint8_t count, 
    SemaphoreHandle_t completion_sem, 
    volatile i2c_status_t *result_status
) 
{
    if (bus >= I2C_BUS_COUNT || data == NULL || count == 0) {
        return I2C_STATUS_INVALID_PARAM;
    }

    i2c_transaction_t transaction;
    transaction.operation = I2C_OP_READ;
    transaction.dev_addr = dev_addr;
    transaction.reg_addr = reg_addr;
    transaction.data_len = count;
    transaction.read_data_ptr = data;
    transaction.completion_sem = completion_sem;
    transaction.result_status = result_status;
    
    if (result_status) *result_status = I2C_STATUS_ERROR_TIMEOUT; // Default result

    if (xQueueSend(i2c_queues[bus], &transaction, (TickType_t)10) != pdPASS) {
        return I2C_STATUS_ERROR_BUSY;
    }

    xEventGroupSetBits(i2c_event_group, (1 << bus));
    return I2C_STATUS_SUCCESS;
}

i2c_status_t i2c_read(
    i2c_BaseAddress_t bus, 
    uint8_t dev_addr, 
    uint8_t reg_addr, 
    uint8_t *data, 
    uint8_t count, 
    TickType_t ticks_to_wait
) 
{
    volatile i2c_status_t result;
    SemaphoreHandle_t sem = xSemaphoreCreateBinary();
    if (sem == NULL) return I2C_STATUS_ERROR_BUSY;

    i2c_status_t queue_status = i2c_read_async(bus, dev_addr, reg_addr, data, count, sem, &result);
    if (queue_status != I2C_STATUS_SUCCESS) {
        vSemaphoreDelete(sem);
        return queue_status;
    }

    if (xSemaphoreTake(sem, ticks_to_wait) == pdFALSE) {
        result = I2C_STATUS_ERROR_TIMEOUT;
    }
    vSemaphoreDelete(sem);
    return result;
}

/* --- Private Task and ISR Implementation --- */

static void i2c_manager_task(
    void *pvParameters
) 
{
    (void)pvParameters; // Unused
    i2c_transaction_t received_transaction;

    for (;;) {
        // Wait for any event: a new request, or a completed request
        EventBits_t uxBits = xEventGroupWaitBits(
            i2c_event_group,    // The event group being tested.
            ALL_BUS_EVENTS,     // The bits within the event group to wait for.
            pdTRUE,             // Clear bits on exit.
            pdFALSE,            // Don't wait for all bits, any bit will do.
            portMAX_DELAY       // Wait indefinitely.
        );

        // Iterate through each bus to check if it's free and has a pending request
        uint8_t i;
        for (i = 0; i < I2C_BUS_COUNT; i++) {
            if (!bus_states[i].is_busy) {
                if (xQueueReceive(i2c_queues[i], &received_transaction, 0) == pdPASS) {
                    // Got a job, mark bus as busy and start it
                    bus_states[i].is_busy = true;
                    bus_states[i].current_transaction = received_transaction; // Copy struct
                    i2c_hw_start_transaction(i);
                }
            }
        }
    }
}

static void i2c_hw_start_transaction(
    uint8_t bus_index
) 
{
    i2c_bus_state_t* bus = &bus_states[bus_index];

    bus->state_machine = TX_REG_ADDRESS_MODE;
    bus->tx_index = 0;
    bus->rx_index = 0;
    bus->tx_byte_ctr = bus->current_transaction.data_len;
    bus->rx_byte_ctr = bus->current_transaction.data_len;

    *bus->hw_regs->UCBxI2CSA = bus->current_transaction.dev_addr;
    *bus->hw_regs->UCBxIFG &= ~(UCTXIFG0 | UCRXIFG0); // Clear flags
    *bus->hw_regs->UCBxIE = UCNACKIE | UCCLTOIE | UCTXIE; // Enable TX, NACK, Timeout IRQs
    *bus->hw_regs->UCBxCTLW0 |= UCTR | UCTXSTT; // Set as transmitter and send start
}

static void complete_transaction(
    uint8_t bus_index, 
    i2c_status_t status
) 
{
    i2c_bus_state_t* bus = &bus_states[bus_index];
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    *bus->hw_regs->UCBxIE = 0; // Disable all I2C interrupts for this bus

    // Store the result for the waiting task
    if (bus->current_transaction.result_status) {
        *bus->current_transaction.result_status = status;
    }

    // Wake up the original calling task
    if (bus->current_transaction.completion_sem) {
        xSemaphoreGiveFromISR(bus->current_transaction.completion_sem, &xHigherPriorityTaskWoken);
    }

    // Mark the bus as free for the manager task
    bus->is_busy = false;

    // Signal the manager task that this bus is now free and it should check
    // the queue again for any pending requests.
    xEventGroupSetBitsFromISR(i2c_event_group, (1 << (bus_index + 3)), &xHigherPriorityTaskWoken);


    // Yield if a higher priority task was woken
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void batch_write_i2c_buses(
    uint8_t device_addr, 
    uint8_t reg_addr, 
    uint8_t *data[3], 
    uint8_t data_len, 
    volatile i2c_status_t *statuses
)
{
    if (!data || !statuses) return;

    const int NUM_OPS = 3;
    SemaphoreHandle_t sem = xSemaphoreCreateCounting(NUM_OPS, 0);
    if (sem == NULL) return;

    i2c_write_async(CN28_B0_I2C, device_addr, reg_addr, data[0], data_len, sem, &statuses[0]);
    i2c_write_async(CN32_B1_I2C, device_addr, reg_addr, data[1], data_len, sem, &statuses[1]);
    i2c_write_async(CN42_B2_I2C, device_addr, reg_addr, data[2], data_len, sem, &statuses[2]);

    size_t i;
    for (i = 0; i < NUM_OPS; i++) {
        xSemaphoreTake(sem, pdMS_TO_TICKS(40)); // wait up to 40ms for each operation
    }
    vSemaphoreDelete(sem);  
}


void batch_read_i2c_buses(
    uint8_t device_addr, 
    uint8_t reg_addr, 
    uint8_t* data_b0, 
    uint8_t* data_b1, 
    uint8_t* data_b2, 
    uint8_t data_len, 
    volatile i2c_status_t* statuses
)
{
    if (!data_b0 || !data_b1 || !data_b2 || !statuses) return;

    const int NUM_OPS = 3;
    SemaphoreHandle_t sem = xSemaphoreCreateCounting(NUM_OPS, 0);
    if (sem == NULL) return;

    i2c_read_async(CN28_B0_I2C, device_addr, reg_addr, data_b0, data_len, sem, &statuses[0]);
    i2c_read_async(CN32_B1_I2C, device_addr, reg_addr, data_b1, data_len, sem, &statuses[1]);
    i2c_read_async(CN42_B2_I2C, device_addr, reg_addr, data_b2, data_len, sem, &statuses[2]);

    size_t i;
    for (i = 0; i < NUM_OPS; i++) {
        xSemaphoreTake(sem, pdMS_TO_TICKS(100));
    }
    vSemaphoreDelete(sem);
}

/* --- Common ISR handler --- */
#pragma FUNC_ALWAYS_INLINE(i2c_common_isr_handler)
static void i2c_common_isr_handler(
    uint8_t bus_index
) 
{
    i2c_bus_state_t* bus = &bus_states[bus_index];
    const i2c_hw_regs_t* hw = bus->hw_regs;

    switch (__even_in_range(*hw->UCBxIV, USCI_I2C_UCBIT9IFG)) {
        case USCI_NONE: break;
        case USCI_I2C_UCNACKIFG:
            *hw->UCBxCTLW0 |= UCTXSTP; // Send stop on NACK
            complete_transaction(bus_index, I2C_STATUS_ERROR_NACK);
            break;
        case USCI_I2C_UCCLTOIFG:
            *hw->UCBxCTLW0 |= UCTXSTP; // Send stop on Timeout
            complete_transaction(bus_index, I2C_STATUS_ERROR_TIMEOUT);
            break;
        case USCI_I2C_UCRXIFG0:
            if (bus->rx_byte_ctr > 0) {
                uint8_t rx_val = *hw->UCBxRXBUF;
                if (bus->current_transaction.read_data_ptr) {
                    bus->current_transaction.read_data_ptr[bus->rx_index++] = rx_val;
                }
                bus->rx_byte_ctr--;
            }
            if (bus->rx_byte_ctr == 1) {
                *hw->UCBxCTLW0 |= UCTXSTP; // Send stop condition before receiving the last byte
            } else if (bus->rx_byte_ctr == 0) {
                complete_transaction(bus_index, I2C_STATUS_SUCCESS);
            }
            break;
        case USCI_I2C_UCTXIFG0:
            switch (bus->state_machine) {
                case TX_REG_ADDRESS_MODE:
                    *hw->UCBxTXBUF = bus->current_transaction.reg_addr;
                    if (bus->current_transaction.operation == I2C_OP_READ) {
                        bus->state_machine = SWITCH_TO_RX_MODE;
                    } else { // Write operation
                        bus->state_machine = TX_DATA_MODE;
                    }
                    break;

                case SWITCH_TO_RX_MODE:
                    *hw->UCBxIE |= UCRXIE;
                    *hw->UCBxIE &= ~UCTXIE;
                    *hw->UCBxCTLW0 &= ~UCTR; // Switch to receiver
                    *hw->UCBxCTLW0 |= UCTXSTT; // Repeated start
                    bus->state_machine = RX_DATA_MODE;
                    // If we only need to read 1 byte, we need to send STOP right away
                    if (bus->rx_byte_ctr == 1) {
                         while(*hw->UCBxCTLW0 & UCTXSTT);
                         *hw->UCBxCTLW0 |= UCTXSTP;
                    }
                    break;

                case TX_DATA_MODE:
                    if (bus->tx_byte_ctr > 0) {
                        *hw->UCBxTXBUF = bus->current_transaction.buffer[bus->tx_index++];
                        bus->tx_byte_ctr--;
                    } else { // Done writing data
                        *hw->UCBxCTLW0 |= UCTXSTP; // Send stop condition
                        *hw->UCBxIE &= ~UCTXIE;    // Disable TX interrupt
                        bus->state_machine = IDLE_MODE;
                        complete_transaction(bus_index, I2C_STATUS_SUCCESS);
                    }
                    break;

                default: break;
            }
            break;
        default: break;
    }
}

/* --- ISR Vector Definitions --- */
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector = USCI_B0_VECTOR
__interrupt void USCI_B0_ISR(void)
#elif defined(__GNUC__)
void __attribute__ ((interrupt(USCI_B0_VECTOR))) USCI_B0_ISR (void)
#else
#error Compiler not supported!
#endif
{
    i2c_common_isr_handler(0);
}

#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector = USCI_B1_VECTOR
__interrupt void USCI_B1_ISR(void)
#elif defined(__GNUC__)
void __attribute__ ((interrupt(USCI_B1_VECTOR))) USCI_B1_ISR(void)
#else
#error Compiler not supported!
#endif
{
    i2c_common_isr_handler(1);
}

#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector = USCI_B2_VECTOR
__interrupt void USCI_B2_ISR(void)
#elif defined(__GNUC__)
void __attribute__ ((interrupt(USCI_B2_VECTOR))) USCI_B2_ISR(void)
#else
#error Compiler not supported!
#endif
{
    i2c_common_isr_handler(2);
}

