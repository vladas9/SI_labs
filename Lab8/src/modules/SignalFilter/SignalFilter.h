//=============================================================================
// SignalFilter.h - Analog Signal Filter Module Header
// Pipeline: Saturation → Median filter → EMA + Ramp helper
//=============================================================================

#ifndef SIGNAL_FILTER_H
#define SIGNAL_FILTER_H

#include <Arduino.h>

#ifndef MEDIAN_WINDOW
#define MEDIAN_WINDOW 5
#endif
#ifndef EMA_ALPHA
#define EMA_ALPHA 0.3f
#endif

/**
 * @brief Analog Signal Filter Class
 *
 * Three-stage conditioning pipeline for floating-point sensor values:
 *  1. Saturation  – clamp to [satMin, satMax]
 *  2. Median      – sliding window (MEDIAN_WINDOW samples), removes outliers
 *  3. EMA         – exponential moving average, smooths remaining noise
 *
 * Also provides a Ramp helper for rate-limited actuator movement.
 *
 * Usage: call process() once per task period.
 */
class SignalFilter
{
private:
    float   medianBuf[MEDIAN_WINDOW];
    uint8_t medianIdx;
    uint8_t medianCount;
    float   emaValue;
    bool    emaInit;

    float saturate(float value, float min, float max) const;
    float median(float value);
    float ema(float value);

public:
    SignalFilter();

    /** Reset all internal state. */
    void reset();

    /**
     * @brief Run the full conditioning pipeline.
     * @param rawValue Input value (e.g. target angle)
     * @param satMin   Minimum allowed value (saturation low)
     * @param satMax   Maximum allowed value (saturation high)
     * @return Filtered output: saturated → median → EMA
     */
    float process(float rawValue, float satMin, float satMax);

    /**
     * @brief Rate-limit movement: advance current toward target by at most maxStep.
     * @param current  Current position
     * @param target   Desired position
     * @param maxStep  Maximum change per call
     * @return New position (snaps to target when within maxStep)
     */
    static float ramp(float current, float target, float maxStep);
};

#endif // SIGNAL_FILTER_H
