#include <Arduino.h>
#include <SPI.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

#include "dashboard.h"
#include "imd.h" 
#include "inverter.h"
#include "can.h"

// Queue Handles
QueueHandle_t canQueue;
QueueHandle_t errorQueue;
QueueHandle_t uartQueue;

// Initialize task classes
Dashboard dashboard;
//Imd imd;
// Inverter inverter;

struct CANMessage {
    unsigned long id;
    uint8_t len;
    uint8_t data[8];
};

struct DashMessage {
    uint8_t source;
    String message;
};


/******************************************
 * setup
 * @brief Initializes the CAN bus and tasks
 ******************************************/
void setup() {
    dashboard.initUart();

    canQueue = xQueueCreate(10, sizeof(CanFrame));
    // dashQueue = xQueueCreate(5, sizeof(DashMessage));
    // uartQueue = xQueueCreate(5, sizeof(DashMessage));
    if (canQueue == NULL) {
        Serial.println("Failed to create CAN queue!");
        return;
    } else {
        Serial.println("CAN queue created successfully!");
    }

    Can can(canQueue);

    
    dashboard.startTask();

    can.startTask();

    //imd.startTask();

    // inverter.startTask();
}

/******************************************
 * loop
 * @brief Main loop that does nothing
 ******************************************/
void loop() {
    // vTaskDelay(portMAX_DELAY);
    CanFrame receivedFrame;
    if (xQueueReceive(canQueue, &receivedFrame, pdMS_TO_TICKS(500)) == pdTRUE) {
        Serial.printf("Processing CAN frame: %03X\n", receivedFrame.identifier);
    }
}