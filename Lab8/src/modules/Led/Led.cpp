//=============================================================================
// Led.cpp - LED Control Module Implementation
// Reusable LED control functionality for any microcontroller platform
//=============================================================================

#include "Led.h"

Led::Led(uint8_t ledPin, bool isActiveHigh)
    : pin(ledPin), activeHigh(isActiveHigh), currentState(false)
{
}

void Led::begin()
{
    pinMode(pin, OUTPUT);
    turnOff(); // Initialize LED to OFF state
}

void Led::turnOn()
{
    currentState = true;
    digitalWrite(pin, activeHigh ? HIGH : LOW);
}

void Led::turnOff()
{
    currentState = false;
    digitalWrite(pin, activeHigh ? LOW : HIGH);
}

void Led::toggle()
{
    if (currentState)
    {
        turnOff();
    }
    else
    {
        turnOn();
    }
}

void Led::setState(bool state)
{
    if (state)
    {
        turnOn();
    }
    else
    {
        turnOff();
    }
}

bool Led::getState() const
{
    return currentState;
}

uint8_t Led::getPin() const
{
    return pin;
}

void Led::blink(uint8_t times, uint16_t delayMs)
{
    for (uint8_t i = 0; i < times; i++)
    {
        turnOn();
        delay(delayMs);
        turnOff();
        delay(delayMs);
    }
}
