#pragma once

#include <Arduino.h>

class IAudioOutput{
    public:
        virtual ~IAudioOutput() = default;
        virtual void setup() = 0;
        virtual void playSound(const int16_t* samples, size_t sampleCount) = 0;

    private:


};