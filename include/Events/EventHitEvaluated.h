#pragma once

#include "Enums/HitRating.h"
#include "Entities/NoteInfo.h"

class EventHitEvaluated{
    public:
        EventHitEvaluated(const HitRating& hitRating, const NoteInfo& note, bool hasNote);
        HitRating getHitRating() const;
        NoteInfo getNote() const;
        bool hasNote() const;

    private:
        HitRating _hitRating;
        NoteInfo _note;
        bool _hasNote;
};