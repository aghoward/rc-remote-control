#pragma once

#include <Arduino.h>

#define MAX_VALUE 255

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
