#ifndef DASH_CONTROLLER_H
#define DASH_CONTROLLER_H

#include "ui.h"
#include <ctime>
#include <sys/time.h> // ESP32 needs this


// Priority levels for messages
#define WARNING 0
#define ERROR 1
#define INFO 2

// Gears
#define GEAR_PARK 'P'
#define GEAR_REVERSE 'R'
#define GEAR_NEUTRAL 'N'
#define GEAR_DRIVE 'D'

void init_ui(void);
void set_speed(int speed);
void set_battery(int battery);
void set_rpm(int rpm);
void set_gear(char gear);
void set_lap(int lap);
void set_last_lap(int last_lap);
void set_current_lap(int current_lap);
void set_message(const char *message, int type, bool timeout=true);
void update_time(void);


#endif // DASH_CONTROLLER_H