#include <ESP32-TWAI-CAN.hpp>
#include "bms.h"

#define CAN_TX 16
#define CAN_RX 17


/*************************
Here is our constructor and destructor.
What this does is it will initialize

**************************/
BMS::BMS() : taskHandle(NULL) {}

BMS::~BMS() {
    if (taskHandle != NULL) {
        vTaskDelete(taskHandle);
    }
}

void BMS::startTask() {
    xTaskCreate(
        taskFunction,
        "BMS Task",
        TASK_STACK_SIZE,
        this,
        TASK_PRIORITY,
        &taskHandle
    );
}

void BMS::taskFunction(void *pvParameters) {
    BMS *bms = static_cast<BMS*>(pvParameters);
    while (true) {
        bms->readCANData();
        vTaskDelay(pdMS_TO_TICKS(500));
    }
    vTaskDelete(NULL);
}

void BMS::initializeCAN() {
    ESP32Can.setPins(CAN_TX, CAN_RX);
    ESP32Can.setRxQueueSize(10);
    ESP32Can.setTxQueueSize(10);
    ESP32Can.setSpeed(ESP32Can.convertSpeed(500));

    if (ESP32Can.begin()) {
        Serial.println("CAN initialized successfully.");
    } else {
        Serial.println("CAN initialization failed!");
    }
}

void BMS::readCANData() {
    CanFrame rxFrame;
    if (ESP32Can.readFrame(rxFrame, 1000)) {
        Serial.printf("Received CAN frame: ID = 0x%03X\n", rxFrame.identifier);
        parseCANMessage(rxFrame);
    }
}

void BMS::parseCANMessage(const CanFrame &frame) {
    switch (frame.identifier) {
        case 0x6B0: // Example: Pack Voltage
            packVoltage = (frame.data[0] << 8 | frame.data[1]) * 0.1; // Convert to Volts
            Serial.printf("Pack Voltage: %.1f V\n", packVoltage);
            break;
        case 0x6B1: // Example: Pack Current
            packCurrent = (frame.data[0] << 8 | frame.data[1]) * 0.1;
            Serial.printf("Pack Current: %.1f A\n", packCurrent);
            break;
        case 0x6B2: // Example: State of Charge
            stateOfCharge = frame.data[0];
            Serial.printf("State of Charge: %d%%\n", stateOfCharge);
            break;
        default:
            Serial.println("Unknown CAN message received.");
            break;
    }
}

float BMS::getPackVoltage() { return packVoltage; }
float BMS::getPackCurrent() { return packCurrent; }
uint8_t BMS::getStateOfCharge() { return stateOfCharge; }
