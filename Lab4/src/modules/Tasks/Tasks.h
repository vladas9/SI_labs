//=============================================================================
// Tasks.h - FreeRTOS Application Task Functions
// Task 1: Press Detection, Task 2: Statistics, Task 3: Report
//=============================================================================

#ifndef TASKS_H
#define TASKS_H

#include <Arduino.h>

#if defined(__AVR__)
#include <Arduino_FreeRTOS.h>
#include <semphr.h>
#else
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>
#endif

// Initialise task hardware (LEDs, button) – call from setup()
void tasks_initHardware(void);

// Startup LED blink confirmation – call from setup()
void tasks_startupBlink(void);

// FreeRTOS task entry points
void Task1_PressDetect(void *pvParameters);
void Task2_Statistics(void *pvParameters);
void Task3_Report(void *pvParameters);

// Binary semaphore shared between Task 1 and Task 2
extern SemaphoreHandle_t xPressSemaphore;

#endif // TASKS_H
