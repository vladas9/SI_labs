//=============================================================================
// Tasks.cpp - FreeRTOS Application Task Functions Implementation
// Task 1: Press Detection, Task 2: Statistics, Task 3: Report
//=============================================================================

#include "Tasks.h"
#include <stdio.h>
#include <stdlib.h>
#include "modules/Led/Led.h"
#include "modules/Button/Button.h"
#include "modules/Signals/Signals.h"

// Pin & threshold defaults (overridden by platformio.ini -D flags)
#ifndef SHORT_PRESS_THRESHOLD_MS
#define SHORT_PRESS_THRESHOLD_MS 500
#endif
#ifndef BUTTON_PIN
#define BUTTON_PIN 5
#endif
#ifndef GREEN_LED_PIN
#define GREEN_LED_PIN 2
#endif
#ifndef RED_LED_PIN
#define RED_LED_PIN 4
#endif
#ifndef YELLOW_LED_PIN
#define YELLOW_LED_PIN 3
#endif

// Task timing (ms)
#ifndef TASK1_REC
#define TASK1_REC 20
#endif
#ifndef TASK1_OFFSET
#define TASK1_OFFSET 0
#endif
#ifndef TASK2_REC
#define TASK2_REC 50
#endif
#ifndef TASK2_OFFSET
#define TASK2_OFFSET 5
#endif
#ifndef TASK3_REC
#define TASK3_REC 10000
#endif
#ifndef TASK3_OFFSET
#define TASK3_OFFSET 10
#endif

//=============================================================================
// Hardware instances used by tasks
//=============================================================================

static Led greenLed(GREEN_LED_PIN, true);
static Led redLed(RED_LED_PIN, true);
static Led yellowLed(YELLOW_LED_PIN, true);
static Button button(BUTTON_PIN, true);

//=============================================================================
// Semaphore (created in tasks_initHardware, used by Task1 & Task2)
//=============================================================================

SemaphoreHandle_t xPressSemaphore = NULL;

//=============================================================================
// tasks_initHardware / tasks_startupBlink
//=============================================================================

void tasks_initHardware(void)
{
    greenLed.begin();
    redLed.begin();
    yellowLed.begin();
    button.begin();

    signals_init();
    xPressSemaphore = xSemaphoreCreateBinary();
}

void tasks_startupBlink(void)
{
    greenLed.blink(2, 150);
    redLed.blink(2, 150);
    yellowLed.blink(2, 150);
}

// =========================================================================
// Task 1 – Press Detection & Duration Measurement
// =========================================================================
void Task1_PressDetect(void *pvParameters)
{
    (void)pvParameters;
    bool wasPressed = false;
    unsigned long pressStart = 0;

    if (TASK1_OFFSET > 0)
        vTaskDelay(pdMS_TO_TICKS(TASK1_OFFSET));

    TickType_t xLastWake = xTaskGetTickCount();

    for (;;)
    {
        button.update();
        bool pressed = button.isPressed();

        // Rising edge
        if (pressed && !wasPressed)
        {
            wasPressed = true;
            pressStart = millis();
        }
        // Falling edge
        else if (!pressed && wasPressed)
        {
            wasPressed = false;
            unsigned long duration = millis() - pressStart;
            bool isShort = (duration < SHORT_PRESS_THRESHOLD_MS);

            sig_setNewPress(duration, isShort);
            xSemaphoreGive(xPressSemaphore);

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

        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(TASK1_REC));
    }
}

// =========================================================================
// Task 2 – Statistics & Yellow LED Blink
// =========================================================================
void Task2_Statistics(void *pvParameters)
{
    (void)pvParameters;
    int yellowBlinkRemaining = 0;

    if (TASK2_OFFSET > 0)
        vTaskDelay(pdMS_TO_TICKS(TASK2_OFFSET));

    TickType_t xLastWake = xTaskGetTickCount();

    for (;;)
    {
        if (xSemaphoreTake(xPressSemaphore, pdMS_TO_TICKS(TASK2_REC)) == pdTRUE)
        {
            unsigned long dur;
            bool isShort;

            if (sig_getNewPress(&dur, &isShort))
            {
                if (isShort)
                {
                    sig_addShortPress(dur);
                    yellowBlinkRemaining = 10;
                }
                else
                {
                    sig_addLongPress(dur);
                    yellowBlinkRemaining = 20;
                }
            }
        }

        if (yellowBlinkRemaining > 0)
        {
            yellowLed.toggle();
            yellowBlinkRemaining--;
            if (yellowBlinkRemaining == 0)
                yellowLed.turnOff();
        }

        xLastWake = xTaskGetTickCount();
    }
}

// =========================================================================
// Task 3 – Periodic STDIO Report
// =========================================================================
static unsigned long reportCount = 0;

void Task3_Report(void *pvParameters)
{
    (void)pvParameters;

    if (TASK3_OFFSET > 0)
        vTaskDelay(pdMS_TO_TICKS(TASK3_OFFSET));

    TickType_t xLastWake = xTaskGetTickCount();

    for (;;)
    {
        reportCount++;

        PressStats st = sig_getStats();

        unsigned long avgDuration = 0;
        if (st.totalPresses > 0)
            avgDuration = (st.totalShortDuration + st.totalLongDuration) / st.totalPresses;

        const size_t BUF_SIZE = 256;
        char *buf = (char *)malloc(BUF_SIZE);
        if (buf != NULL)
        {
            snprintf(buf, BUF_SIZE,
                     "==========================================\n"
                     "[REPORT #%lu]  Uptime: %lu ms\n"
                     "==========================================\n"
                     "  Total:  %lu\n"
                     "  Short:  %lu  (< %d ms)\n"
                     "  Long:   %lu  (>= %d ms)\n"
                     "  Avg:    %lu ms\n"
                     "  Ticks:  %lu\n"
                     "==========================================\n",
                     reportCount, millis(),
                     st.totalPresses,
                     st.shortPresses, SHORT_PRESS_THRESHOLD_MS,
                     st.longPresses, SHORT_PRESS_THRESHOLD_MS,
                     avgDuration,
                     (unsigned long)xTaskGetTickCount());
            printf("%s\n", buf);
            fflush(stdout);
            free(buf);
        }

        sig_resetStats();

        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(TASK3_REC));
    }
}
