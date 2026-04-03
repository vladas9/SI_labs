//=============================================================================
// Tasks.cpp - Application Task Functions Implementation
// Task 1: Press Detection, Task 2: Statistics, Task 3: Report
//=============================================================================

#include "Tasks.h"
#include <stdio.h>
#include <stdlib.h>
#include "modules/Led/Led.h"
#include "modules/Button/Button.h"
#include "modules/Scheduler/Scheduler.h"

// Pin & threshold defaults (overridden by platformio.ini -D flags)
#ifndef SHORT_PRESS_THRESHOLD_MS
#define SHORT_PRESS_THRESHOLD_MS 500
#endif
#ifndef BUTTON_PIN
#define BUTTON_PIN 2
#endif
#ifndef GREEN_LED_PIN
#define GREEN_LED_PIN 12
#endif
#ifndef RED_LED_PIN
#define RED_LED_PIN 11
#endif
#ifndef YELLOW_LED_PIN
#define YELLOW_LED_PIN 10
#endif

//=============================================================================
// Signal definitions
//=============================================================================

volatile bool sig_newPressAvailable = false;
volatile unsigned long sig_pressDuration = 0;
volatile bool sig_isShortPress = false;

volatile unsigned long sig_totalPresses = 0;
volatile unsigned long sig_shortPresses = 0;
volatile unsigned long sig_longPresses = 0;
volatile unsigned long sig_totalShortDuration = 0;
volatile unsigned long sig_totalLongDuration = 0;

//=============================================================================
// Hardware instances used by tasks
//=============================================================================

Led greenLed(GREEN_LED_PIN, true);
Led redLed(RED_LED_PIN, true);
Led yellowLed(YELLOW_LED_PIN, true);
Button button(BUTTON_PIN, true);

//=============================================================================
// tasks_initHardware() – call from setup() after serial.begin()
//=============================================================================
void tasks_initHardware(void);

void tasks_initHardware(void)
{
    greenLed.begin();
    redLed.begin();
    yellowLed.begin();
    button.begin();
}

void tasks_startupBlink(void)
{
    greenLed.blink(2, 150);
    redLed.blink(2, 150);
    yellowLed.blink(2, 150);
}

//=============================================================================
// Task 1 – Press Detection & Duration Measurement
//=============================================================================

void task1_PressDetect(void)
{
    static bool wasButtonPressed = false;
    static unsigned long pressStart = 0;

    button.update();
    bool pressed = button.isPressed();

    // Rising edge – button just pressed
    if (pressed && !wasButtonPressed)
    {
        wasButtonPressed = true;
        pressStart = millis();
    }
    // Falling edge – button just released
    else if (!pressed && wasButtonPressed)
    {
        wasButtonPressed = false;
        unsigned long duration = millis() - pressStart;
        bool isShort = (duration < SHORT_PRESS_THRESHOLD_MS);

        // PROVIDER: publish signals for Task 2
        sig_pressDuration = duration;
        sig_isShortPress = isShort;
        sig_newPressAvailable = true;

        // Visual indication
        if (isShort)
        {
            greenLed.turnOn();
            redLed.turnOff();
        }
        else
        {
            greenLed.turnOff();
            redLed.turnOn();
        }
    }
}

//=============================================================================
// Task 2 – Statistics & Yellow LED Blink
//=============================================================================

static int yellowBlinkRemaining = 0;

void task2_Statistics(void)
{
    // CONSUMER: check for new press event from Task 1
    if (sig_newPressAvailable)
    {
        sig_newPressAvailable = false;

        // PROVIDER: update cumulative statistics for Task 3
        sig_totalPresses++;

        if (sig_isShortPress)
        {
            sig_shortPresses++;
            sig_totalShortDuration += sig_pressDuration;
            yellowBlinkRemaining = 10; // 5 blinks = 10 toggles
        }
        else
        {
            sig_longPresses++;
            sig_totalLongDuration += sig_pressDuration;
            yellowBlinkRemaining = 20; // 10 blinks = 20 toggles
        }
    }

    // Non-blocking yellow LED blink state machine
    if (yellowBlinkRemaining > 0)
    {
        yellowLed.toggle();
        yellowBlinkRemaining--;

        if (yellowBlinkRemaining == 0)
        {
            yellowLed.turnOff();
        }
    }
}

//=============================================================================
// Task 3 – Periodic STDIO Report
//=============================================================================

static unsigned long reportCount = 0;

void task3_Report(void)
{
    reportCount++;

    // Snapshot statistics (all consumed from Task 2)
    unsigned long total = sig_totalPresses;
    unsigned long shortN = sig_shortPresses;
    unsigned long longN = sig_longPresses;
    unsigned long shortDur = sig_totalShortDuration;
    unsigned long longDur = sig_totalLongDuration;

    unsigned long avgDuration = 0;
    if (total > 0)
    {
        avgDuration = (shortDur + longDur) / total;
    }

    // Demonstrate malloc/free: dynamically allocate report buffer
    const size_t BUF_SIZE = 512;
    char *buf = (char *)malloc(BUF_SIZE);
    if (buf != NULL)
    {
        int pos = 0;
        pos += snprintf(buf + pos, BUF_SIZE - pos,
                        "==========================================\n"
                        "[REPORT #%lu]  Uptime: %lu ms\n"
                        "==========================================\n"
                        "  Total:  %lu\n"
                        "  Short:  %lu  (< %d ms)\n"
                        "  Long:   %lu  (>= %d ms)\n"
                        "  Avg:    %lu ms\n"
                        "------------------------------------------\n",
                        reportCount, millis(),
                        total,
                        shortN, SHORT_PRESS_THRESHOLD_MS,
                        longN, SHORT_PRESS_THRESHOLD_MS,
                        avgDuration);

        // Per-task scheduler statistics
        for (int i = 0; i < NUM_TASKS; i++)
        {
            pos += snprintf(buf + pos, BUF_SIZE - pos,
                            "  [%s] rec=%d ms  runs=%lu  exec=%lu us  max=%lu us\n",
                            tasks[i].name, tasks[i].rec,
                            tasks[i].runCount, tasks[i].lastExecUs, tasks[i].maxExecUs);
        }

        pos += snprintf(buf + pos, BUF_SIZE - pos,
                        "  Sys-tick count: %lu\n"
                        "==========================================\n",
                        os_tick_count);

        printf("%s\n", buf);
        fflush(stdout);
        free(buf);
    }

    // Reset statistics for next reporting period
    sig_totalPresses = 0;
    sig_shortPresses = 0;
    sig_longPresses = 0;
    sig_totalShortDuration = 0;
    sig_totalLongDuration = 0;
}
