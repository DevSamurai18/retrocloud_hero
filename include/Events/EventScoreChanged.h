#pragma once

#include <Arduino.h>

class EventScoreChanged{
    public:
        EventScoreChanged(const uint16_t score);
        uint16_t getScore() const;

    private:
        uint16_t _score;
};