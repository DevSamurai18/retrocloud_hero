#include "Events/EventMenuIndexChanged.h"

EventMenuIndexChanged::EventMenuIndexChanged(const uint8_t index) :
    _index(index){
    //
}

uint8_t EventMenuIndexChanged::getIndex() const {
    return _index;
}
