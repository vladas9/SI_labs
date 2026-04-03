//=============================================================================
// AnalogSensor.cpp - KY-038 Analog Sound Sensor Implementation
//=============================================================================

#include "AnalogSensor.h"

AnalogSensor::AnalogSensor(uint8_t sensorPin, int adcResolution)
    : pin(sensorPin), adcMax(adcResolution)
{
}

void AnalogSensor::begin()
{
    // ADC pin is input by default; analogRead works without explicit pinMode on ESP32
}

int AnalogSensor::readRaw() const
{
    return analogRead(pin);
}

int AnalogSensor::rawToPercent(int rawAdc) const
{
    long pct = (long)rawAdc * 100 / adcMax;
    if (pct < 0)   pct = 0;
    if (pct > 100) pct = 100;
    return (int)pct;
}
