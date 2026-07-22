#include <Arduino.h>
#include <Wire.h>

#include <InputEvent.h>
#include <KSJ_RotaryEncoder.h>

#include <KSJ_SSD1306Display.h>

#include <MenuController.h>
#include <MenuItem.h>
#include <MenuModel.h>
#include <MenuRenderer.h>
#include <NavigationEvent.h>

namespace Pins
{
    constexpr uint8_t SDA = 21;
    constexpr uint8_t SCL = 22;

    constexpr uint8_t ROTARY_CLK = 27;
    constexpr uint8_t ROTARY_DT = 26;
    constexpr uint8_t ROTARY_SW = 25;
}

namespace DisplayConfig
{
    constexpr uint8_t WIDTH = 128;
    constexpr uint8_t HEIGHT = 64;
    constexpr uint8_t ADDRESS = 0x3C;
}

enum class AppScreen : uint8_t
{
    Menu,
    Selection
};

KSJ::SSD1306Display display(
    DisplayConfig::WIDTH,
    DisplayConfig::HEIGHT,
    DisplayConfig::ADDRESS
);

KSJ::RotaryEncoder encoder(
    Pins::ROTARY_CLK,
    Pins::ROTARY_DT,
    Pins::ROTARY_SW
);

const KSJ::MenuItem menuItems[] =
{
    { "Dashboard" },
    { "Settings" },
    { "About" }
};

constexpr uint8_t MENU_ITEM_COUNT =
    sizeof(menuItems) / sizeof(menuItems[0]);

KSJ::MenuModel menuModel(
    menuItems,
    MENU_ITEM_COUNT
);

KSJ::MenuController menuController(menuModel);

KSJ::MenuRenderer menuRenderer(
    "Prototype Box v1"
);

AppScreen currentScreen = AppScreen::Menu;

KSJ::NavigationEvent navigationEventFrom(
    KSJ::InputEvent inputEvent
)
{
    switch (inputEvent)
    {
        case KSJ::InputEvent::RotateLeft:
            return KSJ::NavigationEvent::Previous;

        case KSJ::InputEvent::RotateRight:
            return KSJ::NavigationEvent::Next;

        case KSJ::InputEvent::ButtonDown:
            return KSJ::NavigationEvent::Confirm;

        case KSJ::InputEvent::ButtonUp:
        case KSJ::InputEvent::None:
        default:
            return KSJ::NavigationEvent::None;
    }
}

void drawSelectionScreen()
{
    display.clear();

    display.setTextSize(1);
    display.print(
        0,
        0,
        "Selected:"
    );

    display.drawLine(
        0,
        10,
        127,
        10
    );

    display.setTextSize(2);
    display.print(
        0,
        20,
        menuModel.selectedItem().title
    );

    display.setTextSize(1);
    display.print(
        0,
        52,
        "Press to return"
    );

    display.update();
}

void drawCurrentScreen()
{
    switch (currentScreen)
    {
        case AppScreen::Menu:
            menuRenderer.draw(
                menuModel,
                display
            );
            break;

        case AppScreen::Selection:
            drawSelectionScreen();
            break;
    }
}

void handleMenuInput(
    KSJ::NavigationEvent navigationEvent
)
{
    menuController.update(navigationEvent);

    if (menuController.consumeConfirmation())
    {
        currentScreen = AppScreen::Selection;

        Serial.print("Opened: ");
        Serial.println(
            menuModel.selectedItem().title
        );
    }
    else
    {
        Serial.print("Highlighted: ");
        Serial.println(
            menuModel.selectedItem().title
        );
    }

    drawCurrentScreen();
}

void handleSelectionInput(
    KSJ::NavigationEvent navigationEvent
)
{
    if (navigationEvent != KSJ::NavigationEvent::Confirm)
    {
        return;
    }

    currentScreen = AppScreen::Menu;

    Serial.println("Returned to menu");

    drawCurrentScreen();
}

void setup()
{
    Serial.begin(115200);
    delay(200);

    Serial.println();
    Serial.println("KSJ_UI Basic_Menu");

    Wire.begin(
        Pins::SDA,
        Pins::SCL
    );

    if (!display.begin())
    {
        Serial.println(
            "Display initialization failed."
        );

        while (true)
        {
            delay(1000);
        }
    }

    encoder.begin();

    drawCurrentScreen();

    Serial.println("Display: ready");
    Serial.println("Input: ready");
    Serial.println("UI: ready");
}

void loop()
{
    const KSJ::InputEvent inputEvent =
        encoder.update();

    const KSJ::NavigationEvent navigationEvent =
        navigationEventFrom(inputEvent);

    if (navigationEvent == KSJ::NavigationEvent::None)
    {
        return;
    }

    switch (currentScreen)
    {
        case AppScreen::Menu:
            handleMenuInput(navigationEvent);
            break;

        case AppScreen::Selection:
            handleSelectionInput(navigationEvent);
            break;
    }
}