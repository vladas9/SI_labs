//=============================================================================
// Conditioning.cpp - Signal Conditioning Module Implementation
//=============================================================================

#include "Conditioning.h"
#include <string.h>
#include <stdlib.h>

Conditioning::Conditioning(float saturateMin, float saturateMax, uint8_t medWindow)
    : satMin(saturateMin), satMax(saturateMax),
      windowSize(medWindow < 1 ? 1 : (medWindow > MEDIAN_WINDOW ? MEDIAN_WINDOW : medWindow)),
      medianIdx(0), medianFull(false),
      wavIdx(0), wavFull(false),
      lastSaturated(0.0f), lastMedian(0.0f), lastWeightedAvg(0.0f)
{
    memset(medianBuf, 0, sizeof(medianBuf));
    memset(wavBuf, 0, sizeof(wavBuf));
}

void Conditioning::reset()
{
    medianIdx = 0;
    medianFull = false;
    wavIdx = 0;
    wavFull = false;
    lastSaturated = 0.0f;
    lastMedian = 0.0f;
    lastWeightedAvg = 0.0f;
    memset(medianBuf, 0, sizeof(medianBuf));
    memset(wavBuf, 0, sizeof(wavBuf));
}

float Conditioning::sortAndMedian(float *arr, uint8_t len) const
{
    float tmp[MEDIAN_WINDOW];
    memcpy(tmp, arr, len * sizeof(float));

    // Insertion sort
    for (uint8_t i = 1; i < len; i++)
    {
        float key = tmp[i];
        int   j   = i - 1;
        while (j >= 0 && tmp[j] > key)
        {
            tmp[j + 1] = tmp[j];
            j--;
        }
        tmp[j + 1] = key;
    }
    return tmp[len / 2];
}

float Conditioning::process(float value)
{
    // --- Step 1: Saturation ---
    float saturated = value;
    if (saturated < satMin) saturated = satMin;
    if (saturated > satMax) saturated = satMax;
    lastSaturated = saturated;

    // --- Step 2: Median filter ---
    medianBuf[medianIdx] = saturated;
    medianIdx = (medianIdx + 1) % windowSize;
    if (medianIdx == 0) medianFull = true;

    uint8_t validLen = medianFull ? windowSize : medianIdx;
    if (validLen == 0) validLen = 1;

    lastMedian = sortAndMedian(medianBuf, validLen);

    // --- Step 3: Weighted moving average [0.25, 0.50, 0.25] ---
    wavBuf[wavIdx] = lastMedian;
    wavIdx = (wavIdx + 1) % 3;
    if (wavIdx == 0) wavFull = true;

    float weighted;
    if (wavFull || wavIdx >= 3)
    {
        float newest = wavBuf[(wavIdx + 2) % 3];
        float middle = wavBuf[(wavIdx + 1) % 3];
        float oldest = wavBuf[wavIdx];
        weighted = 0.25f * oldest + 0.50f * middle + 0.25f * newest;
    }
    else
    {
        weighted = lastMedian;
    }

    lastWeightedAvg = weighted;
    return weighted;
}

float Conditioning::getLastSaturated()   const { return lastSaturated; }
float Conditioning::getLastMedian()      const { return lastMedian; }
float Conditioning::getLastWeightedAvg() const { return lastWeightedAvg; }
