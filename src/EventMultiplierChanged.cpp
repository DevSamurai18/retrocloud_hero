#include "Events/EventMultiplierChanged.h"

EventMultiplierChanged::EventMultiplierChanged(const uint8_t multiplier) :
    _multiplier(multiplier){
    //
}

uint8_t EventMultiplierChanged::getMultiplier() const {
    return _multiplier;
}