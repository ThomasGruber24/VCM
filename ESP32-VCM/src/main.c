#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "esp_log.h"

#define TXD_PIN (GPIO_NUM_17)  // Define your TX pin number
#define RXD_PIN (GPIO_NUM_16)  // Define your RX pin number if needed

#define UART_NUM UART_NUM_1    // Use UART1 for this example

void app_main(void) {
    const char *data = "<50,50>";
    const int uart_buffer_size = (1024 * 2);

    // Configure UART parameters
    uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE
    };

    // Install UART driver using the defined buffer size
    uart_driver_install(UART_NUM, uart_buffer_size, uart_buffer_size, 0, NULL, 0);
    uart_param_config(UART_NUM, &uart_config);
    uart_set_pin(UART_NUM, TXD_PIN, RXD_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

    while (1) {
        // Send data
        int len = uart_write_bytes(UART_NUM, data, strlen(data));
        if (len > 0) {
            ESP_LOGI("UART", "Sent data: %s", data);
        } else {
            ESP_LOGE("UART", "Failed to send data");
        }

        // Wait for a while before sending the data again
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}
