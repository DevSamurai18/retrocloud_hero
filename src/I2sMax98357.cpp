#include "Entities/I2sMax98357.h"

I2sMax98357::I2sMax98357(
    uint8_t bclk, 
    uint8_t ws, 
    uint8_t dout,
    uint32_t sampleRate) :
    _bclk(bclk),
    _ws(ws),
    _dout(dout),
    _sampleRate(sampleRate){
    //
}

void I2sMax98357::setup(){
    _i2s.setPins(_bclk, _ws, _dout, -1, -1); 
    _i2s.begin(
        I2S_MODE_STD, 
        _sampleRate,
        I2S_DATA_BIT_WIDTH_16BIT,
        I2S_SLOT_MODE_MONO);
}

void I2sMax98357::playSound(const int16_t* samples, size_t sampleCount) {
    if (samples == nullptr || sampleCount == 0) {
        return;
    }

    size_t bytesToWrite = sampleCount * sizeof(int16_t);
    _i2s.write(
        reinterpret_cast<const uint8_t*>(samples),
         bytesToWrite); 
}