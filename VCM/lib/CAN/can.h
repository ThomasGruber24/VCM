#ifndef CAN_H
#define CAN_H
#include <Arduino.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <ESP32-TWAI-CAN.hpp>


class Can {
public:
    Can(QueueHandle_t queue = NULL);
    ~Can();

    void startTask();
    // void canInit();
    static void taskFunction(void *pvParameters);
    void setQueue(QueueHandle_t queue) { rxQueue = queue; }

private:
    static const int TASK_STACK_SIZE = 4096;
    static const int TASK_PRIORITY = 5;
    static const int CAN_TX = 47;
    static const int CAN_RX	= 21;
    // static SemaphoreHandle_t serialMutex;
    
    // CanFrame is a CAN data struct defined by included library
    CanFrame rxFrame;
    CanFrame txFrame;

    TaskHandle_t taskHandle;
    QueueHandle_t rxQueue;

    CanFrame createPacket(uint32_t frameID, uint8_t mode, uint8_t PID, uint8_t dataByte1, uint8_t dataByte2);
    void canInit();
};

#endif // CAN_H