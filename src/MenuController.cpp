#include "MenuController.h"

namespace KSJ
{

MenuController::MenuController(MenuModel& model)
    : _model(model),
      _confirmationPending(false),
      _backPending(false)
{
}

void MenuController::update(NavigationEvent event)
{
    switch (event)
    {
        case NavigationEvent::Previous:
            _model.selectPrevious();
            break;

        case NavigationEvent::Next:
            _model.selectNext();
            break;

        case NavigationEvent::Confirm:
            _confirmationPending = true;
            break;

        case NavigationEvent::Back:
            _backPending = true;
            break;

        case NavigationEvent::None:
        default:
            break;
    }
}

bool MenuController::consumeConfirmation()
{
    if (!_confirmationPending)
    {
        return false;
    }

    _confirmationPending = false;
    return true;
}

bool MenuController::consumeBackRequest()
{
    if (!_backPending)
    {
        return false;
    }

    _backPending = false;
    return true;
}

}