#include "joystick.h"

#include <Arduino.h>

void Joystick::toggle_configuring()
{
    _configuring = !_configuring;
}

bool Joystick::is_configuring()
{
    return _configuring;
}

void Joystick::configure()
{
    while (_configuring)
    {
        auto x = analogRead(_x_axis);
        auto y = analogRead(_y_axis);
        if (x < _config.lowest_x)
            _config.lowest_x = x;
        if (x > _config.highest_x)
            _config.highest_x = x;
        if (y < _config.lowest_y)
            _config.lowest_y = y;
        if (y > _config.highest_y)
            _config.highest_y = y;
    }
    delay(100);
    _config.x_offset = analogRead(_x_axis);
    _config.y_offset = analogRead(_y_axis);
}
    
int16_t Joystick::read_x() const
{
    auto x = map(analogRead(_x_axis) - _config.x_offset, _config.lowest_x, _config.highest_x, MIN_VALUE, MAX_VALUE);
    if (x < DEADZONE_UPPER && x > DEADZONE_LOWER)
        x = OFF_VALUE;
    return x;
}

int16_t Joystick::read_y() const
{
    auto y = map(analogRead(_y_axis) - config.y_offset, _config.lowest_y, _config.highest_y, MIN_VALUE, MAX_VALUE);
    if (y < DEADZONE_UPPER && y > DEADZONE_LOWER)
        y = OFF_VALUE;
    return y;
}

void Joystick::set_clicked(bool state)
{
    _clicked = state;
}

bool Joystick::clicked() const
{
    return _clicked;
}
