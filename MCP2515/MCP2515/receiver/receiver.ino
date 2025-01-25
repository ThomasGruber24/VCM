#include <SPI.h>
#include <mcp2515.h>

struct can_frame canMsg;
struct MCP2515 mcp2515(5);

#define CAN_ACK_ID 0x037
#define REDLED 27

unsigned long count = 0;
unsigned long startTime = 0;
bool tog = true;

void setup() {
  Serial.begin(115200);
  SPI.begin();
  mcp2515.reset();
  mcp2515.setBitrate(CAN_500KBPS, MCP_8MHZ);
  mcp2515.setNormalMode();

  pinMode(REDLED, OUTPUT);
  digitalWrite(REDLED, HIGH);
  startTime = millis();
}

void loop() {
  unsigned long curTime = millis();
  if (curTime - startTime >= count) {
    if(tog) {
      digitalWrite(REDLED, LOW);
      tog = false;
    } else {
      digitalWrite(REDLED, HIGH);
      tog = true;
    }
    startTime = millis();
  }
  if (mcp2515.readMessage(&canMsg) == MCP2515::ERROR_OK) {
    Serial.print("CAN id: ");
    Serial.println(canMsg.can_id);
    if (canMsg.can_id = 0x036) {
      int tempInt = (canMsg.data[0] << 8) | canMsg.data[1];
      count = (((4096.0 - tempInt) / 4096.0) * 950) + 50;
      canMsg.can_id = CAN_ACK_ID;
      canMsg.can_dlc = 0;
      mcp2515.sendMessage(&canMsg);
      Serial.print("Throttle received: ");
      Serial.println(tempInt);
      Serial.print("Value: ");
      Serial.println(count);
      Serial.println("ACK sent");
    }
  }
}
