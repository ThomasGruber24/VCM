#include <driver/twai.h>
// Recieving
#define TX_GPIO_NUM GPIO_NUM_5
#define RX_GPIO_NUM GPIO_NUM_4

void setup() {
  Serial.begin(115200);
  // while (!Serial);
  // delay(1000);

  Serial.println("Initializing TWAI/CAN...");

  // Configure the TWAI/CAN interface
  twai_general_config_t g_config = TWAI_GENERAL_CONFIG_DEFAULT(TX_GPIO_NUM, RX_GPIO_NUM, TWAI_MODE_NORMAL);
  twai_timing_config_t t_config = TWAI_TIMING_CONFIG_500KBITS();  // 500 kbps
  twai_filter_config_t f_config = TWAI_FILTER_CONFIG_ACCEPT_ALL();

  // Install the TWAI driver
  if (twai_driver_install(&g_config, &t_config, &f_config) == ESP_OK) {
    Serial.println("TWAI driver installed");
  } else {
    Serial.println("Failed to install TWAI driver");
    while (1);
  }

  // Start the TWAI driver
  if (twai_start() == ESP_OK) {
    Serial.println("TWAI driver started");
  } else {
    Serial.println("Failed to start TWAI driver");
    while (1);
  }
}

void loop() {
  // Send speed command (500 ERPM)
  sendSpeed(500);

  // Read speed feedback
  readSpeed();

  delay(1000);  // Wait for 1 second before the next cycle
}

void sendSpeed(int erpm) {
  twai_message_t message;
  message.identifier = 0x20;  // ERPM packet ID = CAN.beginPacket('0x20');
  message.extd = 0;  // Do NOT use extended identifier
  message.data_length_code = 8;  //  8 bytes of data
    char msg1[] = "Hello Wo";  // 8 Characters = 8 bytes


    message.identifier = 0x21;  // ERPM packet ID = CAN.beginPacket('0x21');
  message.extd = 0;  // Do NOT use extended identifier
  message.data_length_code = 3;  //  3 bytes of data
    char msg2[] = "rld";

  // Pack ERPM into the data bytes
//   message.data[0] = (erpm >> 24) & 0xFF;
//   message.data[1] = (erpm >> 16) & 0xFF;
//   message.data[2] = (erpm >> 8) & 0xFF;
//   message.data[3] = erpm & 0xFF;
    
  // Fill remaining bytes with 0xAA
//   for (int i = 4; i < 8; i++) {
//     message.data[i] = 0xFF; // b01010101
//   }

  // Send the message
  if (twai_transmit(&message, pdMS_TO_TICKS(1000)) == ESP_OK) {
    Serial.println("ERPM command sent: " + String(msg1) + " ERPM");
  } else {
    Serial.println("Failed to send ERPM command");
  }

    if (twai_transmit(&message, pdMS_TO_TICKS(1000)) == ESP_OK) {
    Serial.println("ERPM command sent: " + String(msg2) + " ERPM");
  } else {
    Serial.println("Failed to send ERPM command");
  }
}

void readSpmeed() {
  twai_message_t message;
  // Wait for a message with a timeout of 1 second
  if (twai_receive(&message, pdMS_TO_TICKS(1000)) == ESP_OK) {
    // Check if the message ID matches the ERPM feedback ID (0x20)
    if (message.identifier == 0x20) {
      // Extract the ERPM value from the message
      memcpy(recieved, message.data, message.data_length_code)
      Serial.print("Received ERPM: ");
      Serial.println(recieved);
    }
    else if (message.identifier == 0x21) {
      // Extract the ERPM value from the message
      memcpy(recieved, message.data, message.data_length_code)
      Serial.print("Received ERPM: ");
      Serial.println(recieved);
    }
  } else {
    Serial.println("No message received or timeout occurred");
  }
}
