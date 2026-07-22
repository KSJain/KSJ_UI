#pragma once

#include <Arduino.h>

namespace KSJ
{

enum class NavigationEvent : uint8_t
{
    None,
    Previous,
    Next,
    Confirm,
    Back
};

}