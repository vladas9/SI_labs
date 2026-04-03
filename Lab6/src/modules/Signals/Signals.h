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

void sig_setAnalogRaw(int rawAdc);
void sig_getAnalogRaw(int *rawAdc);

//=============================================================================
// Task 2 (DS18B20 Digital Acquisition) → Task 4 & Task 5
//=============================================================================

void sig_setDigitalTemp(float tempC, bool valid);
bool sig_getDigitalTemp(float *tempC);

struct ConditionedTempData
{
    float raw;          // Raw temperature from sensor
    float saturated;    // After saturation clamp
    float median;       // After median filter (3-sample)
    float weightedAvg;  // After weighted moving average
    bool  valid;        // False if sensor disconnected
};

void sig_setConditionedTemp(const ConditionedTempData &data);
ConditionedTempData sig_getConditionedTemp(void);

//=============================================================================
// Task 3 (Conditioning) → Task 4 & Task 5
//=============================================================================

struct ConditionedData
{
    int   raw;          // Raw ADC before any processing
    int   saturated;    // After saturation clamp
    int   median;       // After median filter
    float weightedAvg;  // After weighted moving average
    int   percent;      // Sound level mapped to 0-100 %
};

void sig_setConditioned(const ConditionedData &data);
ConditionedData sig_getConditioned(void);

//=============================================================================
// Task 4 (Threshold Alert) → Task 5 (Display)
//=============================================================================

struct AlertStatus
{
    bool        soundAlert;
    bool        tempAlert;
    const char *soundStr;
    const char *tempStr;
};

void sig_setAlerts(bool soundAlert, bool tempAlert,
                   const char *soundStr, const char *tempStr);
AlertStatus sig_getAlerts(void);

#endif // SIGNALS_H
