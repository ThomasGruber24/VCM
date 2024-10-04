#include <Arduino.h>

// Define the pins for software serial communication
#define TX_PIN 4
#define RX_PIN 5

// Create an EspSoftwareSerial object
// EspSoftwareSerial MySerial;

void setup() {
  // Initialize Serial communication for debugging
  Serial.begin(115200);

  // Initialize EspSoftwareSerial for communication with another board
  // Set the RX and TX pins and the baud rate
  Serial1.begin(TX_PIN, RX_PIN, 9600);

  // Wait for the serial ports to connect
  while (!Serial) {
    ; // wait for serial port to connect. Needed for native USB port only
  }

  // Print a message indicating the setup is complete
  Serial.println("ESP32 Xiao Serial Communication Initialized");
}

void loop() {
  // Generate two random numbers between 1 and 100
  int number1 = random(1, 101); // Upper bound is exclusive, so use 101
  int number2 = random(1, 101);

  // Format the message as "<number1-100, number1-100>"
  char message[20];
  snprintf(message, sizeof(message), "<%d, %d>", number1, number2);

  // Send the message through EspSoftwareSerial to the other board
  Serial1.println(message);

  // Print the message to Serial for debugging
  Serial.println(message);

  // Wait for 1 second before sending the next message
  delay(1000);
}
