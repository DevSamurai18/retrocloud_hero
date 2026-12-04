#pragma once

#include "Interfaces/IObservable.h"
#include "Events/EventButtonInteracted.h"

class IButton : public IObservable<EventButtonInteracted>{
    public:
        virtual ~IButton() = default;
        virtual void setup() = 0;
        virtual void tick() = 0;
};