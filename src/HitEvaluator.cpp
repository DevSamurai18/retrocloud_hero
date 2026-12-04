#include "Entities/HitEvaluator.h"

#include "Configs/GameConfig.h"

HitEvaluator::HitEvaluator() :
    _incomingNotes(new vector<NoteInfo>()),
    _songTimeMs(0){
    //
}

// From IButton
void HitEvaluator::onButtonInteracted(const EventButtonInteracted& evt){
    if (evt.getAction() == ButtonAction::Released){
        return;
    }

    _evaluate(evt.getButton());
}

// From SongPlayer
void HitEvaluator::onIncomingNotesFound(const EventIncomingNotesFound& evt){
    vector<NoteInfo> incomingNotes = evt.getIncomingNotes();
    for (const NoteInfo& note : incomingNotes) {
        _incomingNotes->push_back(note);
    }
}

// From SongClock
void HitEvaluator::onSongTimeChanged(const EventSongTimeChanged& evt){
    _songTimeMs = evt.getSongTime();
    _removeExpiredNotes();
}

void HitEvaluator::_evaluate(Button lane){
    if (!_incomingNotes){
        return;
    }

    HitRating rating = HitRating::Miss;
    NoteInfo ratedNote{};
    int32_t currentDiff = 0;
    bool noteFound = false;

    vector<NoteInfo>::iterator i = _incomingNotes->begin();
    while (i != _incomingNotes->end()) {

        const NoteInfo& currentNote = *i;
        if (currentNote.button != lane){
            ++i;
            continue;
        }

        currentDiff = std::abs(
            static_cast<int32_t>(_songTimeMs) - 
            static_cast<int32_t>(currentNote.timeMs)
        );
        const int32_t expiredTimeMs = static_cast<int32_t>(GOOD_THRESHOLD_MS);

        if (currentDiff <= expiredTimeMs){
            ratedNote = currentNote;
            noteFound = true;
            _incomingNotes->erase(i);
            break;
        }

        ++i;
    }

    if (noteFound){
        if (currentDiff <= static_cast<int32_t>(PERFECT_THRESHOLD_MS)) {
            rating = HitRating::Perfect;
        } else if (currentDiff <= static_cast<int32_t>(GREAT_THRESHOLD_MS)) {
            rating = HitRating::Great;
        } else if (currentDiff <= static_cast<int32_t>(GOOD_THRESHOLD_MS)) {
            rating = HitRating::Good;
        }
    }

    EventHitEvaluated evt(rating, ratedNote, noteFound);
    notifyObservers(evt);
}

void HitEvaluator::_removeExpiredNotes(){
    if (!_incomingNotes) {
        return;
    }

    vector<NoteInfo>::iterator i = _incomingNotes->begin();
    while (i != _incomingNotes->end()) {

        const NoteInfo& currentNote = *i;
        const int32_t noteTime = static_cast<int32_t>(currentNote.timeMs);
        const int32_t songTime = static_cast<int32_t>(_songTimeMs);
        const int32_t expiredTimeMs = static_cast<int32_t>(GOOD_THRESHOLD_MS);

        if ((songTime - noteTime) > expiredTimeMs){
            i =_incomingNotes->erase(i);
        }
        else{
            ++i;
        }
    }
}