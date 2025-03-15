#include "bms.h"
#include "driver/twai.h"  // ESP32 native CAN driver

#define CAN_TX 16
#define CAN_RX 17



/******************************************
Below we have our constructor and destructor
these allow us to initialize the taskhandle
or delete the task if running
*******************************************/
BMS::BMS() : taskHandle(NULL) {}

BMS::~BMS() {
    if (taskHandle != NULL) {
        vTaskDelete(taskHandle);
    }
}

/******************************************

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

// Initialize the ESP32 CAN (TWAI) driver
void BMS::initializeCAN() {
    twai_general_config_t g_config = TWAI_GENERAL_CONFIG_DEFAULT((gpio_num_t)CAN_TX, (gpio_num_t)CAN_RX, TWAI_MODE_NORMAL);
    twai_timing_config_t t_config = TWAI_TIMING_CONFIG_500KBITS(); // Set baud rate to 500 kbps
    twai_filter_config_t f_config = TWAI_FILTER_CONFIG_ACCEPT_ALL(); // Accept all messages

    if (twai_driver_install(&g_config, &t_config, &f_config) == ESP_OK &&
        twai_start() == ESP_OK) {
        Serial.println("CAN initialized successfully.");
    } else {
        Serial.println("CAN initialization failed!");
    }
}

// Read a CAN message
void BMS::readCANData() {
    twai_message_t rxMessage;
    if (twai_receive(&rxMessage, pdMS_TO_TICKS(1000)) == ESP_OK) {
        Serial.printf("Received CAN frame: ID = 0x%03X\n", rxMessage.identifier);
        parseCANMessage(rxMessage);
    }
}

// Parse received CAN messages
void BMS::parseCANMessage(const twai_message_t &frame) {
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

// Getter functions
float BMS::getPackVoltage() { return packVoltage; }
float BMS::getPackCurrent() { return packCurrent; }
uint8_t BMS::getStateOfCharge() { return stateOfCharge; }
