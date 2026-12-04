#pragma once

#include <Arduino.h>
#include <queue>

class NoteInfo;

class ISongParser{
    public:
        virtual ~ISongParser() = default;
        virtual bool toNotes(const String& path, std::queue<NoteInfo>& notesOutput) = 0;
};