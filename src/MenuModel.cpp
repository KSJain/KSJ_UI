#include "MenuModel.h"

namespace KSJ
{

MenuModel::MenuModel(
    const MenuItem* items,
    uint8_t itemCount
)
    : _items(items),
      _itemCount(itemCount),
      _selectedIndex(0)
{
}

const MenuItem& MenuModel::selectedItem() const
{
    return _items[_selectedIndex];
}

const MenuItem& MenuModel::itemAt(uint8_t index) const
{
    return _items[index];
}

uint8_t MenuModel::selectedIndex() const
{
    return _selectedIndex;
}

uint8_t MenuModel::itemCount() const
{
    return _itemCount;
}

void MenuModel::selectPrevious()
{
    if (_itemCount == 0)
    {
        return;
    }

    if (_selectedIndex == 0)
    {
        _selectedIndex = _itemCount - 1;
    }
    else
    {
        --_selectedIndex;
    }
}

void MenuModel::selectNext()
{
    if (_itemCount == 0)
    {
        return;
    }

    _selectedIndex =
        (_selectedIndex + 1) % _itemCount;
}

}