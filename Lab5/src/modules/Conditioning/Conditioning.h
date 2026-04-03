//=============================================================================
// Conditioning.h - Signal Conditioning Module
// Saturation, Median Filter (salt & pepper), Weighted Moving Average
//=============================================================================

#ifndef CONDITIONING_H
#define CONDITIONING_H

#include <Arduino.h>

// Median filter window size (odd number)
#define MEDIAN_WINDOW 5

/**
 * @brief Signal Conditioning for analog sensor values
 *
 * Pipeline:
 *  1. Saturation  – clamps raw ADC to [satMin, satMax]
 *  2. Median filter – 5-sample sliding window (removes salt & pepper noise)
 *  3. Weighted moving average – 3-tap [0.25, 0.50, 0.25]
 */
class Conditioning
{
private:
    int satMin;
    int satMax;

    // Median filter buffer
    int medianBuf[MEDIAN_WINDOW];
    uint8_t medianIdx;
    bool medianFull;

    // Weighted average history (last 3 medians)
    float wavBuf[3];
    uint8_t wavIdx;
    bool wavFull;

    int sortAndMedian(int *arr, uint8_t len) const;

public:
    /**
     * @param saturateMin Lower saturation clamp value
     * @param saturateMax Upper saturation clamp value
     */
    Conditioning(int saturateMin, int saturateMax);

    /** Reset all filter buffers. */
    void reset();

    /**
     * Push a new raw ADC sample through the full conditioning pipeline.
     * Returns the weighted-average output.
     *
     * @param rawAdc Raw ADC value from sensor
     * @return Conditioned ADC value (float)
     */
    float process(int rawAdc);

    /** Returns the last saturated (pre-filter) value. */
    int getLastSaturated() const;

    /** Returns the last median-filtered value. */
    int getLastMedian() const;

    /** Returns the last weighted-average value. */
    float getLastWeightedAvg() const;

private:
    int lastSaturated;
    int lastMedian;
    float lastWeightedAvg;
};

#endif // CONDITIONING_H
