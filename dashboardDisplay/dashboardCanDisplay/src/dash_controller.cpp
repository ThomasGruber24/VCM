/******************************************
 * @file Dashboard Controller
 * @brief file contains functions to initialize the UI and update various dashboard components.
 * @author Alex Berryhill
 ******************************************/
#include "dash_controller.h"
#include "lvgl_v8_port.h"

/******************************************
 * init_ui
 * @brief Initializes the UI components and sets initial values for the dashboard.
 ******************************************/
void init_ui(void) {
    // Initialize the UI components
    ui_init();
    
    // Set initial values for the dashboard
    set_speed(0);
    set_battery(100);
    set_rpm(0);
    set_gear(1);
    set_lap(0);
    set_last_lap(0);
    set_current_lap(0);
    
    // Additional initialization if needed
}

/******************************************
 * set_speed
 * @brief Updates the speed display on the dashboard.
 * @param speed The current speed to display.
 ******************************************/
void set_speed(int speed) {
    // Numbers can be anything
    lvgl_port_lock(-1);
    if (ui_Speed_Number_1) lv_label_set_text_fmt(ui_Speed_Number_1, "%d", speed);
    if (ui_Speed_Number_2) lv_label_set_text_fmt(ui_Speed_Number_2, "%d", speed);

    // Ensure speed is within a valid range
    if (speed < 0) {
        speed = 0; // Minimum speed
    } else if (speed > 99) {
        speed = 99; // Maximum speed
    }

    // Update the speed display
    if (ui_Slider_Speed) lv_slider_set_value(ui_Slider_Speed, speed, LV_ANIM_OFF);
    else set_message("Speed slider not initialized", ERROR, false);
    lvgl_port_unlock();
}

/******************************************
 * set_battery
 * @brief Updates the battery display on the dashboard.
 * @param battery The current battery percentage to display.
 ******************************************/
void set_battery(int battery) {
    // Update the battery display
    lvgl_port_lock(-1);

    if(ui_Label_Battery_Number)  lv_label_set_text_fmt(ui_Label_Battery_Number, "%d", battery);

    // Ensure battery percentage is within a valid range
    if (battery < 0) {
        battery = 0; // Minimum battery
    } else if (battery > 100) {
        battery = 100; // Maximum battery
    }
    if(ui_Slider_Battery) lv_slider_set_value(ui_Slider_Battery, battery, LV_ANIM_OFF);
    lvgl_port_unlock();

}

/******************************************
 * set_rpm
 * @brief Updates the RPM display on the dashboard.
 * @param rpm The current RPM to display.
 ******************************************/
void set_rpm(int rpm) {
    // TODO: Flash white at max RPM
    // TODO: Find max RPM

    // Update the RPM display
    lvgl_port_lock(-1);
    if(ui_Slider_RPM) lv_slider_set_value(ui_Slider_RPM, rpm, LV_ANIM_OFF);
    lvgl_port_unlock();
}

/******************************************
 * set_gear
 * @brief Updates the gear display on the dashboard.
 * @param gear The current gear to display. (D, N, R)
 ******************************************/
void set_gear(char gear) {
    // Update the gear display
    if (ui_Gear == NULL) {
        set_message("Gear label not initialized", ERROR, false);
        return;
    }
    switch (gear) {
        case 'P':
            lv_label_set_text(ui_Gear, "P");
            break;
        case 'R':
            lv_label_set_text(ui_Gear, "R");
            break;
        case 'N':
            lv_label_set_text(ui_Gear, "N");
            break;
        case 'D':
            lv_label_set_text(ui_Gear, "D");
            break;
        default:
            set_message("Invalid gear", ERROR, false);
            lv_label_set_text(ui_Gear, "N"); // Default to Neutral if invalid
            break;
    }
}

/******************************************
 * set_lap
 * @brief Updates the lap display on the dashboard.
 * @param lap The current lap number to display.
 ******************************************/
void set_lap(int lap) {
    // Update the lap display
    lvgl_port_lock(-1);
    if(ui_Lap)lv_label_set_text_fmt(ui_Lap, "%d", lap);
    lvgl_port_unlock();
}

/******************************************
 * set_last_lap
 * @brief Updates the last lap time on the dashboard.
 * @param last_lap The last lap time
 ******************************************/
void set_last_lap(int last_lap) {
    // Update the last lap display
    lvgl_port_lock(-1);
    if(ui_Last_Lap)lv_label_set_text_fmt(ui_Last_Lap, "%d", last_lap);
    lvgl_port_unlock();
}

/******************************************
 * set_current_lap
 * @brief Updates the current lap time on the dashboard.
 * @param current_lap The current lap time
 ******************************************/
void set_current_lap(int current_lap) {
    // Update the current lap time display
    if(ui_Current_Lap) lv_label_set_text_fmt(ui_Current_Lap, "%d", current_lap);
}

/******************************************
 * set_message
 * @brief Displays a message on the dashboard.
 * @param message The message to display.
 * @param type The type of message (WARNING, ERROR, INFO).
 * @param timeout Whether to hide the message after a timeout.(not implemented yet)
 *                Default is true, meaning the message will be hidden after 5 seconds.
 ******************************************/
void set_message(const char *message, int type, bool timeout) {
    lv_label_set_text(ui_Message, message);
    
    // Set the message based on the type
    switch (type) {
        case WARNING:
            if(ui_Message_Warning) lv_obj_clear_flag(ui_Message_Warning, LV_OBJ_FLAG_HIDDEN);
            if(ui_Message_Error) lv_obj_add_flag(ui_Message_Error, LV_OBJ_FLAG_HIDDEN);
            break;
        case ERROR:
            if(ui_Message_Error) lv_obj_clear_flag(ui_Message_Error, LV_OBJ_FLAG_HIDDEN);
            if(ui_Message_Warning) lv_obj_add_flag(ui_Message_Warning, LV_OBJ_FLAG_HIDDEN);
            break;
        case INFO:
        default:
            if(ui_Message_Warning) lv_obj_add_flag(ui_Message_Warning, LV_OBJ_FLAG_HIDDEN);
            if(ui_Message_Error) lv_obj_add_flag(ui_Message_Error, LV_OBJ_FLAG_HIDDEN);
            break;
    }

    // TODO: Optional timeout to hide the message after a certain period
    if(timeout) {
        // timer breaks it
        // lv_timer_create([](lv_timer_t * t) {
        //     lv_obj_add_flag(ui_Message, LV_OBJ_FLAG_HIDDEN);
        //     lv_timer_del(t);
        // }, 5000, NULL);

    } else {
        // If no timeout, ensure the message stays visible
        // if(ui_Message) lv_obj_clear_flag(ui_Message, LV_OBJ_FLAG_HIDDEN);
    }
}

/******************************************
 * update_time
 * @brief Updates the time display on the dashboard.
 ******************************************/
void update_time(void) {
    time_t now = time(nullptr);

    // MST = UTC-7
    now -= 7 * 3600;

    struct tm timeinfo;
    gmtime_r(&now, &timeinfo);

    // PM or AM
    lvgl_port_lock(-1);
    if (timeinfo.tm_hour >= 12) {
        if(ui_LabeL_PM2) lv_label_set_text(ui_LabeL_PM2, "PM");
    } else {
        if(ui_LabeL_PM2) lv_label_set_text(ui_LabeL_PM2, "AM");
    }

    // Set 12-hour format
    timeinfo.tm_hour = timeinfo.tm_hour % 12;


    // Format the time as HH:MM:SS
    static char buffer[9];
    strftime(buffer, sizeof(buffer), "%H:%M", &timeinfo);

    // Now you can use this buffer
    if(ui_Label_Time3) lv_label_set_text(ui_Label_Time3, buffer);
    lvgl_port_unlock();
}

