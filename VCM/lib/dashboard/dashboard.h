#ifndef DASHBOARD_H
#define DASHBOARD_H
#include <Arduino.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"

class Dashboard {
public:
    Dashboard();
    ~Dashboard();

    void initUart();
    void startTask();
    static void taskFunction(void *pvParameters);

private:
    static const int UART_NUM = UART_NUM_1;
    static const int TX_PIN = GPIO_NUM_17;
    static const int RX_PIN = GPIO_NUM_16;
    static const int BAUD_RATE = 115200;
    static const int TASK_STACK_SIZE = 2048;
    static const int TASK_PRIORITY = 5;

    TaskHandle_t taskHandle;
};

#endif // DASHBOARD_H