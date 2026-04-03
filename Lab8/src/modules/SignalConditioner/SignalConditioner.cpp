//=============================================================================
// SignalConditioner.cpp - Signal Conditioning Module Implementation
// Debounce + Validation for discrete (ON/OFF) inputs
//=============================================================================

#include "SignalConditioner.h"

SignalConditioner::SignalConditioner(unsigned long debounce, unsigned long validation)
    : lastRaw(0), debounced(0), validated(0),
      debounceStart(0), validateStart(0), firstRun(true),
      debounceMs(debounce), validationMs(validation)
{
}

void SignalConditioner::reset()
{
    lastRaw       = 0;
    debounced     = 0;
    validated     = 0;
    debounceStart = 0;
    validateStart = 0;
    firstRun      = true;
}

int SignalConditioner::process(int rawInput)
{
    unsigned long now = millis();

    if (firstRun)
    {
        lastRaw       = rawInput;
        debounced     = rawInput;
        validated     = rawInput;
        debounceStart = now;
        validateStart = now;
        firstRun      = false;
        return rawInput;
    }

    // --- Stage 1: Debounce ---
    if (rawInput != lastRaw)
    {
        lastRaw       = rawInput;
        debounceStart = now;
    }

    if ((now - debounceStart) >= debounceMs)
    {
        if (lastRaw != debounced)
        {
            debounced     = lastRaw;
            validateStart = now;
        }
    }

    // --- Stage 2: Validation ---
    if (debounced != validated)
    {
        if ((now - validateStart) >= validationMs)
        {
            validated = debounced;
        }
    }

    return validated;
}

int SignalConditioner::getDebounced() const
{
    return debounced;
}

int SignalConditioner::getValidated() const
{
    return validated;
}
