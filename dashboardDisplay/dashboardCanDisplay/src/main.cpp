#include <Arduino.h>
#include "twai_port.h"
#include <esp_display_panel.hpp>
#include <WiFi.h>
#include <time.h>

#include <lvgl.h>
#include "lvgl_v8_port.h"
// #include <demos/lv_demos.h>
#include "esp_heap_caps.h"
// #include "ui.h"
#include "dash_controller.h"


using namespace esp_panel::drivers;
using namespace esp_panel::board;

int current_speed = 0;
bool is_accelerating = true;
int lap_count = 0;

/**
 * To use the built-in examples and demos of LVGL uncomment the includes below respectively.
 */
//  #include <demos/lv_demos.h>
 // #include <examples/lv_examples.h>

void setup()
{
    Serial.begin(115200);

    Serial.println("Starting CAN...");
    if (!can_init()) {
        Serial.println("CAN init failed!");
        while (1); // halt
    }
    Serial.println("CAN initialized successfully");

    if (!psramInit()) {
        Serial.println("PSRAM init failed!");
    } else {
        Serial.printf("PSRAM OK: %d bytes free\n", heap_caps_get_free_size(MALLOC_CAP_SPIRAM));
    }

    Serial.println("Initializing board");
    Board *board = new Board();
    if (!board->init()) {
        Serial.println("Board init failed!");
        while (1); // Halt execution
    }

    // Try to connect to Wi-Fi 10 times, with a 1 second delay between attempts
    Serial.println("Connecting to Wi-Fi...");
    WiFi.begin("Walking BCD", "Alexander");
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 10) {
        delay(1000);
        Serial.print(".");
        attempts++;
    }
    
    if(WiFi.status() == WL_CONNECTED) {
        configTime(0, 0, "pool.ntp.org");
    }

    #if LVGL_PORT_AVOID_TEARING_MODE
    auto lcd = board->getLCD();
    if (!lcd) {
        Serial.println("LCD not initialized. Check board configuration and wiring.");
        while (1);
    }
    // When avoid tearing function is enabled, the frame buffer number should be set in the board driver
    lcd->configFrameBufferNumber(LVGL_PORT_DISP_BUFFER_NUM);
#if ESP_PANEL_DRIVERS_BUS_ENABLE_RGB && CONFIG_IDF_TARGET_ESP32S3
    auto lcd_bus = lcd->getBus();
    /**
     * As the anti-tearing feature typically consumes more PSRAM bandwidth, for the ESP32-S3, we need to utilize the
     * "bounce buffer" functionality to enhance the RGB data bandwidth.
     * This feature will consume `bounce_buffer_size * bytes_per_pixel * 2` of SRAM memory.
     */
    if (lcd_bus->getBasicAttributes().type == ESP_PANEL_BUS_TYPE_RGB) {
        static_cast<BusRGB *>(lcd_bus)->configRGB_BounceBufferSize(lcd->getFrameWidth() * 10);
    }
#endif
#endif
    if (!board->begin()) {
        Serial.println("Board begin failed!");
        while (1);
    }

    Serial.println("Initializing LVGL");
    if (!lvgl_port_init(lcd, board->getTouch())) {
        Serial.println("LVGL port init failed!");
        while (1);
    }
    Serial.println("Creating UI");
    /* Lock the mutex due to the LVGL APIs are not thread-safe */
    lvgl_port_lock(-1);
    Serial.println("1");
    /**
     * Create the simple labels
     */
    // lv_obj_t *label_1 = lv_label_create(lv_scr_act());
    // Serial.println("2");
    // lv_label_set_text(label_1, "Hello World!");
    // Serial.println("3");
    // lv_obj_set_style_text_font(label_1, &lv_font_montserrat_30, 0);
    // Serial.println("4");
    // lv_obj_align(label_1, LV_ALIGN_CENTER, 0, -20);
    // Serial.println("5");
    
    // lv_obj_t *label_2 = lv_label_create(lv_scr_act());
    // lv_label_set_text_fmt(
    //     label_2, "ESP32_Display_Panel (%d.%d.%d)",
    //     ESP_PANEL_VERSION_MAJOR, ESP_PANEL_VERSION_MINOR, ESP_PANEL_VERSION_PATCH
    // );
    // lv_obj_set_style_text_font(label_2, &lv_font_montserrat_16, 0);
    // lv_obj_align_to(label_2, label_1, LV_ALIGN_OUT_BOTTOM_MID, 0, 10);
    // lv_obj_t *label_3 = lv_label_create(lv_scr_act());
    // lv_label_set_text_fmt(label_3, "LVGL (%d.%d.%d)", LVGL_VERSION_MAJOR, LVGL_VERSION_MINOR, LVGL_VERSION_PATCH);
    // lv_obj_set_style_text_font(label_3, &lv_font_montserrat_16, 0);
    // lv_obj_align_to(label_3, label_2, LV_ALIGN_OUT_BOTTOM_MID, 0, 10);

    /**
     * Try an example. Don't forget to uncomment header.
     * See all the examples online: https://docs.lvgl.io/master/examples.html
     * source codes: https://github.com/lvgl/lvgl/tree/e7f88efa5853128bf871dde335c0ca8da9eb7731/examples
     */
    //  lv_example_btn_1();

    /**
     * Or try out a demo.
     * Don't forget to uncomment header and enable the demos in `lv_conf.h`. E.g. `LV_USE_DEMO_WIDGETS`
     */
    // lv_demo_widgets();
    // lv_demo_benchmark();
    // lv_demo_music();
    // lv_demo_stress();
    init_ui();
    Serial.println("6");
    /* Release the mutex */
    lvgl_port_unlock();

    set_message("Initialized\nsuccessfully", INFO);
}

void loop()
{
    lv_timer_handler(); // Call the LVGL timer handler to process events and animations
    
    set_speed(current_speed); // Update the speed display with the current speed
    set_battery(current_speed); // Update the battery display (for demonstration purposes, set to 100%)  
    update_time(); // Update the time display
    set_rpm(current_speed); // Update the RPM display (for demonstration purposes, RPM is 10 times the speed)  
    
    
    if (is_accelerating) {
        // Simulate acceleration
        if (current_speed < 99) {
            current_speed += 1;
        } else {
            set_message("Maximum\nspeed reached", INFO);
            set_gear(GEAR_REVERSE); // Switch to neutral gear
            is_accelerating = false; // Switch to deceleration
        }
    } else {
        // Simulate deceleration
        if (current_speed > 1) {
            current_speed -= 1;
        } else {
            set_message("Minimum\nspeed reached", INFO);
            set_gear(GEAR_DRIVE); // Switch to drive gear
            lap_count++; // Increment lap count
            set_lap(lap_count); // Update lap display
            is_accelerating = true; // Switch to acceleration
        }
    }
    
    Serial.println("IDLE loop");
    delay(100);
}
