#pragma once

struct __attribute__((packed)) RadioPacket
{
    int16_t header = 0xaa55;
    int16_t left_x;
    int16_t left_y;

    int16_t right_x;
    int16_t right_y;

    uint16_t left_clicked : 1;
    uint16_t right_clicked : 1;
    uint16_t reserved : 14;

    uint16_t checksum = 0u;
};

uint16_t calculate_checksum(const RadioPacket& packet)
{
    uint16_t checksum = 0;

    uint16_t* bytes = reinterpret_cast<uint16_t*>(const_cast<RadioPacket*>(&packet));
    for (auto i = 0; i < sizeof(RadioPacket); i += sizeof(uint16_t))
        checksum += *(bytes++);

    return checksum;
}
