//=============================================================================
// Button.h - Button Input Module Header
// Reusable debounced button input for any microcontroller platform
//=============================================================================

#ifndef BUTTON_H
#define BUTTON_H

#include <Arduino.h>

// Default debounce delay in milliseconds
static const uint8_t BUTTON_DEBOUNCE_MS = 50;

/**
 * @brief Button Input Class
 *
 * Provides abstraction for debounced button input.
 * Supports active-low buttons with internal pull-up resistors.
 * Detects press events (rising edge of logical press).
 */
class Button
{
private:
    uint8_t pin;                    // Button pin number
    bool activeLow;                 // true if button pulls LOW when pressed
    bool lastStableState;           // Last stable (debounced) reading
    bool lastRawState;              // Last raw reading
    unsigned long lastDebounceTime; // Timestamp for debounce
    bool pressDetected;             // One-shot press flag

public:
    /**
     * @brief Construct a new Button object
     *
     * @param buttonPin Pin number where button is connected
     * @param isActiveLow true if button is active-low (default: true)
     */
    Button(uint8_t buttonPin, bool isActiveLow = true);

    /**
     * @brief Initialize the button pin
     * Must be called in setup(). Enables internal pull-up for active-low.
     */
    void begin();

    /**
     * @brief Update button state (call every scan cycle)
     * Performs debounce and edge detection.
     */
    void update();

    /**
     * @brief Check if button was just pressed (one-shot)
     * Returns true only once per press event.
     *
     * @return true if a press event was detected since last call
     */
    bool wasPressed();

    /**
     * @brief Check if button is currently held down
     *
     * @return true if button is pressed (debounced)
     */
    bool isPressed() const;

    /**
     * @brief Get the raw digital reading of the button
     *
     * @return true if button is physically pressed
     */
    bool readRaw() const;

    /**
     * @brief Get the pin number
     *
     * @return uint8_t Pin number
     */
    uint8_t getPin() const;
};

#endif // BUTTON_H
