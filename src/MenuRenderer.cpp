#include "MenuRenderer.h"

namespace KSJ
{

MenuRenderer::MenuRenderer(const char* title)
    : _title(title)
{
}

void MenuRenderer::draw(
    const MenuModel& model,
    IGraphicsDevice& display
) const
{
    display.clear();

    display.setTextSize(1);
    display.print(0, 0, _title);

    display.drawLine(
        0,
        10,
        127,
        10
    );

    for (
        uint8_t index = 0;
        index < model.itemCount();
        ++index
    )
    {
        const int16_t y =
            18 + static_cast<int16_t>(index * 14);

        const bool selected =
            index == model.selectedIndex();

        display.print(
            0,
            y,
            selected ? ">" : " "
        );

        display.print(
            12,
            y,
            model.itemAt(index).title
        );
    }

    display.update();
}

}