#pragma once

#include "Events/EventButtonInteracted.h"
#include "Events/EventHitEvaluated.h"
#include "Events//EventIncomingNotesFound.h"
#include "Events/EventSongTimeChanged.h"
#include "Events/EventSongPlaybackStateChanged.h"
#include "Events/EventMenuIndexChanged.h"
#include "Events/EventScoreChanged.h"
#include "Events/EventMultiplierChanged.h"
#include "Interfaces/IObserver.h"

class IUI :
    public IObserver<EventButtonInteracted>,
    public IObserver<EventHitEvaluated>,
    public IObserver<EventIncomingNotesFound>,
    public IObserver<EventSongTimeChanged>,
    public IObserver<EventSongPlaybackStateChanged>,
    public IObserver<EventMenuIndexChanged>,
    public IObserver<EventScoreChanged>,
    public IObserver<EventMultiplierChanged>{
    public:
        virtual ~IUI() = default;
        virtual void showHud() = 0;
        virtual void showMenu() = 0;
        virtual void updateSongNameList(const vector<String>& songList ) = 0;
        virtual void onButtonInteracted(const EventButtonInteracted& evt) = 0;
        virtual void onHitEvaluated(const EventHitEvaluated& evt) = 0;
        virtual void onIncomingNotesFound(const EventIncomingNotesFound& evt) = 0;
        virtual void onSongTimeChanged(const EventSongTimeChanged& evt) = 0;
        virtual void onSongPlaybackStateChanged(const EventSongPlaybackStateChanged& evt) = 0;
        virtual void onMenuIndexChanged(const EventMenuIndexChanged& evt) = 0;
        virtual void onScoreChanged(const EventScoreChanged& evt) = 0;
        virtual void onMultiplierChanged(const EventMultiplierChanged& evt) = 0;


    private:
        void onNotify(const EventSongTimeChanged& evt) override {
            onSongTimeChanged(evt);
        }

        void onNotify(const EventIncomingNotesFound& evt) override {
            onIncomingNotesFound(evt);
        }

        void onNotify(const EventButtonInteracted& evt) override {
            onButtonInteracted(evt);
        }

        void onNotify(const EventHitEvaluated& evt) override {
            onHitEvaluated(evt);
        }

        void onNotify(const EventSongPlaybackStateChanged& evt) override {
            onSongPlaybackStateChanged(evt);
        }

        void onNotify(const EventMenuIndexChanged& evt) override {
            onMenuIndexChanged(evt);
        }

        void onNotify(const EventScoreChanged& evt) override {
            onScoreChanged(evt);
        }

        void onNotify(const EventMultiplierChanged& evt) override {
            onMultiplierChanged(evt);
        }
};