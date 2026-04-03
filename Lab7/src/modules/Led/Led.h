//=============================================================================
// Led.h - LED Control Module Header
// Reusable LED control functionality for any microcontroller platform
//=============================================================================

#ifndef LED_H
#define LED_H

#include <Arduino.h>

/**
 * @brief LED Control Class
 *
 * Provides abstraction for LED control operations.
 * Can be reused across different projects and platforms.
 */
class Led
{
private:
    uint8_t pin;       // LED pin number
    bool activeHigh;   // true if LED is active high, false if active low
    bool currentState; // Current LED state

public:
    /**
     * @brief Construct a new Led object
     *
     * @param ledPin Pin number where LED is connected
     * @param isActiveHigh true if LED turns on with HIGH, false if with LOW
     */
    Led(uint8_t ledPin, bool isActiveHigh = true);

    /**
     * @brief Initialize the LED pin
     * Must be called in setup()
     */
    void begin();

    /**
     * @brief Turn LED on
     */
    void turnOn();

    /**
     * @brief Turn LED off
     */
    void turnOff();

    /**
     * @brief Toggle LED state
     */
    void toggle();

    /**
     * @brief Set LED to specific state
     *
     * @param state true for ON, false for OFF
     */
    void setState(bool state);

    /**
     * @brief Get current LED state
     *
     * @return true if LED is ON, false if OFF
     */
    bool getState() const;

    /**
     * @brief Get the pin number
     *
     * @return uint8_t Pin number
     */
    uint8_t getPin() const;

    /**
     * @brief Blink LED
     *
     * @param times Number of blinks
     * @param delayMs Delay between blinks in milliseconds
     */
    void blink(uint8_t times, uint16_t delayMs = 200);
};

#endif // LED_H
