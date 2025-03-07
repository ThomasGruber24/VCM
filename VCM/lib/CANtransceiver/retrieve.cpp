#include <ESP32-TWAI-CAN.hpp>


//https://en.m.wikipedia.org/wiki/OBD-II_PIDs


#define CAN_TX		16
#define CAN_RX		17

//==================================================================================//

// CanFrame is a CAN data struct defined by included library
CanFrame rxFrame;
CanFrame txFrame;

CanFrame createPacket(uint32_t frameID, uint8_t mode, uint8_t PID, uint8_t dataByte1, uint8_t dataByte2) {
	
  CanFrame packet = { 0 };
	packet.identifier = frameID; // Default OBD2 address;
	packet.extd = 0;
	packet.data_length_code = 8;
	packet.data[0] = 2;
	packet.data[1] = mode;       // show current data
	packet.data[2] = PID;
  packet.data[3] = dataByte1;  // Best to use 0xAA (0b10101010) instead of 0
	packet.data[4] = dataByte2;  // CAN works better this way as it needs
	packet.data[5] = 0xAA;       // to avoid bit-stuffing
	packet.data[6] = 0xAA;
	packet.data[7] = 0xAA;

  return packet;               // timeout defaults to 1 ms

}

void setup() {

  Serial.begin (115200);

  // Set the pins
  ESP32Can.setPins (CAN_TX, CAN_RX);

  ESP32Can.setRxQueueSize(5);
	ESP32Can.setTxQueueSize(5);

  ESP32Can.setSpeed(ESP32Can.convertSpeed(500));

  if (ESP32Can.begin()) {

    Serial.println ("CAN initialized");

  }
  else {

    Serial.println ("CAN failure");

  }
}

// Switch MCU roles by commenting out here
void loop() {

  canRetriever();

}

void canRetriever() {

  static uint32_t lastStamp = 0;
  uint32_t currentStamp = millis();

  if(currentStamp - lastStamp > 1000) {   // sends OBD2 request every second
      
    lastStamp = currentStamp;

    txFrame = createPacket(0x7DF, 0x01, 0x0C, 0xAA, 0XAA);

    if (ESP32Can.writeFrame(txFrame)) {  // Request engine RPM data
      Serial.printf("Requesting data ... \n");
    }

  }

  // You can set custom timeout, default is 1000
  if(ESP32Can.readFrame(rxFrame, 1000)) {
      Serial.printf("Received frame: %03X  \r\n", rxFrame.identifier);
      if(rxFrame.identifier == 0x7E8) {   // Standard OBD2 frame responce ID

        Serial.printf("Data Received \n");
        int rpm = ((rxFrame.data[3] * 256) + rxFrame.data[4]) / 4;
        Serial.printf("Engine RPM: %d \n", rpm);

        if (rpm > 600) {

          rgbLedWrite(38, 60, 0, 0);

        } else {

          rgbLedWrite(38, 0, 0, 0);
          
        }
        
      }

    }

}

//==================================================================================//
