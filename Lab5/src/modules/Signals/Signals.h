//=============================================================================
// Signals.h - Mutex-protected shared state between FreeRTOS tasks
// All inter-task communication goes through setter/getter functions
//=============================================================================

#ifndef SIGNALS_H
#define SIGNALS_H

#include <Arduino.h>

#if defined(__AVR__)
#include <Arduino_FreeRTOS.h>
#include <semphr.h>
#else
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#endif

/** Initialise the mutex. Call once before starting the scheduler. */
void signals_init(void);

//=============================================================================
// Task 1 (KY-038 Analog Acquisition) → Task 3 (Conditioning)
//=============================================================================

/** Publish raw ADC value from KY-038 sound sensor. */
void sig_setAnalogRaw(int rawAdc);

/** Read latest raw ADC value. Returns true if a new sample was posted. */
bool sig_getAnalogRaw(int *rawAdc);

//=============================================================================
// Task 2 (DS18B20 Digital Acquisition) → Task 4 & Task 5
//=============================================================================

/** Publish DS18B20 temperature. valid=false when sensor is disconnected. */
void sig_setDigitalTemp(float tempC, bool valid);

/** Read DS18B20 temperature. Returns true if valid. */
bool sig_getDigitalTemp(float *tempC);

//=============================================================================
// Task 3 (Conditioning) → Task 4 & Task 5
//=============================================================================

struct ConditionedData
{
    int   saturated;    // After saturation clamp
    int   median;       // After median filter
    float weightedAvg;  // After weighted moving average
    int   percent;      // Sound level mapped to 0-100 %
};

/** Publish conditioned KY-038 values. */
void sig_setConditioned(const ConditionedData &data);

/** Read conditioned values. */
ConditionedData sig_getConditioned(void);

//=============================================================================
// Task 4 (Threshold) → Task 5 (Display)
//=============================================================================

struct AlertStatus
{
    bool        soundAlert;   // KY-038 above threshold
    bool        tempAlert;    // DS18B20 above threshold
    const char *soundStr;     // Short status string (7 chars): "OK     " / "ALERT! "
    const char *tempStr;
};

/** Publish current alert states (strings must point to static storage). */
void sig_setAlerts(bool soundAlert, bool tempAlert,
                   const char *soundStr, const char *tempStr);

/** Read current alert states. */
AlertStatus sig_getAlerts(void);

#endif // SIGNALS_H
