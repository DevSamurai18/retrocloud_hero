#pragma once

#include <queue>
#include "Events/EventIncomingNotesFound.h"
#include "Events/EventSongTimeChanged.h"
#include "Events/EventSongPlaybackStateChanged.h"
#include "Interfaces/IObservable.h"
#include "Interfaces/IObserver.h"
#include "Entities/NoteInfo.h"
#include "Entities/AudioSynth.h"

class SongPlayer : 
    public IObservable<EventIncomingNotesFound>,
    public IObservable<EventSongPlaybackStateChanged>,
    public IObserver<EventSongTimeChanged>{
    public:
        SongPlayer(AudioSynth* synth);
        void onSongTimeChanged(const EventSongTimeChanged& evt);
        void setPlayback(bool isPlaying);
        void loadSong(
            const std::queue<NoteInfo>& main,
            const std::queue<NoteInfo>& back);

        using IObservable<EventSongPlaybackStateChanged>::registerObserver;
        using IObservable<EventIncomingNotesFound>::registerObserver;
        using IObservable<EventSongPlaybackStateChanged>::notifyObservers;
        using IObservable<EventIncomingNotesFound>::notifyObservers;

    private:
        uint32_t _songTimeMs;
        std::queue<NoteInfo>* _mainTrack;
        std::queue<NoteInfo>* _backingTrack;
        uint32_t _currentFinishTimeMs;
        bool _isFinishTimerStarted;
        AudioSynth* _synth;

        void _searchIncomingNotes();
        void _playBackingTrack();

        void onNotify(const EventSongTimeChanged& evt) override{
            onSongTimeChanged(evt);
        }
};