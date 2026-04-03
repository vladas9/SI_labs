//=============================================================================
// Scheduler.h - Sequential Non-Preemptive Task Scheduler
// Timer1 ISR-based, counter-decrement scheduling (bare-metal)
//
// Architecture (per lab specification):
//   - Timer1 generates a 1 ms sys-tick interrupt
//   - ISR decrements each task's recurrence counter
//   - When counter reaches zero the task is marked "ready"
//   - Main loop executes ready tasks sequentially (non-preemptive)
//
// Note: The lab specification (Listing 3.9) shows task functions called
// directly from the ISR.  Because Task 3 uses printf() which relies on
// interrupt-driven Serial TX, executing inside the ISR would dead-lock.
// Therefore the ISR only manages counters / ready-flags and actual task
// execution is deferred to the main loop.  This is functionally equivalent
// and follows standard embedded practice.
//=============================================================================

#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <Arduino.h>

#if defined(ESP32)
#include <esp_timer.h>
#endif

//=============================================================================
// Task context structure (as per lab specification, Listing 3.4)
//=============================================================================
typedef struct
{
    void (*task_func)(void);  // Pointer to task function
    int rec;                  // Recurrence period in ticks (1 tick = 1 ms)
    int offset;               // Initial offset in ticks
    int rec_cnt;              // Recurrence counter (decremented each tick)
    volatile bool ready;      // Ready flag (set by ISR, cleared by dispatcher)
    bool enabled;             // Task enabled / disabled
    const char *name;         // Human-readable name (debugging / report)
    unsigned long runCount;   // Number of completed executions
    unsigned long lastExecUs; // Last execution time in microseconds
    unsigned long maxExecUs;  // Maximum execution time in microseconds
} Task_t;

//=============================================================================
// Constants
//=============================================================================
#define MAX_OF_TASKS 4

// Task IDs – order defines priority (lower index = higher priority)
enum TaskId
{
    TASK_PRESS_DETECT_ID = 0, // Task 1 – provider runs first
    TASK_STATISTICS_ID,       // Task 2 – consumer of Task 1
    TASK_REPORT_ID,           // Task 3 – consumer of Task 2
    NUM_TASKS
};

//=============================================================================
// Global data (defined in Scheduler.cpp)
//=============================================================================
extern Task_t tasks[MAX_OF_TASKS];
extern volatile unsigned long os_tick_count;

//=============================================================================
// Scheduler API  (names follow lab specification conventions)
//=============================================================================

/**
 * @brief Initialise a single task descriptor (Listing 3.5)
 */
void os_seq_scheduler_task_init(Task_t *task, void (*func)(void),
                                int rec, int offset, const char *name);

/**
 * @brief Initialise the scheduler (Listing 3.6) – called after all
 *        individual task_init calls.
 */
void os_seq_scheduler_setup(void);

/**
 * @brief Start the scheduler – configures Timer1 and enables interrupts.
 */
void os_seq_scheduler_start(void);

/**
 * @brief Tick handler – called from Timer1 ISR every 1 ms.
 *        Decrements recurrence counters and sets ready flags.
 */
void os_seq_scheduler_tick(void);

/**
 * @brief Dispatcher – called from main loop.
 *        Executes every task whose ready flag is set, in priority order.
 */
void os_seq_scheduler_loop(void);

/**
 * @brief Initialise Timer1 for 1 ms CTC interrupts (Listing 3.8)
 */
void timer1_init(void);

#endif // SCHEDULER_H
