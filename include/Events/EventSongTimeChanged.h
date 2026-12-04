#pragma once

#include <Arduino.h>

class EventSongTimeChanged{
    public:
        EventSongTimeChanged(const uint32_t& songTimeMs);
        uint32_t getSongTime() const;

    private:
        uint32_t _songTimeMs;
};