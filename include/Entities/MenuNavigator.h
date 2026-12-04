#pragma once

#include <Utilify/BasicVector.h>
#include "Interfaces/IObserver.h"
#include "Interfaces/IObservable.h"
#include "Events/EventButtonInteracted.h"
#include "Events/EventSongPlaybackStateChanged.h"
#include "Events/EventMenuIndexChanged.h"
#include "Events/EventSongChosen.h"
#include "Entities/Song.h"

class MenuNavigator : 
    public IObserver<EventButtonInteracted>,
    public IObserver<EventSongPlaybackStateChanged>,
    public IObservable<EventMenuIndexChanged>,
    public IObservable<EventSongChosen>{
    public:
        MenuNavigator();
        void loadSongList(const vector<Song>& songList);
        void onButtonInteracted(const EventButtonInteracted& evt);
        void onSongPlaybackStateChanged(const EventSongPlaybackStateChanged& evt);

        using IObservable<EventMenuIndexChanged>::registerObserver;
        using IObservable<EventSongChosen>::registerObserver;
        using IObservable<EventMenuIndexChanged>::notifyObservers;
        using IObservable<EventSongChosen>::notifyObservers;

    private:
        const vector<Song>* _songList;
        uint8_t _selectedIndex;
        bool _isSongPlaying;

        void onNotify(const EventButtonInteracted& evt) override {
            onButtonInteracted(evt);
        }

        void onNotify(const EventSongPlaybackStateChanged& evt) override {
            onSongPlaybackStateChanged(evt);
        }
};