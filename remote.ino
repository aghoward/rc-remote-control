#include <Arduino.h>

#include <SPI.h>

#include "joystick.h"
#include "packet.h"

#define LEFT_X        A0
#define LEFT_Y        A1
#define LEFT_BUTTON   3
#define LEFT_LED      5

#define RIGHT_X       A3
#define RIGHT_Y       A2
#define RIGHT_BUTTON  2
#define RIGHT_LED     4

#define STATUS_LED    7

#define bt Serial

Joystick left_stick {LEFT_X, LEFT_Y};
Joystick right_stick {RIGHT_X, RIGHT_Y};

volatile bool left_clicked;
volatile bool right_clicked;

void blink_led(int count = 3);
void configure_joystick(Joystick& stick, const int led);

void write_packet(const RadioPacket& packet)
{
    digitalWrite(STATUS_LED, HIGH);
    while (bt.availableForWrite() < sizeof(RadioPacket)) {}
    bt.write(reinterpret_cast<const uint8_t*>(&packet), sizeof(RadioPacket));
    bt.flush();
    digitalWrite(STATUS_LED, LOW);
}

void left_button_clicked()
{
    if (left_stick.is_configuring())
        left_stick.toggle_configuring();
    else
        left_clicked = true;
}

void right_button_clicked()
{
    if (right_stick.is_configuring())
        right_stick.toggle_configuring();
    else
        right_clicked = true;
}

void setup()
{
    pinMode(LEFT_BUTTON, INPUT);
    pinMode(RIGHT_BUTTON, INPUT);
    pinMode(LEFT_LED, OUTPUT);
    pinMode(RIGHT_LED, OUTPUT);
    pinMode(STATUS_LED, OUTPUT);

    digitalWrite(STATUS_LED, HIGH);

    attachInterrupt(digitalPinToInterrupt(LEFT_BUTTON), left_button_clicked, RISING);
    attachInterrupt(digitalPinToInterrupt(RIGHT_BUTTON), right_button_clicked, RISING);

    bt.begin(115200);

    configure_joystick(left_stick, LEFT_LED);
    configure_joystick(right_stick, RIGHT_LED);

    while (!bt) {}

    digitalWrite(STATUS_LED, LOW);
}

void blink_led(int count)
{
    for (auto i = 0; i < count; i++)
    {
        digitalWrite(STATUS_LED, LOW);
        delay(200);
        digitalWrite(STATUS_LED, HIGH);
        delay(200);
    }
}

void configure_joystick(Joystick& stick, const int led)
{
    digitalWrite(led, HIGH);
    stick.configure();
    digitalWrite(led, LOW);
}

void loop()
{
    left_stick.set_clicked(left_clicked);
    right_stick.set_clicked(right_clicked);

    auto packet = RadioPacket {
        .left_x = left_stick.read_x(),
        .left_y = left_stick.read_y(),
        .right_x = right_stick.read_x(),
        .right_y = right_stick.read_y(),
        .left_clicked = left_stick.clicked(),
        .right_clicked = right_stick.clicked(),
        .reserved = 0u,
    };
    packet.checksum = (calculate_checksum(packet) ^ 0xFFFF) + 1;
    write_packet(packet);

    if (left_clicked)
        left_clicked = false;
    if (right_clicked)
        right_clicked = false;
    delay(10);
}
