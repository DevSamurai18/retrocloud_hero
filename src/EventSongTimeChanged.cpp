#include "Events/EventSongTimeChanged.h"

EventSongTimeChanged::EventSongTimeChanged(const uint32_t& songTimeMs) :
    _songTimeMs(songTimeMs){

}

uint32_t EventSongTimeChanged::getSongTime() const {
    return _songTimeMs;
}