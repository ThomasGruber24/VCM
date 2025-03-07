#include "imd.h"

/******************************************
 * Imd
 * @brief Constructor for the IMD class
 * @param None
 * @return None
 ******************************************/
Imd::Imd() : taskHandle(NULL) {}

/******************************************
 * ~Imd
 * @brief Destructor for the IMD class
 * @param None
 * @return None
 ******************************************/
Imd::~Imd() {
    if (taskHandle != NULL) {
        vTaskDelete(taskHandle);
    }
}

/******************************************
 * startTask
 * @brief Function to start the IMD task
 * @param None
 * @return None
 ******************************************/
void IMD::startTask() {
    xTaskCreate(
        taskFunction,       // Task function
        "IMD Task",         // Task name
        TASK_STACK_SIZE,    // Stack size
        this,               // Task parameters
        TASK_PRIORITY,      // Task priority
        &taskHandle         // Task handle
    );
}

/******************************************
 * taskFunction
 * @brief Task that checks for IMD faults 
 * Warning: 500 V/Ohm
 * Error: 100 V/Ohm
 * @param pvParameters: Unused
 * @return None
 ******************************************/
void Imd::taskFunction(void *pvParameters) {
    Imd *imd = static_cast<Imd*>(pvParameters);
    while (true) {
        // our Code
        vTaskDelay(pdMS_TO_TICKS(1000));
    }

    vTaskDelete(NULL);
}