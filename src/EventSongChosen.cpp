#include "Events/EventSongChosen.h"

EventSongChosen::EventSongChosen(const Song& song) :
    _song(song){
    //
}

Song EventSongChosen::getSong() const{
    return _song;
}