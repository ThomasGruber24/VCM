#include "dashboard.h"

Dashboard::Dashboard() : taskHandle(NULL) {}

Dashboard::~Dashboard() {
    if (taskHandle != NULL) {
        vTaskDelete(taskHandle);
    }
}

void Dashboard::initUart() {
    const uart_config_t uart_config = {
        .baud_rate = BAUD_RATE,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE
    };
    uart_param_config(UART_NUM, &uart_config);
    uart_set_pin(UART_NUM, TX_PIN, RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    uart_driver_install(UART_NUM, 1024 * 2, 0, 0, NULL, 0);
    // Serial.begin(BAUD_RATE);
}

void Dashboard::startTask() {
    xTaskCreate(
        taskFunction,       // Task function
        "Dashboard Task",   // Task name
        TASK_STACK_SIZE,    // Stack size
        this,               // Task parameters
        TASK_PRIORITY,      // Task priority
        &taskHandle         // Task handle
    );
}

void Dashboard::taskFunction(void *pvParameters) {
    Dashboard *dashboard = static_cast<Dashboard*>(pvParameters);
    while (true) {
        if (xSemaphoreTake(dashboard->dataSemaphore, portMAX_DELAY) == pdTRUE) {
            // Process the received data and send it to the dashboard
            dashboard->sendDataToDashboard();
            xSemaphoreGive(dashboard->dataSemaphore);
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
    }

    vTaskDelete(NULL);
}