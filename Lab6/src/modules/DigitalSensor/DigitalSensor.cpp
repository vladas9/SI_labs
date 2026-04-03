//=============================================================================
// DigitalSensor.cpp - DS18B20 Digital Temperature Sensor Implementation
//=============================================================================

#include "DigitalSensor.h"

DigitalSensor::DigitalSensor(uint8_t dataPin)
    : oneWire(dataPin), sensors(&oneWire), lastReadValid(false)
{
}

void DigitalSensor::begin()
{
    sensors.begin();
    // Use 12-bit resolution (default); conversion time ~750 ms
    sensors.setResolution(12);
    // Block until conversion is complete (simpler for periodic task use)
    sensors.setWaitForConversion(true);
}

float DigitalSensor::readTempC()
{
    sensors.requestTemperatures();
    float t = sensors.getTempCByIndex(0);
    lastReadValid = (t != DEVICE_DISCONNECTED_C && t > -100.0f);
    return t;
}

bool DigitalSensor::isLastReadValid() const
{
    return lastReadValid;
}
