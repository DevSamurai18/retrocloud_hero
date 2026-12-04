#include "Events/EventScoreChanged.h"

EventScoreChanged::EventScoreChanged(const uint16_t score) :
    _score(score){
    //
}
uint16_t EventScoreChanged::getScore() const {
    return _score;
}