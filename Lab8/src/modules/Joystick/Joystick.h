//=============================================================================
// Joystick.h - Joystick Module Header
// Analog X/Y axes + push-button switch with deadzone and edge detection
//=============================================================================

#ifndef JOYSTICK_H
#define JOYSTICK_H

#include <Arduino.h>

/**
 * @brief Joystick Module Class
 *
 * Reads a two-axis analog joystick with push-button:
 *  - X / Y axes via ADC (0–4095 on ESP32 12-bit)
 *  - Switch via digital GPIO (active LOW, internal pull-up)
 *
 * getAngle() converts joystick direction to a 0–180° servo angle.
 * isActive() checks if the joystick is pushed outside the deadzone.
 * wasPressed() provides rising-edge detection on the switch.
 */
class Joystick
{
private:
    uint8_t xPin;
    uint8_t yPin;
    uint8_t swPin;
    int     center;
    int     deadzone;
    bool    lastSwState;

public:
    /**
     * @param xAxisPin  ADC pin for X axis
     * @param yAxisPin  ADC pin for Y axis
     * @param switchPin GPIO pin for push-button (active LOW)
     * @param centerVal ADC value at rest position (default 1860)
     * @param deadzoneR Radius around center to ignore (default 400)
     */
    Joystick(uint8_t xAxisPin, uint8_t yAxisPin, uint8_t switchPin,
             int centerVal = 1860, int deadzoneR = 400);

    /** Initialize all pins. Must be called in setup(). */
    void begin();

    int  readX() const;
    int  readY() const;

    /**
     * @return true if joystick is displaced beyond the deadzone
     */
    bool isActive() const;

    /**
     * @brief Map joystick direction to servo angle.
     * @return Angle 0.0–180.0 degrees derived from atan2(y, x)
     */
    float getAngle() const;

    bool isPressed() const;

    /**
     * @brief Rising-edge detection — true once per button press.
     * Must be polled regularly.
     */
    bool wasPressed();
};

#endif // JOYSTICK_H
