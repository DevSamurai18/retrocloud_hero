#include "Managers/ButtonManager.h"

#include "Configs/GameConfig.h"

ButtonManager::ButtonManager(){
    _buttons = new vector<IButton*>(NB_BUTTON);
}

void ButtonManager::assignButton(Button buttonId, IButton* button){
    if (!button){
        return;
    }

    _buttons->at(buttonId) = button;
}

void ButtonManager::registerObserver(IObserver<EventButtonInteracted>* observer){
    for (IButton* button : *_buttons){
        if (button){
            button->registerObserver(observer);
        }
    }
}

void ButtonManager::tick() {
    if (!_buttons){
        return;
    }

    for (IButton* button : *_buttons){
        if (button){
            button->tick();
        }
    }
}