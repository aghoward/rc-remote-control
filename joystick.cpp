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
    _config.x_offset = map(analogRead(_x_axis), _config.lowest_x, _config.highest_x, -MAX_VALUE, MAX_VALUE);
    _config.y_offset = map(analogRead(_y_axis), _config.lowest_y, _config.highest_y, -MAX_VALUE, MAX_VALUE);
}
    
int16_t Joystick::read_x() const
{
    auto x = map(analogRead(_x_axis), _config.lowest_x, _config.highest_x, -MAX_VALUE - _config.x_offset, MAX_VALUE + _config.x_offset);
    return x + ((x < 0) ? _config.x_offset : -_config.x_offset);
}

int16_t Joystick::read_y() const
{
    auto y = map(analogRead(_y_axis), _config.lowest_y, _config.highest_y, -MAX_VALUE - _config.y_offset, MAX_VALUE + _config.y_offset);
    return y + ((y < 0) ? _config.y_offset : -_config.y_offset);
}

void Joystick::set_clicked(bool state)
{
    _clicked = state;
}

bool Joystick::clicked() const
{
    return _clicked;
}
