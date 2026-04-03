//=============================================================================
// Conditioning.h - Signal Conditioning Module
// Saturation, Median Filter (salt & pepper), Weighted Moving Average
// Works with float — usable for both analog (ADC) and digital (temperature) sensors
//=============================================================================

#ifndef CONDITIONING_H
#define CONDITIONING_H

#include <Arduino.h>

#define MEDIAN_WINDOW 5

/**
 * Signal Conditioning pipeline (all float):
 *  1. Saturation  – clamps value to [satMin, satMax]
 *  2. Median filter – sliding window (removes salt & pepper noise)
 *  3. Weighted moving average – 3-tap [0.25, 0.50, 0.25]
 *
 * Works for any sensor — pass ADC int as float or temperature float directly.
 * windowSize lets you tune the median window per sensor (e.g. 5 for fast analog,
 * 3 for slow digital sensors reading every 1000 ms).
 */
class Conditioning
{
private:
    float   satMin;
    float   satMax;
    uint8_t windowSize;

    float   medianBuf[MEDIAN_WINDOW];
    uint8_t medianIdx;
    bool    medianFull;

    float   wavBuf[3];
    uint8_t wavIdx;
    bool    wavFull;

    float   lastSaturated;
    float   lastMedian;
    float   lastWeightedAvg;

    float sortAndMedian(float *arr, uint8_t len) const;

public:
    /**
     * @param saturateMin  Lower saturation clamp
     * @param saturateMax  Upper saturation clamp
     * @param medWindow    Median window size (1–MEDIAN_WINDOW), default 5
     */
    Conditioning(float saturateMin, float saturateMax, uint8_t medWindow = MEDIAN_WINDOW);

    void reset();

    /** Push a new sample through the full pipeline. Returns weighted-average output. */
    float process(float value);

    float getLastSaturated()   const;
    float getLastMedian()      const;
    float getLastWeightedAvg() const;
};

#endif // CONDITIONING_H
