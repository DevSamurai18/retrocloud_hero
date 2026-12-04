#pragma once

class EventSongPlaybackStateChanged{
    public:
        EventSongPlaybackStateChanged(const bool isSongPlaying);
        bool isSongPlaying() const;

    private:
        bool _isSongPlaying;

};