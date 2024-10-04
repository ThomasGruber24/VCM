/*****************************************
 * Funtions And Classes
 * @author: Alex Berryhill
 * @date: 10/04/2024
 * @brief This is a simple program that introduce the concept of functions and classes in Arduino.
 *****************************************/

// Include the library for Serial Communication
#include <Arduino.h>

// Define the GLOBAL variables
// Global variables are variables that can be accessed by any function in the program
int a = 5;
float b = 2.5;
#define PI 3.14 // This is a constant variable (use all caps and can never be changed)

// Function comments are used to describe what the function does, what the parameters are, and what the return value is
// In large programs, it is important to comment your code so that others can understand what your code does
// In modern IDEs, you can hover over a function to see the comments in this format
/*****************************************
 * add                                                          <- This is a function Name
 * @brief This function is used to add two numbers together.    <- @brief is a comment that describes what the function does
 * @param x: This is the first number                           <- @param is a comment that describes what the parameter is
 * @param y: This is the second number
 * @return int: This is the sum of the two numbers              <- @return is a comment that describes what the return value is
 *****************************************/
int add(int x, int y) {
    // Private variables are variables that can only be accessed by the function they are defined in
    int offset = 5; // This is a local variable
    return x + y + offset;
}

/*****************************************
 * Classes can contain their own variables and functions
 * Classes are used to group variables and functions together
 * This is useful for organizing your code and making it easier to read
 * You can think of a class as a blueprint for an object
 *****************************************/
/*****************************************
 * Circle
 * @brief This is a class that represents a circle
 *****************************************/
class Circle {
    // offset = 13 // You can not access other functions private variables
    private: // Private variables can only be accessed by the class they are defined in
        float _radius; // This is a private variable
    public: // Public variables can be accessed by any function in the program by using the object of the class

        // Constructors are used to initialize the class
        Circle(float radius) {
            _radius = radius;
        }

        // Destructor is used to clean up the class
        ~Circle() {
            // This is a destructor
        }

        /*****************************************
         * area
         * @brief This function is used to calculate the area of the circle
         * @param None
         * @return float: This is the area of the circle
         *****************************************/
        float area() {
            return PI * radius * radius;
        }


        /*****************************************
         * get_radius
         * @brief This function is used to set the radius of the circle
         * @param radius: This is the radius of the circle
         * @return None
         *****************************************/
        float get_radius() {    // This is a function that returns the radius of the circle
            return _radius;     // since _radius is a private variable, we need to use a function to access it
        }
    
};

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

    // You can also create an object of a class
    Circle c(5); // This will create a circle object with a radius of 5 called c
    float circleArea = c.area(); // This will call the area function of the Circle class
    Serial.print("Area of a circle with radius 5 = ");
    Serial.println(circleArea);

    // We can have multiple objects of the same class
    Circle c2(10); // This will create a circle object with a radius of 10 called c2
    float circleArea2 = c2.area(); // This will call the area function of the Circle class
    Serial.print("Area of a circle with radius 10 = ");
    Serial.println(circleArea2);

    // Wait for 1 second
    delay(1000);
}

/*****************************************
 * loop
 * @brief This function is usually used to run the main program.
 * This will be called repeatedly after the setup function.
 * @param None
 * @return None
 *****************************************/
void loop() {
    // This is an empty function because we do not need to run anything repeatedly
}