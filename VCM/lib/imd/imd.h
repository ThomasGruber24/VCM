#ifndef IMD_H
#define IMD_H

// Add all includes here
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

class Imd {
public:
    Imd();
    ~Imd();

    void startTask();
    static void taskFunction(void *pvParameters);

private:
    TaskHandle_t taskHandle;
    static const int TASK_STACK_SIZE = 2048;
    static const int TASK_PRIORITY = 5;
};

#endif // IMD_H