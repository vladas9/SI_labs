//=============================================================================
// DigitalSensor.h - DS18B20 Digital Temperature Sensor (1-Wire)
// Reads temperature via Dallas 1-Wire protocol
//=============================================================================

#ifndef DIGITAL_SENSOR_H
#define DIGITAL_SENSOR_H

#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>

/**
 * @brief DS18B20 Digital Temperature Sensor (1-Wire)
 *
 * Wraps the DallasTemperature / OneWire libraries.
 * Resolution: 0.0625°C (12-bit). Conversion time: ~750 ms max.
 *
 * Note: readTempC() blocks for conversion (~750 ms at 12-bit).
 * Call it only from a task with a long enough period (>= 1000 ms).
 */
class DigitalSensor
{
private:
    OneWire          oneWire;
    DallasTemperature sensors;
    bool             lastReadValid;

public:
    /**
     * @param dataPin 1-Wire data pin connected to DS18B20 DQ
     */
    explicit DigitalSensor(uint8_t dataPin);

    /** Initialize and detect the sensor. Must be called in setup(). */
    void begin();

    /**
     * Request and read temperature in °C.
     * Returns DEVICE_DISCONNECTED_C (-127) on failure.
     */
    float readTempC();

    /** Returns true if the last read returned a valid temperature. */
    bool isLastReadValid() const;
};

// Sentinel value returned by DallasTemperature on read error
#ifndef DS18B20_DISCONNECTED
#define DS18B20_DISCONNECTED (-127.0f)
#endif

#endif // DIGITAL_SENSOR_H
