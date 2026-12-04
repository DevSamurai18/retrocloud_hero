#pragma once

#include <Utilify/BasicVector.h>
#include "Entities/NoteInfo.h"

class EventIncomingNotesFound{
    public:
        EventIncomingNotesFound(const vector<NoteInfo> incomingNotes);
        vector<NoteInfo> getIncomingNotes() const;

    private:
        vector<NoteInfo> _incomingNotes;

};