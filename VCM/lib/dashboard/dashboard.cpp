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
    pinMode(4, INPUT); // Set GPIO 43 as input for the potentiometer (speed pedal)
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
            int potValue = analogRead(4); // Read the potentiometer value from GPIO 43(speed pedal)
            potValue = map(potValue, 0, 4095, 0, 100); // Map the value to a percentage (0-100%)
            // potValue = map(potValue, 0, 4095, 120, 0); // Map the value so 63% is 0mph and 58% is 120mph
            potValue = abs(20*(potValue - 61));
            // char buffer[16];
            // snprintf(buffer, sizeof(buffer), "<%d,60>\0", potValue); // Format the string with the potentiometer value
            // Serial.println(potValue); // Print the formatted string to Serial Monitor
            // SerialPort.write(buffer, strlen(buffer)); // Send the formatted string over Serial
            int batteryCharge = 75; // Replace with actual battery charge value
            // int speed = 60; // Replace with actual speed value
            
            SerialPort.print("<");
            SerialPort.print(batteryCharge); // Replace with actual battery charge value
            SerialPort.print(",");
            SerialPort.print(potValue); // Replace with actual speed value
            SerialPort.print(">\0"); // Send the formatted string over Serial
            SerialPort.flush(); // Ensure all data is sent
            // Release the mutex after printing
            xSemaphoreGive(serialMutex);
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
    }

    vTaskDelete(NULL);
}