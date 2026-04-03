//=============================================================================
// Threshold.cpp - Threshold Alerting with Hysteresis and Debounce
//=============================================================================

#include "Threshold.h"

Threshold::Threshold(float thresholdHigh, float hysteresisBand, unsigned long debounceDurationMs)
    : threshHigh(thresholdHigh), hysteresis(hysteresisBand),
      debounceMs(debounceDurationMs),
      currentState(NORMAL), pendingStart(0)
{
}

void Threshold::reset()
{
    currentState = NORMAL;
    pendingStart = 0;
}

void Threshold::update(float value)
{
    unsigned long now = millis();

    switch (currentState)
    {
    case NORMAL:
        if (value > threshHigh)
        {
            currentState = PENDING_ALERT;
            pendingStart = now;
        }
        break;

    case PENDING_ALERT:
        if (value <= threshHigh)
        {
            // Bounced back — cancel
            currentState = NORMAL;
        }
        else if ((now - pendingStart) >= debounceMs)
        {
            currentState = ALERT;
        }
        break;

    case ALERT:
        if (value < (threshHigh - hysteresis))
        {
            currentState = PENDING_CLEAR;
            pendingStart = now;
        }
        break;

    case PENDING_CLEAR:
        if (value >= (threshHigh - hysteresis))
        {
            // Bounced back up — stay in ALERT
            currentState = ALERT;
        }
        else if ((now - pendingStart) >= debounceMs)
        {
            currentState = NORMAL;
        }
        break;
    }
}

bool Threshold::isAlert() const
{
    return currentState == ALERT || currentState == PENDING_CLEAR;
}

Threshold::State Threshold::getState() const
{
    return currentState;
}

const char *Threshold::getStatusStr() const
{
    switch (currentState)
    {
    case NORMAL:        return "OK     ";
    case PENDING_ALERT: return "PENDING";
    case ALERT:         return "ALERT! ";
    case PENDING_CLEAR: return "CLRING ";
    default:            return "??     ";
    }
}
