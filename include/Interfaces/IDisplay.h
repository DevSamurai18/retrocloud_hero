#pragma once

#include "Interfaces/IUI.h"

class IDisplay : public IUI {
    public:
        virtual ~IDisplay() = default;
        virtual void setup() = 0;
        virtual void tick() = 0;
};