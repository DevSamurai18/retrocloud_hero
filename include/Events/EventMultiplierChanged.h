#pragma once

#include <Arduino.h>

class EventMultiplierChanged{
    public:
        EventMultiplierChanged(const uint8_t multiplier);
        uint8_t getMultiplier() const;

    private:
        uint8_t _multiplier;
};