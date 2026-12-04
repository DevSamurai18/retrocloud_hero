#include "Events/EventButtonInteracted.h"


EventButtonInteracted::EventButtonInteracted(
    const Button& button, 
    const ButtonAction& action) :
    _button(button),
    _action(action){
    //
}
Button EventButtonInteracted::getButton() const {
    return _button;
}
ButtonAction EventButtonInteracted::getAction() const {
    return _action;
}
