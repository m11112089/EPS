#include "source/taskConsole.h"


SemaphoreHandle_t xRingBufferMutex = NULL;

void taskConsole(void *pvParameters) {

    char str = 0;
//    memset(str, '\0', sizeof(str));
    size_t read_length = 0;

    xRingBufferMutex = xSemaphoreCreateMutex();
    configASSERT(xRingBufferMutex != NULL);
//    xSemaphoreGive(xRingBufferMutex);

    while (1) {
        // Send printk data via UART
        read_length = ring_buffer_read(&str, RING_BUFFER_SIZE);
//        if (read_length != 0) {
//            uart_send_str(str);
//            memset(str, '\0', sizeof(str));
//        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

