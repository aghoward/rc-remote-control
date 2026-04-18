#pragma once

struct __attribute__((packed)) RadioPacket
{
    int16_t header = 0xaa55;
    int16_t left_x;
    int16_t left_y;
    uint8_t left_clicked;

    int16_t right_x;
    int16_t right_y;
    uint8_t right_clicked;

    int16_t checksum;
};

int16_t calculate_checksum(const RadioPacket& packet)
{
    auto packet_copy = packet;
    packet_copy.checksum = 0;
    int16_t result = 0;

    int16_t* bytes = reinterpret_cast<int16_t*>(&packet_copy);
    for (auto i = 0; i < sizeof(RadioPacket); i += sizeof(int16_t))
        result ^= *(bytes++);

    return result;
}
