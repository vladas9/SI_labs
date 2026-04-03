//=============================================================================
// Tasks.h - Application Task Functions
// Task 1: Press Detection, Task 2: Statistics, Task 3: Report
//=============================================================================

#ifndef TASKS_H
#define TASKS_H

#include <Arduino.h>

// Task function prototypes (registered with the scheduler in main.cpp)
void task1_PressDetect(void);
void task2_Statistics(void);
void task3_Report(void);

// Initialise task hardware (LEDs, button) – call from setup()
void tasks_initHardware(void);

// Startup LED blink confirmation – call from setup()
void tasks_startupBlink(void);

//=============================================================================
// Provider / Consumer Signals  (global volatile variables)
//
// Inter-task communication follows the provider/consumer model.
// In a non-preemptive sequential scheduler all accesses are atomic
// (tasks never interrupt each other), so no mutex is required.
//=============================================================================

// --- Signals produced by Task 1, consumed by Task 2 ------------------------
extern volatile bool sig_newPressAvailable;
extern volatile unsigned long sig_pressDuration;
extern volatile bool sig_isShortPress;

// --- Signals produced by Task 2, consumed by Task 3 ------------------------
extern volatile unsigned long sig_totalPresses;
extern volatile unsigned long sig_shortPresses;
extern volatile unsigned long sig_longPresses;
extern volatile unsigned long sig_totalShortDuration;
extern volatile unsigned long sig_totalLongDuration;

#endif // TASKS_H
