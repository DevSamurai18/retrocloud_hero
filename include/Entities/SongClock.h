#pragma once

#include <Arduino.h>
#include "Events/EventSongTimeChanged.h"
#include "Interfaces/IObservable.h"

class SongClock : public IObservable<EventSongTimeChanged>{
    public:
        SongClock();

        void startClock();
        void tick();

    private:
        uint32_t _startTimeMs;
        uint32_t _songTimeMs;
};