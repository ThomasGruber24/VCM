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
    static const int BAUD_RATE = 115200;
    static const int TASK_STACK_SIZE = 4096;
    static const int TASK_PRIORITY = 5;
    static SemaphoreHandle_t serialMutex;


    TaskHandle_t taskHandle;
};

#endif // DASHBOARD_H