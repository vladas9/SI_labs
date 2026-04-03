//=============================================================================
// Servo.cpp - Servo Actuator Module Implementation
// PWM-based servo control using ESP32 LEDC peripheral
//=============================================================================

#include "Servo.h"

Servo::Servo(uint8_t servoPin, uint8_t channel, uint32_t freqHz,
             uint8_t resolution, uint16_t minPulseUs, uint16_t maxPulseUs)
    : pin(servoPin), pwmChannel(channel), pwmFreq(freqHz),
      pwmRes(resolution), minUs(minPulseUs), maxUs(maxPulseUs),
      currentAngle(90.0f)
{
}

void Servo::begin()
{
    ledcSetup(pwmChannel, pwmFreq, pwmRes);
    ledcAttachPin(pin, pwmChannel);
    setAngle(90.0f);
}

void Servo::setAngle(float angle)
{
    if (angle < 0.0f)   angle = 0.0f;
    if (angle > 180.0f) angle = 180.0f;
    currentAngle = angle;

    float    pulseUs = (float)minUs + (angle / 180.0f) * (float)(maxUs - minUs);
    uint32_t maxDuty = (1u << pwmRes) - 1;
    uint32_t duty    = (uint32_t)((pulseUs / 20000.0f) * (float)maxDuty);
    ledcWrite(pwmChannel, duty);
}

float Servo::getAngle() const
{
    return currentAngle;
}
