//=============================================================================
// Scheduler.cpp - Sequential Non-Preemptive Task Scheduler Implementation
// Timer1 ISR-based, counter-decrement scheduling (bare-metal)
//=============================================================================

#include "Scheduler.h"

#if defined(__AVR__)
#include <avr/io.h>
#include <avr/interrupt.h>
#endif

//=============================================================================
// Global task array and sys-tick counter
//=============================================================================
Task_t tasks[MAX_OF_TASKS];
volatile unsigned long os_tick_count = 0;

//=============================================================================
// os_seq_scheduler_task_init  (Listing 3.5)
// Initialise a single task context structure.
//=============================================================================
void os_seq_scheduler_task_init(Task_t *task, void (*func)(void),
                                int rec, int offset, const char *name)
{
    task->task_func = func;
    task->rec = rec;
    task->offset = offset;
    task->rec_cnt = offset; // counter starts at offset value
    task->ready = false;
    task->enabled = true;
    task->name = name;
    task->runCount = 0;
    task->lastExecUs = 0;
    task->maxExecUs = 0;
}

//=============================================================================
// os_seq_scheduler_setup  (Listing 3.6)
// Called once after all task_init calls.  Marks unused slots as disabled.
//=============================================================================
void os_seq_scheduler_setup(void)
{
    for (int i = NUM_TASKS; i < MAX_OF_TASKS; i++)
    {
        tasks[i].task_func = nullptr;
        tasks[i].enabled = false;
    }
}

//=============================================================================
// os_seq_scheduler_start
// Initialises Timer1 and enables global interrupts.
//=============================================================================
void os_seq_scheduler_start(void)
{
    timer1_init();
#if defined(__AVR__)
    sei();
#endif
}

//=============================================================================
// os_seq_scheduler_tick  (called from Timer1 ISR)
// Decrements recurrence counters; when a counter reaches zero the task is
// marked ready and the counter is reloaded with the recurrence value.
// This is the logic from Listing 3.7 adapted to set a ready flag instead
// of calling the task function directly.
//=============================================================================
void os_seq_scheduler_tick(void)
{
    os_tick_count++;

    for (int i = 0; i < NUM_TASKS; i++)
    {
        if (!tasks[i].enabled)
            continue;

        if (--tasks[i].rec_cnt <= 0)
        {
            tasks[i].rec_cnt = tasks[i].rec; // reload recurrence
            tasks[i].ready = true;           // mark for execution
        }
    }
}

//=============================================================================
// os_seq_scheduler_loop  (called from main loop)
// Executes every ready task sequentially (non-preemptive).
// Priority is defined by array index (lower = higher priority).
//=============================================================================
void os_seq_scheduler_loop(void)
{
    for (int i = 0; i < NUM_TASKS; i++)
    {
        if (!tasks[i].enabled || !tasks[i].ready)
            continue;

        tasks[i].ready = false;

        // Measure execution time
        unsigned long startUs = micros();
        tasks[i].task_func();
        unsigned long execUs = micros() - startUs;

        // Update statistics
        tasks[i].runCount++;
        tasks[i].lastExecUs = execUs;
        if (execUs > tasks[i].maxExecUs)
        {
            tasks[i].maxExecUs = execUs;
        }
    }
}

//=============================================================================
// Platform-specific timer initialisation
//=============================================================================

#if defined(__AVR__)
//-----------------------------------------------------------------------------
// AVR Timer1 CTC mode – 1 ms sys-tick (Listing 3.8)
//   Prescaler = 64,  OCR1A = (F_CPU / 64 / 1000) - 1 = 249  (16 MHz)
//-----------------------------------------------------------------------------
void timer1_init(void)
{
    cli();
    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10);
    TCNT1 = 0;
    OCR1A = (F_CPU / 64 / 1000) - 1;
    TIMSK1 = (1 << OCIE1A);
    sei();
}

ISR(TIMER1_COMPA_vect)
{
    os_seq_scheduler_tick();
}

#elif defined(ESP32)
//-----------------------------------------------------------------------------
// ESP32 esp_timer – 1 ms periodic callback
//   Uses ESP-IDF high-resolution timer (microsecond accuracy).
//   Callback runs in esp_timer task context – safe for setting flags.
//-----------------------------------------------------------------------------
static esp_timer_handle_t scheduler_timer = NULL;

static void IRAM_ATTR scheduler_timer_cb(void *arg)
{
    (void)arg;
    os_seq_scheduler_tick();
}

void timer1_init(void)
{
    const esp_timer_create_args_t args = {
        .callback = scheduler_timer_cb,
        .arg = NULL,
        .dispatch_method = ESP_TIMER_TASK,
        .name = "sched_tick"};
    esp_timer_create(&args, &scheduler_timer);
    esp_timer_start_periodic(scheduler_timer, 1000); // 1000 µs = 1 ms
}

#endif // platform
