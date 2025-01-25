#include <SPI.h>
#include <mcp2515.h>

struct can_frame canMsg;
struct MCP2515 mcp2515(5);

#define INV_ID 83
#define Motor_Poles 8 // arbitrarly descided for the moment, we need to find the motor poles

void setup() {
  Serial.begin(115200);
  SPI.begin();
  mcp2515.reset();
  mcp2515.setBitrate(CAN_500KBPS, MCP_8MHZ);
  mcp2515.setNormalMode();
}

void loop() {
  if (mcp2515.readMessage(&canMsg) == MCP2515::ERROR_OK) {
    Serial.print("CAN id: ");
    Serial.println(canMsg.can_id);

    int16_t node_ID = canMsg.can_id & 0x1E;
    int16_t packet_ID = canMsg.can_id >> 5;

    if (node_ID == INV_ID) {
      // canMsg.can_id = CAN_ACK_ID;
      int64_t msg = (canMsg.data[0] << 56) | 
                    (canMsg.data[1] << 48) | 
                    (canMsg.data[2] << 40) | 
                    (canMsg.data[3] << 32) | 
                    (canMsg.data[4] << 24) | 
                    (canMsg.data[5] << 16) | 
                    (canMsg.data[6] << 8) | 
                    canMsg.data[7];
      inv_pack(packet_ID, msg);
      // canMsg.can_dlc = 0;
      // mcp2515.sendMessage(&canMsg);
      
    } else {
      Serial.println("CAN id did not match!");
    }
  }
}

void inv_pack(int16_t pack_id, int64_t msg) {
  int32_t first32_0x20;
  int16_t mid16_0x20;
  int16_t end16_0x20;
  int16_t first16_0x21;
  int16_t mid16_0x21;
  int32_t last32_0x21;
  int16_t first16_0x22;
  int16_t second16_0x22;
  int8_t mid8_0x22;
  int32_t last24_0x22;
  int32_t first32_0x23;
  int32_t last32_0x23;

  switch(pack_id) {
    case 0x20:
      first32_0x20 = (msg >> 32) & 0xFFFFFFFF; //ERPM
      // int32_t erpm = msg[3] | (msg[2] << 8) | (msg[1] << 16) | (msg[0] << 24);
      mid16_0x20 = (msg >> 16) & 0xFFFF; // Duty Cycle
      end16_0x20 = msg & 0xFFFF; //Input Voltage
      Serial.print("ERPM: "); //This is the Motor RPM * # of the motor pole pairs
      Serial.print(first32_0x20 / Motor_Poles); //first32_0x20
      Serial.print(" Duty Cycle: ");
      Serial.print(mid16_0x20);
      Serial.println("Input Voltage: ");
      Serial.println(end16_0x20);
      break;
    case 0x21:
      first16_0x21 = (msg >> 48) & 0xFFFF; // AC current
      mid16_0x21 = (msg >> 32) & 0xFFFF; // DC current
      last32_0x21 = msg & 0xFFFFFFFF; // Reserved, filled with FF's
      Serial.print("AC current: ");
      Serial.print(first16_0x21);
      Serial.print(" DC current: ");
      Serial.print(mid16_0x21);
      Serial.print(" Reserved: ");
      Serial.println(last32_0x21);
      break;
    case 0x22:
      first16_0x22 = (msg >> 48) & 0xFFFF; // Controller Temperature
      second16_0x22 = (msg >> 32) & 0xFFFF; // Motor Temperature
      mid8_0x22 = (msg >> 24) & 0xFF; // Fault code
      last24_0x22 = msg & 0xFFFFFF; // Reserved, filled with FF's
      Serial.print("Controller Temp: ");
      Serial.print(first16_0x22);
      Serial.print(" Motor Temp: ");
      Serial.println(second16_0x22);
      Serial.print("Fault code: ");
      Serial.println(mid8_0x22);
      Serial.print("Reserved: ");
      Serial.println(last24_0x22);
      break;
    case 0x23:
      first32_0x23 = (msg >> 32) & 0xFFFFFFFF;
      last32_0x23 = msg & 0xFFFFFFFF;
      Serial.print("FOC Component ID: ");
      Serial.print(first32_0x23);
      Serial.print(" FOC Component IQ: ");
      Serial.println(last32_0x23);
      break;
    case 0x24:
      Serial.println("0x24 messages");
      break;
    default:
      Serial.println("Packet ID could not be interpreted!");
      break;
  }
}
