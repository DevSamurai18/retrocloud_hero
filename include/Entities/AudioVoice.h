#pragma once

#include "Enums/AudioChannel.h"

struct AudioVoice{
    public:
        bool isActive = false;
        AudioChannel channel = AudioChannel::Main;
        float phase = 0.0f;
        float phaseStep = 0.0f;
        float gain = 0.0f;
        uint32_t totalSamples = 0;
        uint32_t elapsedSamples = 0;
};