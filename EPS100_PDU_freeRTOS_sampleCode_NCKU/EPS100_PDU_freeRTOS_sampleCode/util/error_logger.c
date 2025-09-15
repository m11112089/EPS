#include "error_logger.h"


extern int printk(const char *fmt, ...);

// --- Configuration ---
#define LOG_BUFFER_SIZE 64 // Store up to 64 error entries.

// --- Persistent variables stored in FRAM ---
// Use the TI compiler pragma to place these variables in persistent memory.
#pragma PERSISTENT(g_error_log_buffer)
ErrorLogEntry_t g_error_log_buffer[LOG_BUFFER_SIZE] = {0};

#pragma PERSISTENT(g_log_write_index)
uint16_t g_log_write_index = 0;

#pragma PERSISTENT(g_log_entry_count)
uint32_t g_log_entry_count = 0; // Use 32-bit to track total count for longer.

const char* const g_error_string_map[ERR_MAX_CODE] = {
    [ERR_NONE]                      = "No Err.",
    [ERR_SYS_POWER_ON_RESET]        = "Sys. POR",
    [ERR_SYS_SW_RESET]              = "Sys. SWR",
    [ERR_SYS_EXT_WDT]               = "Sys. Ext. WDT",
    [ERR_UART_UNKNOWN]              = "UART Unknown",
    [ERR_UART_TIMEOUT]              = "UART Timeout",
    [ERR_UART_FRAMING]              = "UART Framing",
    [ERR_UART_MAX_PAYLOAD_EXCEEDED] = "UART Max Payload Exceeded",
    [ERR_UART_CHECKSUM]             = "UART Wrong Checksum",
    [ERR_I2C_NACK]                  = "I2C NACK",
    [ERR_SPI_MODE_FAULT]            = "SPI Mode Fault",
    [ERR_ADC_CONV_TIMEOUT]          = "ADC Conversion Timeout",
    [ERR_TIMER_CONFIG_INVALID]      = "Timer Invalid Configuration",
    [ERR_GPIO_ISR_UNHANDLED]        = "Unhandled GPIO Interrupt",
    [ERR_SENSOR_SELF_TEST_FAILED]   = "External Sensor Self-Test Failed",
    [ERR_MOTOR_OVERCURRENT]         = "External Motor Overcurrent",
    [ERR_EEPROM_WRITE_VERIFY_FAILED]= "External EEPROM Verify Failed",
    [ERR_APP_INVALID_STATE]         = "App. Invalid State",
    [ERR_APP_CMD_UNKNOWN]           = "App. Unknown Command",
    [ERR_APP_CALIBRATION_FAILED]    = "App. Calibration Failed",
};


static void prv_log_error_core(
    ErrorCode_t code, 
    uint16_t param, 
    TickType_t current_tick
)
{
    g_error_log_buffer[g_log_write_index].timestamp = current_tick;
    g_error_log_buffer[g_log_write_index].code = code;
    g_error_log_buffer[g_log_write_index].param = param;

    // Advance the index for the circular buffer
    g_log_write_index = (g_log_write_index + 1) % LOG_BUFFER_SIZE;

    // Increment total count
    g_log_entry_count++;
}


void error_logger_init(void)
{
    /* Reset counter before start logging  */
    g_log_write_index = 0;
    g_log_entry_count = 0;

    /* This function intends to be called before the scheduler starts, so no
       critical section is needed. Check the System Reset Interrupt Vector 
       register to find the cause of the last reset. */
    switch (__even_in_range(SYSRSTIV, SYSRSTIV_WDTTO)) {
        case SYSRSTIV_NONE:       // No reset pending
            /* Log a normal power-on event. This is useful to see if the device
               was power-cycled vs. reset by a fault. */
            if (g_log_entry_count == 0) { 
                // Only log on the very first boot
                prv_log_error_core(ERR_SYS_POWER_ON_RESET, 0, 0);
            }
            break;
        case SYSRSTIV_DOPOR:      // Software POR
            prv_log_error_core(ERR_SYS_SW_RESET, 0, 0);
            break;
        case SYSRSTIV_RSTNMI:     // RST/NMI pin
            prv_log_error_core(ERR_SYS_EXT_WDT, 0, 0);
            break;
        // Add other cases for different reset sources if needed
        default:
            break;
    }
}

void log_error(ErrorCode_t code, uint16_t param)
{
    taskENTER_CRITICAL();
    {
        prv_log_error_core(code, param, xTaskGetTickCount());
    }
    taskEXIT_CRITICAL();
}

BaseType_t log_error_from_isr(ErrorCode_t code, uint16_t param)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    UBaseType_t uxSavedInterruptStatus;

    // taskENTER_CRITICAL_FROM_ISR() is the correct way to create a critical
    // section inside an ISR in FreeRTOS.
    uxSavedInterruptStatus = taskENTER_CRITICAL_FROM_ISR();
    {
        prv_log_error_core(code, param, xTaskGetTickCountFromISR());
    }
    taskEXIT_CRITICAL_FROM_ISR(uxSavedInterruptStatus);

    // This logging function itself doesn't wake any tasks,
    // so we can typically return pdFALSE.
    return xHigherPriorityTaskWoken;
}

void print_error_log(void)
{
    uint16_t read_index;
    uint32_t count_snapshot;
    uint16_t num_to_print;
    uint16_t write_idx_snapshot;

    // Enter a critical section briefly to get a consistent snapshot
    // of the buffer state. This prevents new logs from corrupting our view
    // while we are preparing to print.
    taskENTER_CRITICAL();
    {
        count_snapshot = g_log_entry_count;
        write_idx_snapshot = g_log_write_index;
    }
    taskEXIT_CRITICAL();


    printk(KERN_INFO "--- Start of Error Log Dump ---\n");
    printk(KERN_INFO "Total Entries Logged: %lu, Current Write Index: %u\n", count_snapshot, write_idx_snapshot);

    if (count_snapshot == 0) {
        printk(KERN_INFO "Log buffer is empty.\n");
        printk(KERN_INFO "--- End of Error Log Dump ---\n");
        return;
    }

    if (count_snapshot < LOG_BUFFER_SIZE) {
        // Buffer has not wrapped around yet
        read_index = 0;
        num_to_print = (uint16_t)count_snapshot;
    } else {
        // Buffer has wrapped around, the write index points to the oldest entry
        read_index = write_idx_snapshot;
        num_to_print = LOG_BUFFER_SIZE;
    }

    // Now, print the logs. This part is slow, so it's done outside the critical section.
    uint16_t i;
    for ( i = 0; i < num_to_print; i++) {
        // It's possible a new log overwrites an old entry we are about to print.
        // This is a small race condition, but acceptable for a debug tool.
        // To be 100% safe, you could copy the entire buffer to SRAM first.
        // Given the 8KB SRAM constraint, printing directly is a good trade-off.
        const ErrorLogEntry_t* entry = &g_error_log_buffer[read_index];

        const char* msg = "Unknown Error Code";
        if (entry->code < ERR_MAX_CODE && g_error_string_map[entry->code] != NULL) {
            msg = g_error_string_map[entry->code];
        }

        printk(KERN_WARNING "Log[%u]: T=%lu, Code=%u (%s), Param=0x%04X\n",
               i,
               (unsigned long)entry->timestamp,
               entry->code,
               msg,
               entry->param);

        read_index = (read_index + 1) % LOG_BUFFER_SIZE;
    }
    printk(KERN_INFO "--- End of Error Log Dump ---\n");
}
