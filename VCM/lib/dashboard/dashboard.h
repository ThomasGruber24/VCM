#ifndef DASHBOARD_H
#define DASHBOARD_H
#include <Arduino.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

class Dashboard {
public:
    Dashboard();
    ~Dashboard();

    void initUart();
    void startTask();
    static void taskFunction(void *pvParameters);

private:
    static const int BAUD_RATE = 9600;
    static const int TASK_STACK_SIZE = 4096;
    static const int TASK_PRIORITY = 5;
    static SemaphoreHandle_t serialMutex;
    static const int TX_PIN = 19; // GPIO pin for TX
    static const int RX_PIN = 20; // GPIO pin for RX

    TaskHandle_t taskHandle;
};

#endif // DASHBOARD_H