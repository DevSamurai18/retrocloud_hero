#pragma once

#include "Interfaces/IButton.h"
#include "Interfaces/IObserver.h"
#include "Enums/Button.h"
#include "Events/EventButtonInteracted.h"
#include "Utilify/BasicVector.h"

class ButtonManager {
    public:
        ButtonManager();
        void assignButton(Button buttonId, IButton* button);
        void registerObserver(IObserver<EventButtonInteracted>* observer);
        void tick();

    private:
        vector<IButton*>* _buttons;
};