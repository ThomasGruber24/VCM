#include <Arduino.h>
#include <SPI.h>
#include <mcp_can.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

#define CAN0_INT 4  // Interrupt pin for MCP2515
#define SPI_CS_PIN 5 // Chip Select pin for MCP2515

MCP_CAN CAN0(SPI_CS_PIN);

// Queue Handles
QueueHandle_t canQueue;
QueueHandle_t errorQueue;
QueueHandle_t uartQueue;

struct CANMessage {
    unsigned long id;
    uint8_t len;
    uint8_t data[8];
};

struct ErrorMessage {
    uint8_t source;
    String message;
};

void CANReceiveTask(void *pvParameters) {
    while (1) {
        if (!digitalRead(CAN0_INT)) {  // Check if MCP2515 has data
            CANMessage msg;
            unsigned long canId;
            if (CAN0.readMsgBuf(&canId, &msg.len, msg.data) == CAN_OK) {
                msg.id = canId;
                xQueueSend(canQueue, &msg, portMAX_DELAY);
            }
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

/******************************************
 * IMDTask
 * @brief Task that checks for IMD faults 
 * Warning: 500 V/Ohm
 * Error: 100 V/Ohm
 * @param pvParameters: Unused
 ******************************************/
void IMDTask(void *pvParameters) {
    while (1) {
        CANMessage msg;
        if (xQueueReceive(canQueue, &msg, portMAX_DELAY) == pdTRUE) {
            if (msg.id == 0x123) {  // Example IMD CAN ID
                ErrorMessage error;
                error.source = 1; // IMD Source ID
                error.message = "IMD Fault Detected";
                xQueueSend(errorQueue, &error, portMAX_DELAY);
            }
        }
    }
}

void ErrorHandlingTask(void *pvParameters) {
    while (1) {
        ErrorMessage error;
        if (xQueueReceive(errorQueue, &error, portMAX_DELAY) == pdTRUE) {
            Serial.println("Error from source " + String(error.source) + ": " + error.message);
            xQueueSend(uartQueue, &error, portMAX_DELAY);
        }
    }
}

void UARTCommunicationTask(void *pvParameters) {
    while (1) {
        ErrorMessage error;
        if (xQueueReceive(uartQueue, &error, portMAX_DELAY) == pdTRUE) {
            Serial1.println("<" + error.speed+","+error.charge+">");
        }
    }
}

/******************************************
 * setup
 * @brief Initializes the CAN bus and tasks
 ******************************************/
void setup() {
    Serial.begin(115200);
    
    while (CAN0.begin(MCP_ANY, CAN_500KBPS, MCP_8MHZ) != CAN_OK) {
        Serial.println("CAN BUS init failed");
        delay(100);
    }
    Serial.println("CAN BUS init OK");
    CAN0.setMode(MCP_NORMAL);
    pinMode(CAN0_INT, INPUT);
    
    canQueue = xQueueCreate(10, sizeof(CANMessage));
    errorQueue = xQueueCreate(5, sizeof(ErrorMessage));
    uartQueue = xQueueCreate(5, sizeof(ErrorMessage));
    
    xTaskCreate(CANReceiveTask, "CAN Receive", 4096, NULL, 2, NULL);
    xTaskCreate(IMDTask, "IMD Task", 4096, NULL, 2, NULL);
    xTaskCreate(ErrorHandlingTask, "Error Handling", 4096, NULL, 1, NULL);
    xTaskCreate(UARTCommunicationTask, "UART Comms", 4096, NULL, 1, NULL);
}

/******************************************
 * loop
 * @brief Main loop that does nothing
 ******************************************/
void loop() {
    vTaskDelay(portMAX_DELAY);
}