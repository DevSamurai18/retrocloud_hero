#include "Entities/SongClock.h"
#include "Configs/GameConfig.h"

SongClock::SongClock() :
    _startTimeMs(0),
    _songTimeMs(0){
    //
}

void SongClock::startClock(){
    _songTimeMs = 0;
    _startTimeMs = millis();
}

void SongClock::tick(){
    const uint32_t now = millis();
    const uint32_t elapsedMs = now < _startTimeMs
        ? 0
        : now - _startTimeMs;

    if (elapsedMs != _songTimeMs) {
        _songTimeMs = elapsedMs;
        EventSongTimeChanged evt(_songTimeMs);
        notifyObservers(evt);
    }
}