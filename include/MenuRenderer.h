#pragma once

#include <Arduino.h>

#include <IGraphicsDevice.h>

#include "MenuModel.h"

namespace KSJ
{

class MenuRenderer
{
public:
    explicit MenuRenderer(
        const char* title = "Menu"
    );

    void draw(
        const MenuModel& model,
        IGraphicsDevice& display
    ) const;

private:
    const char* _title;
};

}