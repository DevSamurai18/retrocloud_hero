#pragma once

#include <Arduino.h>
#include "Interfaces/IObserver.h"
#include "Events/EventHitEvaluated.h"
#include "Events/EventScoreChanged.h"
#include "Events/EventMultiplierChanged.h"
#include "Events/EventSongPlaybackStateChanged.h"
#include "Interfaces/IObservable.h"
#include "Enums/HitRating.h"

class SongScore : 
    public IObserver<EventHitEvaluated>,
    public IObserver<EventSongPlaybackStateChanged>,
    public IObservable<EventScoreChanged>,
    public IObservable<EventMultiplierChanged>{
    public:
        SongScore();
        void onHitEvaluated(const EventHitEvaluated& evt);
        void onSongPlaybackStateChanged(const EventSongPlaybackStateChanged& evt);

        using IObservable<EventScoreChanged>::registerObserver;
        using IObservable<EventMultiplierChanged>::registerObserver;
        using IObservable<EventScoreChanged>::notifyObservers;
        using IObservable<EventMultiplierChanged>::notifyObservers;

    private:
        uint8_t _multiplier;
        uint8_t _comboCounter;
        uint16_t _score;

        uint16_t _getPoints(HitRating hitRating);

        void onNotify(const EventHitEvaluated& evt) override{
            onHitEvaluated(evt);
        }

        void onNotify(const EventSongPlaybackStateChanged& evt) override{
            onSongPlaybackStateChanged(evt);
        }
};