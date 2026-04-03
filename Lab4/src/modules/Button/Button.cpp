//=============================================================================
// Button.cpp - Button Input Module Implementation
// Reusable debounced button input for any microcontroller platform
//=============================================================================

#include "Button.h"

Button::Button(uint8_t buttonPin, bool isActiveLow)
    : pin(buttonPin), activeLow(isActiveLow),
      lastStableState(false), lastRawState(false),
      lastDebounceTime(0), pressDetected(false)
{
}

void Button::begin()
{
    if (activeLow)
    {
        pinMode(pin, INPUT_PULLUP); // Internal pull-up for active-low
    }
    else
    {
        pinMode(pin, INPUT); // External pull-down required
    }

    // Initialize stable state
    lastStableState = readRaw();
    lastRawState = lastStableState;
}

void Button::update()
{
    bool currentRaw = readRaw();
    unsigned long currentTime = millis();

    // If raw state changed, reset debounce timer
    if (currentRaw != lastRawState)
    {
        lastDebounceTime = currentTime;
        lastRawState = currentRaw;
    }

    // If debounce time has passed, accept the new state
    if ((currentTime - lastDebounceTime) >= BUTTON_DEBOUNCE_MS)
    {
        // Detect rising edge (not pressed -> pressed)
        if (currentRaw && !lastStableState)
        {
            pressDetected = true;
        }

        lastStableState = currentRaw;
    }
}

bool Button::wasPressed()
{
    if (pressDetected)
    {
        pressDetected = false;
        return true;
    }
    return false;
}

bool Button::isPressed() const
{
    return lastStableState;
}

bool Button::readRaw() const
{
    bool rawReading = digitalRead(pin);

    // Invert for active-low buttons (LOW = pressed)
    if (activeLow)
    {
        return !rawReading;
    }
    return rawReading;
}

uint8_t Button::getPin() const
{
    return pin;
}
