//=============================================================================
// Servo.h - Servo Actuator Module Header
// PWM-based servo control using ESP32 LEDC peripheral (50 Hz, 16-bit)
//=============================================================================

#ifndef SERVO_MODULE_H
#define SERVO_MODULE_H

#include <Arduino.h>

/**
 * @brief Servo Actuator Class
 *
 * Drives a standard hobby servo (500–2500 µs pulse, 50 Hz) using the
 * ESP32 LEDC PWM peripheral.  Angle range is 0–180 degrees.
 * Call begin() once in setup(), then setAngle() at any time.
 */
class Servo
{
private:
    uint8_t  pin;
    uint8_t  pwmChannel;
    uint32_t pwmFreq;
    uint8_t  pwmRes;
    uint16_t minUs;
    uint16_t maxUs;
    float    currentAngle;

public:
    /**
     * @param servoPin   GPIO pin connected to servo signal wire
     * @param channel    LEDC channel (0–15)
     * @param freqHz     PWM frequency in Hz (50 for standard servo)
     * @param resolution LEDC resolution in bits (16 recommended)
     * @param minPulseUs Pulse width at 0° in µs (default 500)
     * @param maxPulseUs Pulse width at 180° in µs (default 2500)
     */
    Servo(uint8_t servoPin, uint8_t channel = 0,
          uint32_t freqHz = 50, uint8_t resolution = 16,
          uint16_t minPulseUs = 500, uint16_t maxPulseUs = 2500);

    /** Initialize LEDC channel and move to 90° centre. Must be called in setup(). */
    void begin();

    /**
     * @brief Set the servo angle.
     * @param angle Target angle in degrees (0.0–180.0, clamped)
     */
    void   setAngle(float angle);
    float  getAngle() const;
};

#endif // SERVO_MODULE_H
