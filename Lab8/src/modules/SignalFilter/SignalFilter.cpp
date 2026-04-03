//=============================================================================
// SignalFilter.cpp - Analog Signal Filter Module Implementation
// Pipeline: Saturation → Median filter → EMA + Ramp helper
//=============================================================================

#include "SignalFilter.h"
#include <string.h>

SignalFilter::SignalFilter()
    : medianIdx(0), medianCount(0), emaValue(0.0f), emaInit(false)
{
    memset(medianBuf, 0, sizeof(medianBuf));
}

void SignalFilter::reset()
{
    medianIdx   = 0;
    medianCount = 0;
    emaValue    = 0.0f;
    emaInit     = false;
    memset(medianBuf, 0, sizeof(medianBuf));
}

float SignalFilter::saturate(float value, float mn, float mx) const
{
    if (value < mn) return mn;
    if (value > mx) return mx;
    return value;
}

float SignalFilter::median(float value)
{
    medianBuf[medianIdx] = value;
    medianIdx = (medianIdx + 1) % MEDIAN_WINDOW;
    if (medianCount < MEDIAN_WINDOW) medianCount++;

    // Copy buffer and insertion-sort
    float sorted[MEDIAN_WINDOW];
    uint8_t n = medianCount;
    memcpy(sorted, medianBuf, n * sizeof(float));

    for (uint8_t i = 1; i < n; i++)
    {
        float key = sorted[i];
        int   j   = i - 1;
        while (j >= 0 && sorted[j] > key)
        {
            sorted[j + 1] = sorted[j];
            j--;
        }
        sorted[j + 1] = key;
    }

    return sorted[n / 2];
}

float SignalFilter::ema(float value)
{
    if (!emaInit)
    {
        emaValue = value;
        emaInit  = true;
        return value;
    }
    emaValue = EMA_ALPHA * value + (1.0f - EMA_ALPHA) * emaValue;
    return emaValue;
}

float SignalFilter::process(float rawValue, float satMin, float satMax)
{
    float sat = saturate(rawValue, satMin, satMax);
    float med = median(sat);
    return ema(med);
}

float SignalFilter::ramp(float current, float target, float maxStep)
{
    float diff = target - current;
    if (diff >  maxStep) return current + maxStep;
    if (diff < -maxStep) return current - maxStep;
    return target;
}
