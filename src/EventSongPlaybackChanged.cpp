#include "Events/EventSongPlaybackStateChanged.h"

EventSongPlaybackStateChanged::EventSongPlaybackStateChanged(const bool isSongPlaying) :
    _isSongPlaying(isSongPlaying){
    //
}

bool EventSongPlaybackStateChanged::isSongPlaying() const {
    return _isSongPlaying;
}