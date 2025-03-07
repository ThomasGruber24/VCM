#ifndef IMD_H
#define IMD_H

// Add all includes here
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

class IMD {
public:
    IMD();
    ~IMD();

    void startTask();
    static void taskFunction(void *pvParameters);

private:
    TaskHandle_t taskHandle;
};

#endif // IMD_H