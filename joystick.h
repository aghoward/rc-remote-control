#pragma once

#include <Arduino.h>

#define MAX_VALUE 128
#define MIN_VALUE 0
#define OFF_VALUE 90
#define DEADZONE_THRESHOLD 15
#define DEADZONE_LOWER (OFF_VALUE - DEADZONE_THRESHOLD)
#define DEADZONE_UPPER (OFF_VALUE + DEADZONE_THRESHOLD)

struct JoystickConfig
{
    uint16_t highest_x = 0u;
    uint16_t highest_y = 0u;
    uint16_t lowest_x = 1024u;
    uint16_t lowest_y = 1024u;
    int16_t x_offset = 0u;
    int16_t y_offset = 0u;
};

class Joystick
{
private:
    volatile bool _configuring;
    JoystickConfig _config;
    int _x_axis;
    int _y_axis;
    bool _clicked;

public:
    Joystick(int x_pin, int y_pin)
        : _configuring(true), _config(),
        _x_axis(x_pin), _y_axis(y_pin), _clicked(false)
        {}
    int16_t read_x() const;
    int16_t read_y() const;

    void configure();
    void toggle_configuring();
    bool is_configuring();

    void set_clicked(bool state);
    bool clicked() const;
};
