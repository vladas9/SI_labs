//=============================================================================
// Relay.h - Relay Actuator Module Header
// Binary (ON/OFF) relay control via a single GPIO pin
//=============================================================================

#ifndef RELAY_H
#define RELAY_H

#include <Arduino.h>

/**
 * @brief Relay Actuator Class
 *
 * Provides binary ON/OFF control for a relay module.
 * Tracks relay state and toggle count internally.
 */
class Relay
{
private:
    uint8_t  pin;
    bool     state;
    uint32_t toggleCount;

public:
    /**
     * @param relayPin GPIO pin connected to relay IN
     */
    Relay(uint8_t relayPin);

    /** Initialize the relay pin and set to OFF. Must be called in setup(). */
    void begin();

    void turnOn();
    void turnOff();

    /**
     * @brief Set relay to given state
     * @param on true = ON, false = OFF
     */
    void setState(bool on);

    bool     getState()       const;
    uint32_t getToggleCount() const;
};

#endif // RELAY_H
