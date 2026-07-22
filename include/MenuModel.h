
#pragma once

#include <Arduino.h>

#include "MenuItem.h"

namespace KSJ
{

class MenuModel
{
public:
    MenuModel(
        const MenuItem* items,
        uint8_t itemCount
    );

    const MenuItem& selectedItem() const;

    const MenuItem& itemAt(uint8_t index) const;

    uint8_t selectedIndex() const;

    uint8_t itemCount() const;

    void selectPrevious();

    void selectNext();

private:
    const MenuItem* _items;
    uint8_t _itemCount;
    uint8_t _selectedIndex;
};

}