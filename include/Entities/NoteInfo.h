#pragma once

#include "Enums/Note.h"
#include "Enums/Button.h"

struct NoteInfo{
    public:
        uint32_t timeMs;
        Button button;
        Note note;
};