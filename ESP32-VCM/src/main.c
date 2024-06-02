#include <HardwareSerial.h>

// Use Serial1 for communication
HardwareSerial MySerial(1);

void setup() {
  // Initialize Serial communication for debugging
  Serial.begin(115200);

  // Initialize Serial1 for communication with another board
  // Set the baud rate to 9600 (or any other rate as required by the other board)
  MySerial.begin(9600, SERIAL_8N1, 4, 5); // TX=4, RX=5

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

  // Send the message through Serial1 to the other board
  MySerial.println(message);

  // Print the message to Serial for debugging
  Serial.println(message);

  // Wait for 1 second before sending the next message
  delay(1000);
}
