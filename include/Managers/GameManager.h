#pragma once

#include "Entities/HitEvaluator.h"
#include "Entities/SongClock.h"
#include "Entities/SongPlayer.h"
#include "Entities/MenuNavigator.h"
#include "Events/EventSongPlaybackStateChanged.h"
#include "Interfaces/ISongParser.h"
#include "Interfaces/IObserver.h"
#include <queue>

class GameManager : 
    public IObserver<EventSongPlaybackStateChanged>,
    public IObserver<EventSongChosen>{
    public:
        GameManager(
            ISongParser* songParser,
            SongClock* clock, 
            SongPlayer* player);
        bool loadSong(
            const String& mainPath,
            const String& backingPath);
        void startSong();
        void onSongPlaybackStateChanged(const EventSongPlaybackStateChanged& evt);
        void onSongChosen(const EventSongChosen& evt);
        void tick();

    private:
        ISongParser* _songParser;
        HitEvaluator* _hitEvaluator;
        SongClock* _songClock;
        std::queue<NoteInfo>* _mainTrack;
        std::queue<NoteInfo>* _backingTrack;
        SongPlayer* _songPlayer;
        bool _isSongPlaying;

        void onNotify(const EventSongPlaybackStateChanged& evt) override {
            onSongPlaybackStateChanged(evt);
        }

        void onNotify(const EventSongChosen& evt) override {
            onSongChosen(evt);
        }
};