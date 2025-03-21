#include "dashboard.h"

SemaphoreHandle_t Dashboard::serialMutex = NULL;

Dashboard::Dashboard() : taskHandle(NULL) {}

Dashboard::~Dashboard() {
    if (taskHandle != NULL) {
        vTaskDelete(taskHandle);
    }
}

void Dashboard::initUart() {
    // Initialize UART0 (default Serial)
    Serial.begin(BAUD_RATE);
    Serial.println("Serial Initialized");
    delay(100); // Short delay to ensure serial is ready

    if (serialMutex == NULL) {
        serialMutex = xSemaphoreCreateMutex();
        if (serialMutex == NULL) {
            Serial.println("Failed to create serial mutex");
        }
    }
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
        if (xSemaphoreTake(serialMutex, portMAX_DELAY) == pdTRUE) {
            Serial.write("Dashboard Task Running\n", 23);
            // Serial.flush();
            // Release the mutex after printing
            xSemaphoreGive(serialMutex);
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
    }

    vTaskDelete(NULL);
}