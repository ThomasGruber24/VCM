#include <SoftwareSerial.h>

// Define software serial pins
const int rxPin = 10;  // Connect to TX of the other device
const int txPin = 11;  // Connect to RX of the other device

// Create a SoftwareSerial object
SoftwareSerial mySerial(rxPin, txPin);

void setup() {
  // Initialize the hardware serial communication (USB)
  Serial.begin(9600);
  
  // Initialize the software serial communication
  mySerial.begin(9600);

  // Give some time for the serial communication to initialize
  delay(1000);

  Serial.println("Serial communication setup complete.");
}

void loop() {
  // Generate two random numbers between 1 and 100
  int number1 = random(1, 101); // random() is inclusive of the lower bound and exclusive of the upper bound
  int number2 = random(1, 101);
  
  // Format the numbers as a string in the form <number,number>
  char dataToSend[10];
  sprintf(dataToSend, "<%d,%d>", number1, number2);
  
  // Send the formatted string to the other device via software serial
  mySerial.print(dataToSend);
  
  // Also print it to the hardware serial for debugging
  Serial.println(dataToSend);
  
  // Delay for a while before sending the next set of numbers
  delay(1000);
}