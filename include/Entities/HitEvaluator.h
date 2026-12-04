#pragma once

#include <Utilify/BasicVector.h>
#include "Interfaces/IObserver.h"
#include "Interfaces/IObservable.h"
#include "Events/EventButtonInteracted.h"
#include "Events/EventHitEvaluated.h"
#include "Events/EventIncomingNotesFound.h"
#include "Events/EventSongTimeChanged.h"

class HitEvaluator : 
    public IObserver<EventButtonInteracted>, 
    public IObserver<EventIncomingNotesFound>, 
    public IObserver<EventSongTimeChanged>, 
    public IObservable<EventHitEvaluated>{
    public:
        HitEvaluator();
        void onButtonInteracted(const EventButtonInteracted& evt);
        void onIncomingNotesFound(const EventIncomingNotesFound& evt);
        void onSongTimeChanged(const EventSongTimeChanged& evt);

    private:
        vector<NoteInfo>* _incomingNotes;
        uint32_t _songTimeMs;

        void _evaluate(Button lane);
        void _removeExpiredNotes();

        void onNotify(const EventButtonInteracted& evt) override{
            onButtonInteracted(evt);
        }

        void onNotify(const EventIncomingNotesFound& evt) override{
            onIncomingNotesFound(evt);
        }

        void onNotify(const EventSongTimeChanged& evt) override{
            onSongTimeChanged(evt);
        }

};