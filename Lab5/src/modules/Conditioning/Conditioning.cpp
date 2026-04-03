//=============================================================================
// Conditioning.cpp - Signal Conditioning Module Implementation
//=============================================================================

#include "Conditioning.h"
#include <string.h>
#include <stdlib.h>

Conditioning::Conditioning(int saturateMin, int saturateMax)
    : satMin(saturateMin), satMax(saturateMax),
      medianIdx(0), medianFull(false),
      wavIdx(0), wavFull(false),
      lastSaturated(0), lastMedian(0), lastWeightedAvg(0.0f)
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
    lastSaturated = 0;
    lastMedian = 0;
    lastWeightedAvg = 0.0f;
    memset(medianBuf, 0, sizeof(medianBuf));
    memset(wavBuf, 0, sizeof(wavBuf));
}

// Simple insertion sort to find median of a small array
int Conditioning::sortAndMedian(int *arr, uint8_t len) const
{
    int tmp[MEDIAN_WINDOW];
    memcpy(tmp, arr, len * sizeof(int));

    // Insertion sort
    for (uint8_t i = 1; i < len; i++)
    {
        int key = tmp[i];
        int j = i - 1;
        while (j >= 0 && tmp[j] > key)
        {
            tmp[j + 1] = tmp[j];
            j--;
        }
        tmp[j + 1] = key;
    }
    return tmp[len / 2];
}

float Conditioning::process(int rawAdc)
{
    // --- Step 1: Saturation ---
    int saturated = rawAdc;
    if (saturated < satMin) saturated = satMin;
    if (saturated > satMax) saturated = satMax;
    lastSaturated = saturated;

    // --- Step 2: Median filter ---
    medianBuf[medianIdx] = saturated;
    medianIdx = (medianIdx + 1) % MEDIAN_WINDOW;
    if (medianIdx == 0) medianFull = true;

    uint8_t validLen = medianFull ? MEDIAN_WINDOW : medianIdx;
    if (validLen == 0) validLen = 1;

    lastMedian = sortAndMedian(medianBuf, validLen);

    // --- Step 3: Weighted moving average [0.25, 0.50, 0.25] ---
    wavBuf[wavIdx] = (float)lastMedian;
    wavIdx = (wavIdx + 1) % 3;
    if (wavIdx == 0) wavFull = true;

    float weighted;
    if (wavFull || wavIdx >= 3)
    {
        // Indices: newest = (wavIdx + 2) % 3, middle = (wavIdx + 1) % 3, oldest = wavIdx
        float newest = wavBuf[(wavIdx + 2) % 3];
        float middle = wavBuf[(wavIdx + 1) % 3];
        float oldest = wavBuf[wavIdx];
        weighted = 0.25f * oldest + 0.50f * middle + 0.25f * newest;
    }
    else
    {
        // Not enough samples yet — return current median as float
        weighted = (float)lastMedian;
    }

    lastWeightedAvg = weighted;
    return weighted;
}

int Conditioning::getLastSaturated() const { return lastSaturated; }
int Conditioning::getLastMedian() const { return lastMedian; }
float Conditioning::getLastWeightedAvg() const { return lastWeightedAvg; }
