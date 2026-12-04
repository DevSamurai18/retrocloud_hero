#pragma once

#include "Enums/Button.h"
#include "Enums/ButtonAction.h"

class EventButtonInteracted{
    public:
        EventButtonInteracted(const Button& button, const ButtonAction& action);
        Button getButton() const;
        ButtonAction getAction() const;

    private:
        const Button _button;
        const ButtonAction _action;
};