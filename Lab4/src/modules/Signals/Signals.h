// Signals.h – Mutex-protected shared variables (provider/consumer)
// All inter-task communication goes through setter/getter functions
// that lock a FreeRTOS mutex to prevent data corruption.

#ifndef SIGNALS_H
#define SIGNALS_H

#include <Arduino.h>

#if defined(__AVR__)
#include <Arduino_FreeRTOS.h>
#include <semphr.h>
#else
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#endif

// Initialise the mutex – call once before starting the scheduler
void signals_init(void);

// --- Task 1 -> Task 2: press event data ---------------------------------

void sig_setNewPress(unsigned long duration, bool isShort);
bool sig_getNewPress(unsigned long *duration, bool *isShort);

// --- Task 2 -> Task 3: cumulative statistics -----------------------------

void sig_addShortPress(unsigned long duration);
void sig_addLongPress(unsigned long duration);

struct PressStats
{
    unsigned long totalPresses;
    unsigned long shortPresses;
    unsigned long longPresses;
    unsigned long totalShortDuration;
    unsigned long totalLongDuration;
};

PressStats sig_getStats(void);
void sig_resetStats(void);

#endif // SIGNALS_H
