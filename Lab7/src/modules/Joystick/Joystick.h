//=============================================================================
// Joystick.h - Joystick Switch Module Header
// Edge-detecting push-button (joystick click) via GPIO with INPUT_PULLUP
//=============================================================================

#ifndef JOYSTICK_H
#define JOYSTICK_H

#include <Arduino.h>

/**
 * @brief Joystick Switch Class
 *
 * Reads the joystick push-button (active LOW, internal pull-up).
 * Provides edge detection — wasPressed() returns true only once per press.
 */
class Joystick
{
private:
    uint8_t swPin;
    bool    lastState;

public:
    /**
     * @param switchPin GPIO pin connected to joystick SW (active LOW)
     */
    Joystick(uint8_t switchPin);

    /** Initialize the switch pin. Must be called in setup(). */
    void begin();

    /** @return true while button is held down */
    bool isPressed() const;

    /**
     * @brief Rising-edge detection — true once per press.
     * Must be polled regularly (e.g. every 50 ms).
     */
    bool wasPressed();
};

#endif // JOYSTICK_H
