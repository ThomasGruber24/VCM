## Tutorial: Setting Up CAN Communication Between Two ESP32 Boards

### What You’ll Learn:
- What CAN (Controller Area Network) is and why it's used.
- How to set up a CAN bus between two ESP32 boards.
- How to write code for one ESP32 to send messages and another to receive them.
- How to troubleshoot common issues during setup.

### What is CAN?
**Controller Area Network (CAN)** is a robust communication protocol that allows devices to talk to each other without needing a central computer. It’s often used in cars, industrial machinery, and robotics for reliable communication between components like sensors, controllers, and actuators.

### Why Use ESP32 for CAN?
The **ESP32** is a powerful microcontroller that supports Wi-Fi, Bluetooth, and many other features. It also supports **TWAI (Two-Wire Automotive Interface)**, which is ESP32’s version of CAN communication.

### Parts You’ll Need:
1. 2 x **ESP32 Development Boards**
2. 2 x **CAN Transceiver Modules** (e.g., TJA1050)
3. Jumper wires
4. 2 x **120-ohm resistors** (for terminating the CAN bus)
5. A computer with the **Arduino IDE** installed

### Step 1: Set Up the Arduino IDE for ESP32
1. **Install the ESP32 Board Package**:
   - Open the **Arduino IDE**.
   - Go to `File` > `Preferences`.
   - In the **Additional Boards Manager URLs** field, add:  
     ```
     https://dl.espressif.com/dl/package_esp32_index.json
     ```
   - Click **OK**.
   - Go to `Tools` > `Board` > `Boards Manager`, search for "ESP32" and install it.

2. **Install the Required Libraries**:
   - We will use the **ESP32-TWAI-CAN** library, which is built-in with the ESP32 board package. You don't need to install any additional library for this.

### Step 2: Wiring the ESP32 Boards with CAN Transceivers
1. **Connect the CAN Transceivers** to the ESP32:
   - `TX` pin of the ESP32 to `TXD` of the CAN transceiver.
   - `RX` pin of the ESP32 to `RXD` of the CAN transceiver.
   - Connect the `VCC` of the transceiver to `3.3V` on the ESP32.
   - Connect `GND` of the transceiver to `GND` on the ESP32.

2. **Connect the CAN Bus Between the Transceivers**:
   - Connect `CANH` from the first transceiver to `CANH` of the second transceiver.
   - Connect `CANL` from the first transceiver to `CANL` of the second transceiver.

3. **Add Termination Resistors**:
   - Add a **120-ohm resistor** between `CANH` and `CANL` at each end of the CAN bus.

### Step 3: Understanding the Code
We will write two programs—one for the **sender** ESP32 and one for the **receiver** ESP32.

#### What the Code Will Do:
- The **sender** will send a message like "Hello Wo" (8 bytes).
- The **receiver** will read this message and display it on the Serial Monitor.

### Step 4: Writing the Sender Code
1. **Open a New Sketch in the Arduino IDE** and copy this code:

   ```cpp
   #include <driver/twai.h>

   #define TX_GPIO_NUM GPIO_NUM_5  // CAN TX pin
   #define RX_GPIO_NUM GPIO_NUM_4  // CAN RX pin

   void setup() {
     Serial.begin(115200);
     Serial.println("Initializing CAN Sender...");

     // Set up the CAN communication
     twai_general_config_t g_config = TWAI_GENERAL_CONFIG_DEFAULT(TX_GPIO_NUM, RX_GPIO_NUM, TWAI_MODE_NORMAL);
     twai_timing_config_t t_config = TWAI_TIMING_CONFIG_500KBITS();  // 500 kbps
     twai_filter_config_t f_config = TWAI_FILTER_CONFIG_ACCEPT_ALL();

     // Install and start the TWAI driver
     twai_driver_install(&g_config, &t_config, &f_config);
     twai_start();
   }

   void loop() {
     sendMessage();
     delay(1000);  // Wait for 1 second before sending the next message
   }

   void sendMessage() {
     twai_message_t message;
     message.identifier = 0x01;  // Identifier for the message
     message.extd = 0;  // Standard identifier
     message.data_length_code = 8;  // Data length of 8 bytes

     // The message is "Hello Wo" (8 characters)
     char msg[] = "Hello Wo";
     memcpy(message.data, msg, 8);

     // Send the message
     twai_transmit(&message, pdMS_TO_TICKS(1000));
     Serial.println("Message sent: Hello Wo");
   }
   ```

2. **Upload the Code to the First ESP32**.

### Step 5: Writing the Receiver Code
1. **Open a New Sketch** and copy this code:

   ```cpp
   #include <driver/twai.h>

   #define TX_GPIO_NUM GPIO_NUM_5  // CAN TX pin
   #define RX_GPIO_NUM GPIO_NUM_4  // CAN RX pin

   char received[9] = {0};  // 8 characters + null terminator

   void setup() {
     Serial.begin(115200);
     Serial.println("Initializing CAN Receiver...");

     // Set up the CAN communication
     twai_general_config_t g_config = TWAI_GENERAL_CONFIG_DEFAULT(TX_GPIO_NUM, RX_GPIO_NUM, TWAI_MODE_NORMAL);
     twai_timing_config_t t_config = TWAI_TIMING_CONFIG_500KBITS();  // 500 kbps
     twai_filter_config_t f_config = TWAI_FILTER_CONFIG_ACCEPT_ALL();

     // Install and start the TWAI driver
     twai_driver_install(&g_config, &t_config, &f_config);
     twai_start();
   }

   void loop() {
     receiveMessage();
     delay(1000);  // Wait for 1 second before reading the next message
   }

   void receiveMessage() {
     twai_message_t message;

     // Wait for a message with a timeout of 1 second
     if (twai_receive(&message, pdMS_TO_TICKS(1000)) == ESP_OK && message.identifier == 0x01) {
       memcpy(received, message.data, message.data_length_code);
       Serial.print("Received message: ");
       Serial.println(received);
     } else {
       Serial.println("No message received or timeout occurred");
     }
   }
   ```

2. **Upload the Code to the Second ESP32**.

### Step 6: Testing the Setup
1. **Open the Serial Monitor** for both ESP32 boards (make sure to select the correct COM port for each).
2. **Power Both ESP32 Boards**.
3. **Watch the Output**:
   - The **sender** should print "Message sent: Hello Wo".
   - The **receiver** should print "Received message: Hello Wo".

### Step 7: Troubleshooting Tips
- **Nothing is Showing in Serial Monitor**: Make sure the baud rate of the Serial Monitor matches `115200` in the code.
- **No Message Received**: Double-check the wiring between the CAN transceivers and ESP32, and make sure the transceivers are properly powered.
- **Error Messages**: Make sure you are using the right pins and that the CAN transceivers are correctly connected.

### Summary
You’ve just learned how to set up a CAN communication system between two ESP32 boards! This setup is useful for many applications where multiple devices need to communicate reliably without a central computer. As you get more comfortable, you can expand this project by adding more ESP32 nodes or trying different types of messages.
