#pragma once

#include <Arduino.h>

class EventMenuIndexChanged{
    public:
        EventMenuIndexChanged(const uint8_t index);
        uint8_t getIndex() const;

    private:
        uint8_t _index;
};