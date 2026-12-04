#pragma once

#include "Entities/Song.h"

class EventSongChosen{
    public:
        EventSongChosen(const Song& song);
        Song getSong() const;

    private:
        Song _song;

};