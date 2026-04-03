//=============================================================================
// Joystick.cpp - Joystick Switch Module Implementation
//=============================================================================

#include "Joystick.h"

Joystick::Joystick(uint8_t switchPin)
    : swPin(switchPin), lastState(false)
{
}

void Joystick::begin()
{
    pinMode(swPin, INPUT_PULLUP);
    lastState = false;
}

bool Joystick::isPressed() const
{
    return (digitalRead(swPin) == LOW);
}

bool Joystick::wasPressed()
{
    bool current = isPressed();
    bool edge    = (current && !lastState);
    lastState    = current;
    return edge;
}
