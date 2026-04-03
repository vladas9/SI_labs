// main.cpp – Button Duration Monitor (FreeRTOS, Preemptive)
// Synchronisation: binary semaphore (event), mutex (shared data).

#include <Arduino.h>

#if defined(__AVR__)
#include <Arduino_FreeRTOS.h>
#include <semphr.h>
#else
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>
#endif

#include <stdio.h>

#include "modules/Serial/SerialComm.h"
#include "modules/Tasks/Tasks.h"

// Pin Defaults (overridden by platformio.ini -D flags)
#ifndef SERIAL_BAUD
#define SERIAL_BAUD 9600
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
#ifndef SHORT_PRESS_THRESHOLD_MS
#define SHORT_PRESS_THRESHOLD_MS 500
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

// Stack sizes (words)
#ifndef STACK_TASK1
#define STACK_TASK1 96
#endif
#ifndef STACK_TASK2
#define STACK_TASK2 96
#endif
#ifndef STACK_TASK3
#define STACK_TASK3 164
#endif

// Serial instance
SerialComm serial(SERIAL_BAUD);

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

// =========================================================================
// setup()
// =========================================================================
void setup()
{
    serial.begin();
    delay(500);

    // Initialise task hardware (LEDs, button, semaphore, mutex)
    tasks_initHardware();

    printf("\n===========================================\n");
    printf("Button Duration Monitor v2.0 (FreeRTOS)\n");
    printf("Preemptive Scheduler\n");
    printf("===========================================\n\n");
    printf("Platform: %s\n", APP_PLATFORM);
    printf("Button=%d  Green=%d  Red=%d  Yellow=%d\n",
           BUTTON_PIN, GREEN_LED_PIN, RED_LED_PIN, YELLOW_LED_PIN);
    printf("Threshold: %d ms\n", SHORT_PRESS_THRESHOLD_MS);
    printf("Task1 rec=%d offs=%d | Task2 rec=%d offs=%d | Task3 rec=%d offs=%d\n",
           TASK1_REC, TASK1_OFFSET, TASK2_REC, TASK2_OFFSET, TASK3_REC, TASK3_OFFSET);
    printf("Sync: semaphore T1->T2, mutex on signals\n");
    fflush(stdout);

    xTaskCreate(Task1_PressDetect, "T1-Press", STACK_TASK1, NULL, 3, NULL);
    xTaskCreate(Task2_Statistics, "T2-Stats", STACK_TASK2, NULL, 2, NULL);
    xTaskCreate(Task3_Report, "T3-Report", STACK_TASK3, NULL, 1, NULL);

    printf("Created 3 FreeRTOS tasks. Starting...\n\n");
    fflush(stdout);

    tasks_startupBlink();
}

void loop()
{
}