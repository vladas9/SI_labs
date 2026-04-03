//=============================================================================
// Joystick.cpp - Joystick Module Implementation
// Analog X/Y axes + push-button switch with deadzone and angle mapping
//=============================================================================

#include "Joystick.h"
#include <math.h>

Joystick::Joystick(uint8_t xAxisPin, uint8_t yAxisPin, uint8_t switchPin,
                   int centerVal, int deadzoneR)
    : xPin(xAxisPin), yPin(yAxisPin), swPin(switchPin),
      center(centerVal), deadzone(deadzoneR), lastSwState(false)
{
}

void Joystick::begin()
{
    pinMode(xPin,  INPUT);
    pinMode(yPin,  INPUT);
    pinMode(swPin, INPUT_PULLUP);
    lastSwState = false;
}

int Joystick::readX() const
{
    return analogRead(xPin);
}

int Joystick::readY() const
{
    return analogRead(yPin);
}

bool Joystick::isActive() const
{
    int   dx   = readX() - center;
    int   dy   = readY() - center;
    float dist = sqrtf((float)(dx * dx + dy * dy));
    return (dist > (float)deadzone);
}

float Joystick::getAngle() const
{
    int   dx  = readX() - center;
    int   dy  = readY() - center;
    float rad = atan2f((float)dy, (float)dx);
    float deg = rad * 180.0f / (float)M_PI;
    if (deg < 0.0f) deg += 360.0f;
    // Map full 0–360° range to 0–180° servo range
    return deg / 2.0f;
}

bool Joystick::isPressed() const
{
    return (digitalRead(swPin) == LOW);
}

bool Joystick::wasPressed()
{
    bool current  = isPressed();
    bool edge     = (current && !lastSwState);
    lastSwState   = current;
    return edge;
}
