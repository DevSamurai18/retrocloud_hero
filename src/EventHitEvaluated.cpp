#include "Events/EventHitEvaluated.h"

EventHitEvaluated::EventHitEvaluated(const HitRating& hitRating, const NoteInfo& note, bool hasNote) :
    _hitRating(hitRating),
    _note(note),
    _hasNote(hasNote){
    //
}

HitRating EventHitEvaluated::getHitRating() const{
    return _hitRating;
}

NoteInfo EventHitEvaluated::getNote() const{
    return _note;
}

bool EventHitEvaluated::hasNote() const{
    return _hasNote;
}