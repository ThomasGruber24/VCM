#ifndef BMS_H
#define BMS_H

#include "driver/twai.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include <Arduino.h>

#define TASK_STACK_SIZE 4096
#define TASK_PRIORITY 1

class BMS {
public:
    BMS(QueueHandle_t queue);  // Constructor takes queue
    ~BMS();

    void startTask();
    void initializeCAN(); // Optional if CAN is handled elsewhere

    float getPackVoltage();
    float getPackCurrent();
    uint8_t getStateOfCharge();

private:
    static void taskFunction(void *pvParameters);
    void readCANData();
    void parseCANMessage(const twai_message_t &frame);

    TaskHandle_t taskHandle;
    QueueHandle_t rxQueue;

    // Shared data
    float packVoltage = 0.0f;
    float packCurrent = 0.0f;
    uint8_t stateOfCharge = 0;
};

#endif
