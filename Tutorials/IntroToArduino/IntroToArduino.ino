/*****************************************
 * Intro to Arduino
 * @author: Alex Berryhill
 * @date: 10/04/2024
 * @brief This is a simple program that introduce the concept of how to use Arduino.
 * This will use Serial Monitor to display the output.
 *****************************************/

/*****************************************
 * How to use Arduino:
 * 1. Download the Arduino IDE from https://www.arduino.cc/en/software
 * 2. Open the Arduino IDE
 * 3. Connect the Arduino board to the computer using a USB cable
 * 4. Select the correct board the Tools menu in the top left corner
 *      - Tools -> Board -> Arduino AVR Boards -> Arduino Uno
 *      - If you are using an esp32 board, you will need to install the esp32 board in the board manager
 *      - Tools -> Board -> Boards Manager -> Search for "esp32" -> Install the esp32 board by Espressif Systems
 * 5. Select the correct port in the Tools menu in the top left corner
 *     - Tools -> Port -> COM# (Arduino Uno) this will be different depending on the computer and automatic.
 * 6. Write the code in the Arduino IDE
 * 7. Click the check mark in the top left corner to verify the code
 * 8. Click the right arrow in the top left corner to upload the code to the Arduino board
 * 9. Open the Serial Monitor by clicking the magnifying glass in the top right corner
 * 10. Select the correct baud rate in the Serial Monitor (9600 is the most common)
 * 11. You should see the output of the code in the Serial Monitor
 *****************************************/

// This section abovesetup and loop is called the header section. it is used to include libraries and define constants(things used in the code below).

// Include the library for Serial Communication
#include <Arduino.h>

/*****************************************
 * setup
 * @brief This function is used to setup the initial state of the program.
 * This will be called once when the program starts.
 * @param None
 * @return None
 *****************************************/
void setup() {
    // Serial Communication is used to communicate with the computer over the USB cable.
    Serial.begin(9600); // 9600 is something called a baud rate. It is the speed of the data transfer.
    // The serial moniter has its own baudrate, so it is important to match the baudrate in the Serial.begin() function.
    Serial.println("Hello World only once!");
    delay(1000); // Wait for 1 second
}

/*****************************************
 * loop
 * @brief This function is usually used to run the main program.
 * This will be called repeatedly after the setup function.
 * @param None
 * @return None
 *****************************************/
void loop() {
    // Print the message to the Serial Monitor (Ctrl + Shift + M or magnifying glass icon on the top right)
    Serial.println("Hello World over and over!");
    // Wait for 1 second
    delay(1000);
}