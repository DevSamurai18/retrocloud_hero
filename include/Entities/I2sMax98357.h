#pragma once

#include "Interfaces/IAudioOutput.h"
#include <ESP_I2S.h>

class I2sMax98357 : public IAudioOutput{
    public:
        I2sMax98357(
            uint8_t bclk, 
            uint8_t ws, 
            uint8_t dout,
            uint32_t sampleRate);
        void setup() override;
        void playSound(const int16_t* samples, size_t sampleCount) override;

    private:
        uint8_t _bclk;
        uint8_t _ws;
        uint8_t _dout;
        I2SClass _i2s;
        uint32_t _sampleRate;
};