//=============================================================================
// Tasks.h - FreeRTOS Application Task Functions
// Task 1: Input Acquisition   (joystick + serial)              (50 ms)
// Task 2: Signal Conditioning (filter + ramp + relay debounce) (50 ms)
// Task 3: LCD Display & Serial Report                          (500 ms)
//=============================================================================

#ifndef TASKS_H
#define TASKS_H

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>

void tasks_initHardware(void);
void tasks_startupBlink(void);

void Task1_Input(void *pvParameters);
void Task2_Conditioning(void *pvParameters);
void Task3_Report(void *pvParameters);

#endif // TASKS_H
