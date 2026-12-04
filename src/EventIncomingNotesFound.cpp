#include "Events/EventIncomingNotesFound.h"

EventIncomingNotesFound::EventIncomingNotesFound(vector<NoteInfo> incomingNotes) :
    _incomingNotes(incomingNotes){
    //
}

vector<NoteInfo> EventIncomingNotesFound::getIncomingNotes() const {
    return _incomingNotes;
}