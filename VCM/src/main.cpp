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
Can can;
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
    // canQueue = xQueueCreate(10, sizeof(CANMessage));
    // dashQueue = xQueueCreate(5, sizeof(DashMessage));
    // uartQueue = xQueueCreate(5, sizeof(DashMessage));
    
    dashboard.initUart();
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
    vTaskDelay(portMAX_DELAY);
}