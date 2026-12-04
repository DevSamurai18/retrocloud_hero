#pragma once

#include <queue>
#include "Entities/NoteInfo.h"
#include "Interfaces/ISongParser.h"

class SongParserCsv : public ISongParser{
    public:
        SongParserCsv();
        bool toNotes(const String& path, std::queue<NoteInfo>& notesOutput);
};