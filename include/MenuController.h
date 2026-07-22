#pragma once

#include "MenuModel.h"
#include "NavigationEvent.h"

namespace KSJ
{

class MenuController
{
public:
    explicit MenuController(MenuModel& model);

    void update(NavigationEvent event);

    bool consumeConfirmation();

    bool consumeBackRequest();

private:
    MenuModel& _model;

    bool _confirmationPending;
    bool _backPending;
};

}