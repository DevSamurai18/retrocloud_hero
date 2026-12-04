#pragma once

#include <Arduino.h>
#include "Interfaces/IButton.h"
#include "Configs/ButtonConfig.h"

class Key : public IButton{
    public:
        Key(Button id, uint8_t pin, uint32_t debounceMs = DEFAULT_DEBOUNCE);
        void setup() override;
        void tick() override;

    private:
        Button _id;
        uint8_t _pin;
        int _stableState;
        int _lastState;
        uint32_t _debounceMs;
        uint32_t _lastDebounceMs;

        void _onPressed();
        void _onReleased();
};