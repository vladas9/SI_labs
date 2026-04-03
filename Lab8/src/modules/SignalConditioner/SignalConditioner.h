//=============================================================================
// SignalConditioner.h - Signal Conditioning Module Header
// Two-stage digital filter: Debounce + Validation for discrete (ON/OFF) inputs
//=============================================================================

#ifndef SIGNAL_CONDITIONER_H
#define SIGNAL_CONDITIONER_H

#include <Arduino.h>

/**
 * @brief Signal Conditioner for discrete (binary) inputs
 *
 * Implements a two-stage pipeline for ON/OFF command signals:
 *  1. Debounce – input must be stable for debounceMs before passing
 *  2. Validation – debounced value must hold for validationMs before accepted
 *
 * Both thresholds are configurable at runtime.
 * Call process() once per task period and read the validated output.
 */
class SignalConditioner
{
private:
    int           lastRaw;
    int           debounced;
    int           validated;
    unsigned long debounceStart;
    unsigned long validateStart;
    bool          firstRun;

    unsigned long debounceMs;
    unsigned long validationMs;

public:
    /**
     * @param debounce  Time input must be stable to pass debounce (ms)
     * @param validation Time debounced value must hold before accepted (ms)
     */
    SignalConditioner(unsigned long debounce = 50, unsigned long validation = 100);

    /** Reset all internal state. */
    void reset();

    /**
     * @brief Process a raw input value through the conditioning pipeline.
     * @param rawInput Raw discrete value (0 or 1 / CMD_OFF or CMD_ON)
     * @return Validated output after debounce + validation stages
     */
    int process(int rawInput);

    int  getDebounced()  const;
    int  getValidated()  const;
};

#endif // SIGNAL_CONDITIONER_H
