#include "Entities/SongParserCsv.h"

#include <LittleFS.h>
#include "Configs/GameConfig.h"
#include "Constants.h"

namespace {
    Note midiToNote(uint8_t midiNote);
    bool parseCsvLine(const char* line, NoteInfo& outNote);
}

SongParserCsv::SongParserCsv(){
    //
}

bool SongParserCsv::toNotes(const String& path, std::queue<NoteInfo>& notesOutput) {
    std::queue<NoteInfo>().swap(notesOutput);

    File file = LittleFS.open(path, "r");
    if (!file) {
        return false;
    }

    char lineBuf[32];
    while (file.available()) {
        size_t len = file.readBytesUntil('\n', lineBuf, sizeof(lineBuf) - 1);
        lineBuf[len] = '\0';

        NoteInfo note;
        if (parseCsvLine(lineBuf, note)) {
            notesOutput.push(note);
        }
    }

    file.close();
    return !notesOutput.empty();
}

namespace {
    Note midiToNote(uint8_t midiNote){
        return (midiNote <= MAX_MIDI_NOTE) 
            ? static_cast<Note>(midiNote) 
            : Note::Invalid;
    }

    bool parseCsvLine(const char* line, NoteInfo& outNote) {
        if (!line || line[0] == '\0' || line[0] == '\r' || line[0] == '\n' || line[0] == '#') {
            return false;
        }

        const char* cursor = line;
        char* next = nullptr;

        uint32_t timeMs = strtoul(cursor, &next, 10);
        if (cursor == next || *next != ',') return false;

        cursor = next + 1;
        uint32_t button = strtoul(cursor, &next, 10);
        if (cursor == next || *next != ',' || button > NB_BUTTON -1) return false;

        cursor = next + 1;
        uint32_t note = strtoul(cursor, &next, 10);
        if (cursor == next || note > MAX_MIDI_NOTE) return false;

        outNote.timeMs = timeMs;
        outNote.button = static_cast<Button>(static_cast<uint8_t>(button));
        outNote.note = midiToNote(static_cast<uint8_t>(note));
        return true;
    }
}