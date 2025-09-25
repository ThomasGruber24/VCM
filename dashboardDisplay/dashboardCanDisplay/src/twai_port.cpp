#include "twai_port.h"
#include "dash_controller.h"
#include <typeinfo>


unsigned long previousMillis = 0;  // Will store the last time a message was sent

/******************************************
 * send_message
 * @brief Sends a CAN message with a specific identifier and data.
 * This function prepares a message with an identifier and data, then queues it for transmission.
 * It also prints success or failure messages based on the transmission result.
 ******************************************/
static void send_message() {
  // Configure message to transmit
  twai_message_t message;
  message.identifier = 0x0F6; // Set message identifier
  message.data_length_code = 8; // Set data length
  for (int i = 0; i < message.data_length_code; i++) {
    message.data[i] = i; // Populate message data
  }
  // Queue message for transmission 
  if (twai_transmit(&message, pdMS_TO_TICKS(1000)) == ESP_OK) {
    printf("Message queued for transmission\n"); // Print success message
  } else {
    printf("Failed to queue message for transmission\n"); // Print failure message
  }
  memset(message.data, 0, sizeof(message.data)); // Clear the entire array
}

/******************************************
 * can_init
 * @brief Initializes the CAN interface.
 * This function sets up the TWAI driver with default configurations, installs the driver, and starts it.
 * It also configures alerts to detect various CAN events.
 * @return true if initialization is successful, false otherwise.
 ******************************************/
bool can_init() { 
    // Initialize configuration structures using macro initializers
    twai_general_config_t g_config = TWAI_GENERAL_CONFIG_DEFAULT((gpio_num_t)TX_PIN, (gpio_num_t)RX_PIN, TWAI_MODE_NORMAL);
    twai_timing_config_t t_config = TWAI_TIMING_CONFIG_500KBITS();  // Set 50Kbps
    twai_filter_config_t f_config = TWAI_FILTER_CONFIG_ACCEPT_ALL(); // Accept all messages

    // Install TWAI driver
    if (twai_driver_install(&g_config, &t_config, &f_config) != ESP_OK) {
        Serial.println("Failed to install driver"); // Print error message
        return false; // Return false if driver installation fails
    }
    Serial.println("Driver installed"); // Print success message

    // Start TWAI driver
    if (twai_start() != ESP_OK) {
        Serial.println("Failed to start driver"); // Print error message
        return false; // Return false if starting the driver fails
    }
    Serial.println("Driver started"); // Print success message

    // Reconfigure alerts to detect TX alerts and Bus-Off errors
    uint32_t alerts_to_enable = TWAI_ALERT_TX_IDLE | TWAI_ALERT_TX_SUCCESS | TWAI_ALERT_TX_FAILED | TWAI_ALERT_ERR_PASS | TWAI_ALERT_BUS_ERROR | TWAI_ALERT_RX_QUEUE_FULL | TWAI_ALERT_RX_DATA; // Enable alerts for TX idle, success, failure, error passive, bus error, RX queue full, and RX data
    if (twai_reconfigure_alerts(alerts_to_enable, NULL) != ESP_OK) {
        Serial.println("Failed to reconfigure alerts"); // Print error message
        return false; // Return false if alert reconfiguration fails
    }
    Serial.println("CAN Alerts reconfigured"); // Print success message

    // TWAI driver is now successfully installed and started
    return true; // Return true on success
}

/******************************************
 * can_transmit
 * @brief Transmits CAN messages periodically.
 * This function checks for alerts, handles them, and sends a message at specified intervals.
 * It is called periodically to manage CAN message transmission.
 * @note The function uses a static variable to keep track of the last time a message was sent.
 ******************************************/
void can_transmit() {
    // Check if alert happened
    uint32_t alerts_triggered;
    twai_read_alerts(&alerts_triggered, pdMS_TO_TICKS(POLLING_RATE_MS)); // Read triggered alerts
    twai_status_info_t twaistatus; // Create status info structure
    twai_get_status_info(&twaistatus); // Get status information

    // Handle alerts
    if (alerts_triggered & TWAI_ALERT_ERR_PASS) {
      Serial.println("Alert: TWAI controller has become error passive."); // Print passive error alert
    }
    if (alerts_triggered & TWAI_ALERT_BUS_ERROR) {
      Serial.println("Alert: A (Bit, Stuff, CRC, Form, ACK) error has occurred on the bus."); // Print bus error alert
      Serial.printf("Bus error count: %d\n", twaistatus.bus_error_count); // Print bus error count
    }
    if (alerts_triggered & TWAI_ALERT_TX_FAILED) {
      Serial.println("Alert: The Transmission failed."); // Print transmission failure alert
      Serial.printf("TX buffered: %d\t", twaistatus.msgs_to_tx); // Print buffered TX messages
      Serial.printf("TX error: %d\t", twaistatus.tx_error_counter); // Print TX error count
      Serial.printf("TX failed: %d\n", twaistatus.tx_failed_count); // Print failed TX count
    }
    if (alerts_triggered & TWAI_ALERT_TX_SUCCESS) {
      Serial.println("Alert: The Transmission was successful."); // Print successful transmission alert
      Serial.printf("TX buffered: %d\t", twaistatus.msgs_to_tx); // Print buffered TX messages
    }

    // Send message
    unsigned long currentMillis = millis(); // Get current time in milliseconds
    if (currentMillis - previousMillis >= TRANSMIT_RATE_MS) { // Check if it's time to send a message
      previousMillis = currentMillis; // Update last send time
      send_message(); // Call function to send message
    }
}


/************************************************ Recieve **********************************************************/

/******************************************
 * parse_motor_status
 * @brief Parses ERPM, duty cycle, and input voltage from an 8-byte message
 * @param[in] data A pointer to an 8-byte array:
 *       Bytes 0-3: ERPM (int32_t),
 *       Bytes 4-5: Duty Cycle (int16_t),
 *       Bytes 6-7: Input Voltage (int16_t, in 0.01V units)
 ******************************************/
void parse_motor_status(const uint8_t *data) {
  set_rpm((int32_t)(data[0] << 24 | data[1] << 16 | data[2] << 8 | data[3]));
  // duty_cycle = (int16_t)(data[4] << 8 | data[5]);
  // input_voltage = (int16_t)(data[6] << 8 | data[7]);
}

/******************************************
 * parse_temperature_fault
 * @brief Parses temperature readings and fault code from an 8-byte message
 * @param[in] data A pointer to an 8-byte array:
 *     Bytes 0-1: Controller temperature (int16_t, °C)
 *     Bytes 2-3: Motor temperature (int16_t, °C)
 *     Byte    4: Fault code
 *     Bytes 5-7: Reserved/unused
 ******************************************/
void parse_temperature_fault(const uint8_t *data) {
  static const char fault_descriptions[] = {
    "No Faults",
    "Overvoltage",
    "Undervoltage",
    "DRV Fault",
    "ABS Overcurrent",
    "Controller Overtemp",
    "Motor Overtemp",
    "Sensor Wire Fault",
    "Sensor General Fault",
    "CAN Command Error",
    "Analog Input Error"
  };

  // *controller_temp = (int16_t)(data[0] << 8 | data[1]);
  // *motor_temp = (int16_t)(data[2] << 8 | data[3]);

  uint8_t fault_code = data[4];
  if (fault_code == 0x00) {
    return; // No fault, do nothing
  } else if (fault_code > 0x0A) {
    set_message("Unknown Fault Code", ERROR); // Set message for unknown fault code
  } else
  if (fault_code <= 0x0A) {
    set_message(fault_descriptions[fault_code], ERROR); // Set message with fault description
  } else {
    set_message("Unknown Fault Code", ERROR); // Set message for unknown fault code
  }
}

/******************************************
 * messageSorter
 * @brief Sorts and processes received CAN messages based on their identifier.
 * This function checks the identifier of the received message and processes it accordingly.
 * It handles messages with identifier 0x412 by extracting RPM data and updating the dashboard.
 * @param message The received CAN message to process.
 * @note This function is called from handle_rx_message to process specific messages.
 ******************************************/
static void messageSorter(twai_message_t &message) {
  uint32_t combined = 0;
  switch (message.identifier) {
    case 0x412:
    Serial.println("It worked");
      for (int i = 0; i < 4; ++i) {
        combined <<= 8;            // Shift existing bits 8 to the left
        combined |= message.data[i];   // Add next byte
      }
      set_rpm(static_cast<int>(combined));
      break;
    default:
      Serial.println("Unknown message identifier: " + String(message.identifier, HEX)); // Print unknown message identifier
      break;
  }
}

/******************************************
 * handle_rx_message
 * @brief Handles received CAN messages.
 * This function processes the received message, checks its format, and prints relevant information.
 * @param message The received CAN message to process.
 ******************************************/
static void handle_rx_message(twai_message_t &message) {
  if(message.identifier != 0x412) return;
  // Process received message
  if (message.extd) {
    Serial.println("Message is in Extended Format"); // Print if the message is in extended format
  } else {
    Serial.println("Message is in Standard Format"); // Print if the message is in standard format
  }
  Serial.printf("ID: %x\nByte:", message.identifier); // Print message ID
  messageSorter(message);
  if (!(message.rtr)) {
    char hex_data[message.data_length_code * 2 + 1];
    for (int i = 0; i < message.data_length_code; i++){
      Serial.printf("%02x ", message.data[i]); // Print each byte of data in hexadecimal format
      sprintf(&hex_data[i * 2], "%02X", message.data[i]);
    }
    hex_data[message.data_length_code * 2] = '\0';
    set_message(hex_data, INFO);
    Serial.println(""); // Print a new line
  } else {
    Serial.println("Remote Transmission Request"); // Print if it is a remote transmission request
    set_message("Remote Transmission Request", INFO); // Set the message indicating a remote transmission request
  }
}

/******************************************
 * can_receive
 * @brief Receives CAN messages and handles alerts.
 * This function checks for received messages and alerts, processes them, and prints relevant information.
 * It is called periodically to handle incoming CAN messages.
 ******************************************/
void can_receive() {
  // Check if alert happened
  uint32_t alerts_triggered;
  twai_read_alerts(&alerts_triggered, pdMS_TO_TICKS(POLLING_RATE_MS)); // Read triggered alerts
  twai_status_info_t twaistatus;                                       // Create status info structure
  twai_get_status_info(&twaistatus);                                   // Get status information

  // Handle alerts
  if (alerts_triggered & TWAI_ALERT_ERR_PASS)
  {
    set_message("TWAI controller is error passive", WARNING); // Set message indicating error passive state
    Serial.println("Alert: TWAI controller has become error passive."); // Print passive error alert
  }
  if (alerts_triggered & TWAI_ALERT_BUS_ERROR)
  {
    char bus_error_message[50]; // Create a buffer for the bus error message
    bus_error_message[0] = '\0'; // Initialize the buffer to an empty string
    if (twaistatus.bus_error_count > 0)
    {
      snprintf(bus_error_message, sizeof(bus_error_message), "Bus error count: %d", twaistatus.bus_error_count); // Format bus error message
    }
    else
    {
      snprintf(bus_error_message, sizeof(bus_error_message), "No bus errors detected"); // No bus errors detected
    }

    // set_message(bus_error_message, ERROR); // Set message indicating a bus error
    Serial.println("Alert: A (Bit, Stuff, CRC, Form, ACK) error has occurred on the bus."); // Print bus error alert
    Serial.printf("Bus error count: %d\n", twaistatus.bus_error_count);                     // Print bus error count
  }
  if (alerts_triggered & TWAI_ALERT_RX_QUEUE_FULL)
  {
    set_message("RX queue full, messages lost", ERROR); // Set message indicating RX queue is full
    Serial.println("Alert: The RX queue is full causing a received frame to be lost."); // Print RX queue full alert
    Serial.printf("RX buffered: %d\t", twaistatus.msgs_to_rx);                          // Print buffered RX messages
    Serial.printf("RX missed: %d\t", twaistatus.rx_missed_count);                       // Print missed RX count
    Serial.printf("RX overrun %d\n", twaistatus.rx_overrun_count);                      // Print RX overrun count
  }

  // Check if message is received
  if (alerts_triggered & TWAI_ALERT_RX_DATA)
  {
    // set_message("Message received", INFO); // Set message indicating a message was received
    // One or more messages received. Handle all.
    twai_message_t message;
    while (twai_receive(&message, 0) == ESP_OK)
    {                             // Receive messages
      handle_rx_message(message); // Handle each received message
    }
  }
}
