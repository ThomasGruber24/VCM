#ifndef INVERTER_H
#define INVERTER_H

// Add all includes here
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

class Inverter {
public:
    Inverter();
    ~Inverter();

    void startTask();
    static void taskFunction(void *pvParameters);

private:
    TaskHandle_t taskHandle;
    static const int TASK_STACK_SIZE = 2048;
    static const int TASK_PRIORITY = 5;
};

#endif // IMD_H