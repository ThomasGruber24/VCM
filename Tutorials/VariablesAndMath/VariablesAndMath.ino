/*****************************************
 * Variables and Math
 * @author: Alex Berryhill
 * @date: 10/04/2024
 * @brief This is a simple program that introduce the concept of variables and math in Arduino.
 *****************************************/

// Include the library for Serial Communication
#include <Arduino.h>

// Define the variables
int a = 5; // This is an integer variable
float b = 3.14; // This is a floating point variable
char c = 'A'; // This is a character variable
#define PI 3.14 // This is a constant variable (use all caps and can never be changed)

/*****************************************
 * setup
 * @brief This function is used to setup the initial state of the program.
 * This will be called once when the program starts.
 * @param None
 * @return None
 *****************************************/
void setup() {
    // Serial only needs to be initialized once
    Serial.begin(9600);

    // This will print "a = 5" to the Serial Monitor
    Serial.print("a = ");   // print() is used to print the message without a new line
    Serial.println(a);      // println() is used to print the message with a new line
    
    // You can do math with variables
    int sum = a + b; // This will add a and b together and store it in sum
    Serial.print("a + b = ");
    Serial.println(sum);

    // You can also do math with constants
    float area = PI * b * b; // This will calculate the area of a circle with radius b
    Serial.print("Area of a circle with radius b = ");
    Serial.println(area);

    // You can also do math with characters
    // math with characters is done with ASCII values you can see the ASCII table here: https://www.asciitable.com/
    char d = c + 1; // This will add 1 to the ASCII value of c and store it in d
    Serial.print("c + 1 = ");
    Serial.println(d);

    // Wait for 1 second
    delay(1000);

    // You can also change the value of a variable
    a = 10; // This will change the value of a to 10
    Serial.print("a = ");
    Serial.println(a);

    // You can also change the value of a variable with math
    a = a * 2; // This will multiply a by 2 and store it in a
    Serial.print("a * 2 = ");
    Serial.println(a);

    // You can not change the value of a constant
    // PI = 3.14159; // This will give you an error because you can not change the value of a constant
}

/*****************************************
 * loop
 * @brief This function is usually used to run the main program.
 * This will be called repeatedly after the setup function.
 * @param None
 * @return None
 *****************************************/
void loop() {
    // We don't need to do anything in the loop for this program
}