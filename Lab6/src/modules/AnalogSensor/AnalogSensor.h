//=============================================================================
// AnalogSensor.h - KY-038 Analog Sound Sensor Module (ESP32 ADC)
// Reads raw ADC value (0-4095, 12-bit) and maps to sound level percentage
//=============================================================================

#ifndef ANALOG_SENSOR_H
#define ANALOG_SENSOR_H

#include <Arduino.h>

/**
 * @brief KY-038 Analog Sound Sensor
 *
 * KY-038 outputs an analog voltage proportional to sound amplitude.
 * ESP32: 12-bit ADC (0-4095), 3.3V reference.
 * Raw ADC = 0  → silence
 * Raw ADC = 4095 → maximum sound level
 *
 * Use readRaw() for signal conditioning pipeline.
 * Use rawToPercent() for human-readable level display.
 */
class AnalogSensor
{
private:
    uint8_t pin;
    int     adcMax;

public:
    /**
     * @param sensorPin ADC pin connected to KY-038 analog output (A0)
     * @param adcResolution Maximum ADC value (default: 4095 for ESP32 12-bit)
     */
    AnalogSensor(uint8_t sensorPin, int adcResolution = 4095);

    /** Initialize the ADC pin. Must be called in setup(). */
    void begin();

    /** Read the raw ADC value (0..adcMax). */
    int readRaw() const;

    /**
     * Map a raw ADC value to a percentage (0-100).
     * @param rawAdc Raw ADC value
     * @return Sound level 0-100 %
     */
    int rawToPercent(int rawAdc) const;
};

#endif // ANALOG_SENSOR_H
