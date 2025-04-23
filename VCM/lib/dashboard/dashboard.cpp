#include "dashboard.h"

SemaphoreHandle_t Dashboard::serialMutex = NULL;

// Define the hardware serial port and pins
HardwareSerial SerialPort(1); // Use Serial1 (or another available hardware serial port)
// #define TX_PIN 19             // Replace with your desired TX pin
// #define RX_PIN 20             // Replace with your desired RX pin

Dashboard::Dashboard() : taskHandle(NULL) {}

Dashboard::~Dashboard() {
    if (taskHandle != NULL) {
        vTaskDelete(taskHandle);
    }
}

void Dashboard::initUart() {
    // Initialize UART on specified TX and RX pins
    SerialPort.begin(BAUD_RATE, SERIAL_8N1, RX_PIN, TX_PIN);
    SerialPort.println("Serial Initialized");
    delay(100); // Short stopping delay to ensure serial is ready

    if (serialMutex == NULL) {
        serialMutex = xSemaphoreCreateMutex();
        if (serialMutex == NULL) {
            SerialPort.println("Failed to create serial mutex");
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
            SerialPort.write("<60,60>\0", 8);
            // Release the mutex after printing
            xSemaphoreGive(serialMutex);
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
    }

    vTaskDelete(NULL);
}