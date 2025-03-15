#ifndef BMS_H
#define BMS_H

#include <Arduino.h>

class BMS {
public:
    BMS();
    ~BMS();

    void startTask();
    void initializeCAN();
    void readCANData();
    void parseCANMessage(const CanFrame &frame);

    float getPackVoltage();
    float getPackCurrent();
    uint8_t getStateOfCharge();

private:
    static void taskFunction(void *pvParameters);

    TaskHandle_t taskHandle;
    float packVoltage = 0.0;
    float packCurrent = 0.0;
    uint8_t stateOfCharge = 0;
};

#endif
