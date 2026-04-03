//=============================================================================
// Relay.cpp - Relay Actuator Module Implementation
//=============================================================================

#include "Relay.h"

Relay::Relay(uint8_t relayPin)
    : pin(relayPin), state(false), toggleCount(0)
{
}

void Relay::begin()
{
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
    state = false;
    toggleCount = 0;
}

void Relay::turnOn()
{
    if (!state)
    {
        digitalWrite(pin, HIGH);
        state = true;
        toggleCount++;
    }
}

void Relay::turnOff()
{
    if (state)
    {
        digitalWrite(pin, LOW);
        state = false;
        toggleCount++;
    }
}

void Relay::setState(bool on)
{
    if (on) turnOn();
    else    turnOff();
}

bool Relay::getState() const
{
    return state;
}

uint32_t Relay::getToggleCount() const
{
    return toggleCount;
}
