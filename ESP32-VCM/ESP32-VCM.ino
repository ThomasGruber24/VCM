// #include <Arduino_FreeRTOS.h> // <- for Arduinos

/******************************************
 * TaskPrintCore1
 * @brief Prints the core number on which the task is running
 ******************************************/
void TaskPrintCore1(){
  while(true){
    Serial.print("Running on Core: function 1")
    Serial.println(xPortGetCoreID()); // ESP32 only
    vTaskDelay(1000 / portTICK_PERIOD_MS)
  }
}

/******************************************
 * TaskPrintCore2
 * @brief Prints the core number on which the task is running
 ******************************************/
void TaskPrintCore2(){
  while(true){
    Serial.print("Running on Core: funcion 2")
    Serial.println(xPortGetCoreID()); // ESP32 only
    vTaskDelay(2000 / portTICK_PERIOD_MS)
  }
}

void callCore(int core){ // remove parameter on arduino because of only one addressable core (there are two but it is hard to call)
  xTaskPinnedToCore( //xTaskCreate on Arduino
      TaskPrintCore1,    // Task function
      "PrintCore1",      // Task name
      1024,              // Stack size
      NULL,              // Task input parameters
      1,                 // Priority (higher number = higher priority)
      NULL,              // Task handle (optional)
      core                  // Pin to Core 0 (omit on Arduino)
  ); 
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  delay(1000);

  callCore(0);

  callCore(1); // if you have two cores and have an esp32
          
}

/******************************************
 * loop
 * @brief Empty loop since FreeRTOS handles scheduling
 ******************************************/
void loop() {

}
