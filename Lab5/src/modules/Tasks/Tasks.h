//=============================================================================
// Tasks.h - FreeRTOS Application Task Functions
// Task 1: KY-038 Analog Sound Acquisition  (50 ms)
// Task 2: DS18B20 Digital Temp Acquisition (1000 ms)
// Task 3: Signal Conditioning              (50 ms)
// Task 4: Threshold Alert                  (100 ms)
// Task 5: LCD Display & Serial Report      (500 ms)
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

/** Initialise all hardware (LEDs, sensors, LCD, mutex). Call from setup(). */
void tasks_initHardware(void);

/** Startup LED blink confirmation. Call from setup() after creating tasks. */
void tasks_startupBlink(void);

// FreeRTOS task entry points
void Task1_AnalogAcq(void *pvParameters);
void Task2_DigitalAcq(void *pvParameters);
void Task3_Conditioning(void *pvParameters);
void Task4_ThresholdAlert(void *pvParameters);
void Task5_Display(void *pvParameters);

#endif // TASKS_H
