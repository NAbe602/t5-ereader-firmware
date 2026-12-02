#pragma once

#include <Arduino.h>

struct TouchPoint {
    int16_t x;
    int16_t y;
};

bool touch_init();
bool touch_read(TouchPoint &pt);
void touch_sleep();  // GT911 sleep command (deep-sleep power saving)
