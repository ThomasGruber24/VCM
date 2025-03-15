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

/*****************************************
Creates a FreeRTOS task "BMS Task" Then
continously calls taskFunction() to read
CAN data
*****************************************/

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

/*****************************************
Runs in a 500ms continous loop
Calls readCANData for new messages
Delays for 500ms between loops to avoid CPU overload
*****************************************/

void BMS::taskFunction(void *pvParameters) {
    BMS *bms = static_cast<BMS*>(pvParameters);
    while (true) {
        bms->readCANData();
        vTaskDelay(pdMS_TO_TICKS(500));
    }
    vTaskDelete(NULL);
}

/*****************************************
Configures CAN then Sets TX = GPIO16 and RX to GPIO 17
Initiates TWAI_MODE_NORMAL which is the standard two-wire CAN mode
Sets CAN speed to 500kbps
Uses TWAI filter to accept all can messages
This can be custimezed for specific message IDs
Installs and starts CAN Driver
*****************************************/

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

/*****************************************
This is going to store recieved data and then reads from CAN bus
If the message is recieved, the ID prints and is sent to parseCANMessage
*****************************************/

// Read a CAN message
void BMS::readCANData() {
    twai_message_t rxMessage;
    if (twai_receive(&rxMessage, pdMS_TO_TICKS(1000)) == ESP_OK) {
        Serial.printf("Received CAN frame: ID = 0x%03X\n", rxMessage.identifier);
        parseCANMessage(rxMessage);
    }
}

/*****************************************
Here we extract and decode the data to handle different CAN message IDs
Then we print this to the Serial Monitor
*****************************************/

// Parse received CAN messages
void BMS::parseCANMessage(const twai_message_t &frame) {
    switch (frame.identifier) {

        // Pack Stats
        
 case 0x001: {  // Pack Instantaneous Voltage and Current
                float packVoltage = ((frame.data[0] << 8) | frame.data[1]) * 0.1;  // Convert to Volts
                float packCurrent = ((frame.data[2] << 8) | frame.data[3]) * 0.1;  // Convert to Amps
                float packAmpHours = ((frame.data[4] << 8) | frame.data[5]) * 0.1; // Amp-hour capacity

                Serial.printf("Pack Voltage: %.1f V\n", packVoltage);
                Serial.printf("Pack Current: %.1f A\n", packCurrent);
                Serial.printf("Pack Amp-hours: %.1f Ah\n", packAmpHours);
                break;
            }
            
            case 0x002: {  // Failsafe & DTC Flags
                uint16_t dtcFlags1 = (frame.data[1] << 8) | frame.data[2];
                uint16_t dtcFlags2 = (frame.data[3] << 8) | frame.data[4];
                float currentLimit = frame.data[5] * 0.1;  // Convert to Amps

                Serial.printf("DTC Flags #1: 0x%04X\n", dtcFlags1);
                Serial.printf("DTC Flags #2: 0x%04X\n", dtcFlags2);
                Serial.printf("Current Limit: %.1f A\n", currentLimit);
                break;
            }

            case 0x003: {  // MPE State
                uint8_t mpeState = frame.data[0];
                Serial.printf("MPE State: %d\n", mpeState);
                break;
            }

            case 0x004: {  // High and Low Cell Voltages
                float highCellVoltage = frame.data[0] * 0.001;  // Convert mV to V
                float lowCellVoltage = frame.data[1] * 0.001;   // Convert mV to V

                Serial.printf("High Cell Voltage: %.3f V\n", highCellVoltage);
                Serial.printf("Low Cell Voltage: %.3f V\n", lowCellVoltage);
                break;
            }

            case 0x005: {  // Constant Value
                uint8_t constantValue = frame.data[0];
                Serial.printf("Constant Value: %d\n", constantValue);
                break;
            }

            case 0x202: {  // Dynamic Charge Limits
                float packDCL = frame.data[0] * 0.1;  // Convert to Amps
                float packCCL = frame.data[1] * 0.1;  // Convert to Amps

                Serial.printf("Pack DCL: %.1f A\n", packDCL);
                Serial.printf("Pack CCL: %.1f A\n", packCCL);
                break;
            }

            case 0x355: {  // Pack SOC, Health, and Temperature
                uint8_t packSOC = frame.data[0];  // 0-100%
                uint8_t packHealth = frame.data[1];  // 0-100%

                Serial.printf("Pack SOC: %d%%\n", packSOC);
                Serial.printf("Pack Health: %d%%\n", packHealth);
                break;
            }

        case 0x006: {  // Pack Charge/Discharge Limits
                float packDCL = frame.data[0] * 0.1;  
                float packCCL = frame.data[1] * 0.1;  
                float packCurrent = ((frame.data[2] << 8) | frame.data[3]) * 0.1;  
                float avgCurrent = ((frame.data[4] << 8) | frame.data[5]) * 0.1;  

                Serial.printf("Pack DCL: %.1f A\n", packDCL);
                Serial.printf("Pack CCL: %.1f A\n", packCCL);
                Serial.printf("Pack Current: %.1f A\n", packCurrent);
                Serial.printf("Average Current: %.1f A\n", avgCurrent);
                break;
            }

            case 0x351: {  // Maximum and Minimum Pack Voltage
                float maxPackVoltage = ((frame.data[0] << 8) | frame.data[1]) * 0.001;  
                float packDCL = frame.data[2] * 0.1;
                float minPackVoltage = ((frame.data[3] << 8) | frame.data[4]) * 0.001;  

                Serial.printf("Max Pack Voltage: %.3f V\n", maxPackVoltage);
                Serial.printf("Pack DCL: %.1f A\n", packDCL);
                Serial.printf("Min Pack Voltage: %.3f V\n", minPackVoltage);
                break;
            }

            case 0x1806E7F4: {  // Maximum Pack Voltage + Custom Flag
                float maxPackVoltage = ((frame.data[0] << 8) | frame.data[1]) * 0.001;
                uint8_t customFlag = frame.data[2];

                Serial.printf("Max Pack Voltage: %.3f V\n", maxPackVoltage);
                Serial.printf("Custom Flag: %d\n", customFlag);
                break;
            }

            case 0x1806E5F4: {  // Maximum Cell Voltage + Custom Flag
                float maxCellVoltage = ((frame.data[0] << 8) | frame.data[1]) * 0.001;
                uint8_t customFlag = frame.data[2];

                Serial.printf("Max Cell Voltage: %.3f V\n", maxCellVoltage);
                Serial.printf("Custom Flag: %d\n", customFlag);
                break;
            }

            case 0x1806E9F4: {  // Maximum Cell Voltage + Custom Flag (Duplicate but included for logging)
                float maxCellVoltage = ((frame.data[0] << 8) | frame.data[1]) * 0.001;
                uint8_t customFlag = frame.data[2];

                Serial.printf("Max Cell Voltage: %.3f V\n", maxCellVoltage);
                Serial.printf("Custom Flag: %d\n", customFlag);
                break;
            }

            case 0x18FF50E5: {  // Blank Message (Log presence)
                Serial.println("Received Blank CAN Message.");
                break;
            }



        // Fault Codes

        case 0x0A1E:
            Serial.println("Fault: Internal Communication Fault");
            break;
        case 0x0A00:
            Serial.println("Fault: Internal Conversion Fault");
            break;
        case 0x0A80:
            Serial.println("Fault: Weak Cell Fault");
            break;
        case 0x0AFA:
            Serial.println("Fault: Low Cell Voltage Fault");
            break;
        case 0x0A04:
            Serial.println("Fault: Open Wiring Fault");
            break;
        case 0x0AC0:
            Serial.println("Fault: Current Sensor Fault");
            break;
        case 0x0A01:
            Serial.println("Fault: Pack Voltage Sensor Fault");
            break;
        case 0x0A02:
            Serial.println("Fault: Weak Pack Fault");
            break;
        case 0x0A03:
            Serial.println("Fault: Voltage Redundancy Fault");
            break;
        case 0x0A81:
            Serial.println("Fault: Fan Monitor Fault");
            break;
        case 0x0A9C:
            Serial.println("Fault: Thermistor Fault");
            break;
        case 0x100:
            Serial.println("Fault: CANBUS Communications Fault");
            break;
        case 0x0560:
            Serial.println("Fault: Always-On Supply Fault");
            break;
        case 0x0AA6:
            Serial.println("Fault: High Voltage Isolation Fault");
            break;
        case 0x0A05:
            Serial.println("Fault: 12V Power Supply Fault");
            break;
        case 0x0AA6:
            Serial.println("Fault: Charge Limit Enforcement Fault");
            break;
        case 0x0A07:
            Serial.println("Fault: Discharge Limit Enforcement Fault");
            break;
        case 0x0A08:
            Serial.println("Fault: Charger Safety Relay Fault");
            break;
        case 0x0A09:
            Serial.println("Fault: Internal Memory Fault");
            break;
        case 0x0A0A:
            Serial.println("Fault: Internal Thermistor Fault");
            break;
        case 0x0A0B:
            Serial.println("Fault: Internal Logic Fault");
            break;

        // Unknown Code

         default:
            Serial.println("Unknown CAN message received.");
            break;

    }
}

/*****************************************
Here we allow for other parts of the ESP32
to have access to this information
*****************************************/

// Getter functions
float BMS::getPackVoltage() { return packVoltage; }
float BMS::getPackCurrent() { return packCurrent; }
uint8_t BMS::getStateOfCharge() { return stateOfCharge; }



/*****************************************
ALL ERROR CODES
(P0A1E) Internal Communication Fault
(P0A00) Internal Conversion Fault
(P0A80) Weak Cell Fault
(P0AFA) Low Cell Voltage Fault
(P0A04) Open Wiring Fault
(P0AC0) Current Sensor Fault
(P0A01) Pack Voltage Sensor Fault
(P0A02) Weak Pack Fault
(P0A03) Voltage Redundancy Fault
(P0A81) Fan Monitor Fault
(P0A9C) Thermistor Fault
(U0100) CANBUS Communications Fault
(P0560) Always-On Supply Fault
(P0AA6) High Voltage Isolation Fault
(P0A05) 12v Power Supply Fault
(P0A06) Charge Limit Enforcement Fault
(P0A07) Discharge Limit Enforcement Fault
(P0A08) Charger Safety Relay Fault
(P0A09) Internal Memory Fault
(P0A0A) Internal Thermistor Fault
(P0A0B) Internal Logic Fault
*****************************************/
