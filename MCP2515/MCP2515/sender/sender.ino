#include <SPI.h>
#include <mcp2515.h>

struct can_frame canMsg;
struct MCP2515 mcp2515(5);

#define MAX_RETRIES 3
#define CAN_ACK_ID 0x037
#define THRTL 25
#define REDLED 27

void setup() {
  Serial.begin(115200);
  SPI.begin();
  mcp2515.reset();
  mcp2515.setBitrate(CAN_500KBPS, MCP_8MHZ);
  mcp2515.setNormalMode();

  pinMode(THRTL, INPUT);
  pinMode(REDLED, OUTPUT);
  digitalWrite(REDLED, HIGH);
  Serial.println("Start success!");
}

void loop() {
  int tempInt = analogRead(THRTL);

  canMsg.can_id = 0x036;
  canMsg.can_dlc = 2;
  canMsg.data[0] = (tempInt >> 8) & 0xFF;
  canMsg.data[1] = tempInt & 0xFF;

  bool messageSent = false;
  int retries = 0;

  while (!messageSent && retries < MAX_RETRIES) {
    if (mcp2515.sendMessage(&canMsg) == MCP2515::ERROR_OK) {
      Serial.print("Throttle sent: ");
      Serial.println(tempInt);

      unsigned long startTime = millis();
      bool ackReceived = false;

      while (millis() - startTime < 500) {
        if(mcp2515.readMessage(&canMsg) == MCP2515::ERROR_OK) {
          if(canMsg.can_id == CAN_ACK_ID) {
            ackReceived = true;
            break;
          }
        } 
      }

      if(ackReceived) {
        Serial.println("ACK received");
        messageSent = true;
      } else {
        Serial.println("ACK not received, retyring...");
        retries++;
      }
    } else {
      Serial.println("Error sending message, retrying...");
      retries++;
    }
  }

  if(!messageSent) {
    Serial.println("Failed to send message after retries");
  }

  delay(1000);
}
