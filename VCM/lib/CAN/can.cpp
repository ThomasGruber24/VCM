#include "can.h"

// SemaphoreHandle_t Can::serialMutex = NULL;

Can::Can(QueueHandle_t queue) : taskHandle(NULL), rxQueue(queue) {}

Can::~Can() {
    if (taskHandle != NULL) {
        vTaskDelete(taskHandle);
    }
}

void Can::startTask() {
    xTaskCreate(
        taskFunction,       // Task function
        "Dashboard Task",   // Task name
        TASK_STACK_SIZE,    // Stack size
        this,               // Task parameters
        TASK_PRIORITY,      // Task priority
        &taskHandle         // Task handle
    );
}

void Can::taskFunction(void *pvParameters) {
    Can *can = static_cast<Can*>(pvParameters);  // Convert void* to Can*
    can->canInit();

    while (true) {
        static uint32_t lastStamp = 0;
        // uint32_t currentStamp = millis();

        // if (currentStamp - lastStamp > 1000) {   // Sends OBD2 request every second
        // lastStamp = currentStamp;

        // Use `can->` to access instance members
        can->txFrame = can->createPacket(0x7DF, 0x01, 0x0C, 0xAA, 0XAA);

        if (ESP32Can.writeFrame(can->txFrame)) {  // Request engine RPM data
            Serial.printf("Requesting data ... \n");
        } else {
            Serial.printf("Failed to send frame \n");
        }
        // }

        // Use `can->` for `rxFrame`
        if (ESP32Can.readFrame(can->rxFrame, 1000)) {
            Serial.printf("Received frame: %03X  \r\n", can->rxFrame.identifier);

            // Send frame to queue to 
            if (xQueueSend(can->rxQueue, &can->rxFrame, portMAX_DELAY) == pdTRUE) {
                Serial.println("CAN frame added to queue.");
            } else {
                Serial.println("Failed to add CAN frame to queue!");
            }
            // if (can->rxFrame.identifier == 0x7E8) {   // Standard OBD2 response ID
            //     Serial.printf("Data Received \n");

            //     int rpm = ((can->rxFrame.data[3] * 256) + can->rxFrame.data[4]) / 4;
            //     Serial.printf("Engine RPM: %d \n", rpm);

            //     if (rpm > 600) {
            //         // rgbLedWrite(38, 60, 0, 0);
            //     } else {
            //         // rgbLedWrite(38, 0, 0, 0);
            //     }
            // }
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }

    vTaskDelete(NULL);
}

CanFrame Can::createPacket(uint32_t frameID, uint8_t mode, uint8_t PID, uint8_t dataByte1, uint8_t dataByte2) {
    CanFrame packet = { 0 };
    packet.identifier = frameID;    // Default OBD2 address
    packet.extd = 0;                // Standard frame
    packet.data_length_code = 8;
    packet.data[0] = 2;
    packet.data[1] = mode;          // Show current data
    packet.data[2] = PID;
    packet.data[3] = dataByte1;     // Best to use 0xAA (0b10101010) instead of 0
    packet.data[4] = dataByte2;     // CAN works better this way as it needs
    packet.data[5] = 0;             // to avoid bit-stuffing
    packet.data[6] = 0;
    packet.data[7] = 0;
    return packet;                  // timeout is 1ms
}

void Can::canInit() {
    // Set the pins
    ESP32Can.setPins (CAN_TX, CAN_RX);

    ESP32Can.setRxQueueSize(5);
    ESP32Can.setTxQueueSize(5);

    ESP32Can.setSpeed(ESP32Can.convertSpeed(500));

    if (ESP32Can.begin()) {

        Serial.println ("CAN initialized");

    }
    else {

        Serial.println ("CAN failure");

    }
}