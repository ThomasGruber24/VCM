#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include <string.h>

#define TXD_PIN (GPIO_NUM_16)  // Define the TX pin number (you can choose another pin if you need)
#define UART_PORT_NUM (UART_NUM_1)
#define BAUD_RATE (115200)
#define TX_BUFFER_SIZE (1024)

static const char *TAG = "uart_example";

void uart_init() {
    const uart_config_t uart_config = {
        .baud_rate = BAUD_RATE,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE
    };

    // Configure UART parameters
    ESP_ERROR_CHECK(uart_param_config(UART_PORT_NUM, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(UART_PORT_NUM, TXD_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
    ESP_ERROR_CHECK(uart_driver_install(UART_PORT_NUM, TX_BUFFER_SIZE, 0, 0, NULL, 0));
}

void send_data() {
    const char *data = "<50,50>";
    while (1) {
        int len = uart_write_bytes(UART_PORT_NUM, data, strlen(data));
        if (len < 0) {
            ESP_LOGE(TAG, "UART send failed");
        } else {
            ESP_LOGI(TAG, "Sent: %s", data);
        }
        vTaskDelay(pdMS_TO_TICKS(1000)); // Send data every second
    }
}

void app_main() {
    uart_init();
    xTaskCreate(send_data, "uart_send_task", 1024, NULL, configMAX_PRIORITIES - 1, NULL);
}
