#include "Entities/Key.h"

Key::Key(Button id, uint8_t pin, uint32_t debounceMs) : 
    _id(id),
    _pin(pin),
    _stableState(HIGH),
    _lastState(HIGH),
    _debounceMs(debounceMs),
    _lastDebounceMs(0){
    //
}

void Key::setup(){
    pinMode(_pin, INPUT_PULLUP);
    const int initial = digitalRead(_pin);
    _stableState = initial;
    _lastState = initial;
    _lastDebounceMs = millis();
}

void Key::tick(){
    const int currentState = digitalRead(_pin);
    const uint32_t now = millis();

    if (currentState != _lastState) {
        _lastState = currentState;
        _lastDebounceMs = now;
    }

    if ((now - _lastDebounceMs) >= _debounceMs 
        && currentState != _stableState) {

        _stableState = currentState;

        if (_stableState == LOW) {
            _onPressed();
        } else {
            _onReleased();
        }
    }
}

void Key::_onPressed(){
    EventButtonInteracted evt(_id, ButtonAction::Pressed);
    notifyObservers(evt);
}

void Key::_onReleased(){
    EventButtonInteracted evt(_id, ButtonAction::Released);
    notifyObservers(evt);
}