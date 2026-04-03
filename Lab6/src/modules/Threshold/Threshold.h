//=============================================================================
// Threshold.h - Threshold Alerting with Hysteresis and Debounce
// Implements binary alert detection with hysteresis band and software debounce
//=============================================================================

#ifndef THRESHOLD_H
#define THRESHOLD_H

#include <Arduino.h>

/**
 * @brief Alert state machine with hysteresis and debounce
 *
 * Alert activates when value > threshold.
 * Alert clears when value < (threshold - hysteresis).
 * Debounce: state must persist for debounceMs before the output changes.
 *
 * State machine:
 *  NORMAL  → PENDING_ALERT  (value exceeds threshold)
 *  PENDING_ALERT → ALERT    (persistent for debounceMs)
 *  ALERT   → PENDING_CLEAR  (value drops below threshold - hysteresis)
 *  PENDING_CLEAR → NORMAL   (persistent for debounceMs)
 */
class Threshold
{
public:
    enum State { NORMAL, PENDING_ALERT, ALERT, PENDING_CLEAR };

private:
    float threshHigh;       // Alert trigger level
    float hysteresis;       // Hysteresis band
    unsigned long debounceMs; // Debounce duration in ms

    State currentState;
    unsigned long pendingStart; // millis() when pending began

public:
    /**
     * @param thresholdHigh Temperature that triggers alert
     * @param hysteresisBand Hysteresis below threshold to clear alert
     * @param debounceDurationMs Minimum persistence time (ms) before state changes
     */
    Threshold(float thresholdHigh, float hysteresisBand, unsigned long debounceDurationMs);

    /** Reset to NORMAL state. */
    void reset();

    /**
     * Update the threshold with a new sample value.
     * Must be called regularly (e.g., every 100 ms).
     *
     * @param value Current sensor value
     */
    void update(float value);

    /** Returns true if alert is currently ACTIVE. */
    bool isAlert() const;

    /** Returns the current internal state. */
    State getState() const;

    /** Returns a short status string: "OK", "PENDING", "ALERT!", "CLEARING" */
    const char *getStatusStr() const;
};

#endif // THRESHOLD_H
