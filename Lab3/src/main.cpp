//=============================================================================
// main.cpp - Button Duration Monitor Application
// Non-Preemptive Sequential Scheduler (bare-metal, Timer1 / ESP32 timer)
//=============================================================================

#include <Arduino.h>
#include <stdio.h>
#include "modules/Scheduler/Scheduler.h"
#include "modules/Serial/SerialComm.h"
#include "modules/Tasks/Tasks.h"

//=============================================================================
// Pin Definitions  (overridable via platformio.ini build_flags)
//=============================================================================

#ifndef SERIAL_BAUD
#define SERIAL_BAUD 9600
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
#ifndef SHORT_PRESS_THRESHOLD_MS
#define SHORT_PRESS_THRESHOLD_MS 500
#endif

// Scheduler task configuration (ticks, 1 tick = 1 ms)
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
// Platform string
//=============================================================================
static const char *APP_PLATFORM =
#if defined(PLATFORM_ESP32)
    "ESP32"
#elif defined(PLATFORM_ARDUINO_MEGA)
    "Arduino Mega 2560"
#elif defined(PLATFORM_ARDUINO_UNO)
    "Arduino Uno"
#else
    "Unknown"
#endif
    ;

//=============================================================================
// Serial instance
//=============================================================================
SerialComm serial(SERIAL_BAUD);

//=============================================================================
// setup()
//=============================================================================
void setup()
{
    serial.begin();
    delay(500);

    // Initialise task hardware (LEDs, button)
    tasks_initHardware();

    // Welcome banner
    printf("\n");
    printf("===========================================\n");
    printf("Button Duration Monitor  v1.0\n");
    printf("Non-Preemptive Sequential Scheduler\n");
    printf("===========================================\n\n");

    printf("Platform: %s\n", APP_PLATFORM);
    printf("Button Pin:     %d\n", BUTTON_PIN);
    printf("Green LED Pin:  %d  (short press)\n", GREEN_LED_PIN);
    printf("Red LED Pin:    %d  (long  press)\n", RED_LED_PIN);
    printf("Yellow LED Pin: %d  (blink indicator)\n", YELLOW_LED_PIN);
    printf("Threshold:      %d ms\n", SHORT_PRESS_THRESHOLD_MS);
    printf("\n");

    printf("Scheduler (Timer1 ISR, 1 ms sys-tick):\n");
    printf("  Task1 (PressDetect)  rec=%d ms  offset=%d ms\n", TASK1_REC, TASK1_OFFSET);
    printf("  Task2 (Statistics)   rec=%d ms  offset=%d ms\n", TASK2_REC, TASK2_OFFSET);
    printf("  Task3 (Report)       rec=%d ms  offset=%d ms\n", TASK3_REC, TASK3_OFFSET);
    printf("\n");

    printf("Provider/Consumer signal flow:\n");
    printf("  Task1 -> Task2:  sig_newPressAvailable,\n");
    printf("                   sig_pressDuration, sig_isShortPress\n");
    printf("  Task2 -> Task3:  sig_totalPresses, sig_shortPresses,\n");
    printf("                   sig_longPresses, sig_total*Duration\n");
    printf("\n");
    fflush(stdout);

    // Register tasks with scheduler
    os_seq_scheduler_task_init(&tasks[TASK_PRESS_DETECT_ID],
                               task1_PressDetect, TASK1_REC, TASK1_OFFSET,
                               "Task1-Press");

    os_seq_scheduler_task_init(&tasks[TASK_STATISTICS_ID],
                               task2_Statistics, TASK2_REC, TASK2_OFFSET,
                               "Task2-Stats");

    os_seq_scheduler_task_init(&tasks[TASK_REPORT_ID],
                               task3_Report, TASK3_REC, TASK3_OFFSET,
                               "Task3-Report");

    os_seq_scheduler_setup();

    printf("Registered %d tasks.  Starting scheduler...\n\n", NUM_TASKS);
    fflush(stdout);

    // Visual start-up confirmation
    tasks_startupBlink();

    // Start Timer ISR → scheduler begins ticking
    os_seq_scheduler_start();
}

//=============================================================================
// loop()
//=============================================================================
void loop()
{
    os_seq_scheduler_loop();
}
