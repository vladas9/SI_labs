// main.cpp – Dual-Actuator Control Monitor (FreeRTOS, Preemptive)
// Lab 8: Servo (analog) + Relay (binary) + Signal Conditioning + Ramp
// Inputs: Joystick X/Y (servo angle) + SW (relay toggle) + Serial
// Conditioning: Saturate → Median(5) → EMA(0.3) → Ramp(2 deg/cycle)
// Display: 16x2 I2C LCD (SDA=GPIO21, SCL=GPIO22, addr=0x27) + STDIO serial

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>

#include "modules/Serial/SerialComm.h"
#include "modules/Tasks/Tasks.h"

#ifndef SERIAL_BAUD
#define SERIAL_BAUD 115200
#endif
#ifndef LED_PIN
#define LED_PIN 26
#endif
#ifndef RELAY_PIN
#define RELAY_PIN 23
#endif
#ifndef SERVO_PIN
#define SERVO_PIN 19
#endif
#ifndef JOYSTICK_X_PIN
#define JOYSTICK_X_PIN 34
#endif
#ifndef JOYSTICK_Y_PIN
#define JOYSTICK_Y_PIN 35
#endif
#ifndef JOYSTICK_SW_PIN
#define JOYSTICK_SW_PIN 25
#endif
#ifndef DEBOUNCE_TIME_MS
#define DEBOUNCE_TIME_MS 50
#endif
#ifndef VALIDATION_TIME_MS
#define VALIDATION_TIME_MS 100
#endif
#ifndef RAMP_STEP
#define RAMP_STEP 2.0f
#endif
#ifndef MEDIAN_WINDOW
#define MEDIAN_WINDOW 5
#endif
#ifndef EMA_ALPHA
#define EMA_ALPHA 0.3f
#endif
#ifndef TASK1_REC
#define TASK1_REC 50
#endif
#ifndef TASK2_REC
#define TASK2_REC 50
#endif
#ifndef TASK3_REC
#define TASK3_REC 500
#endif
#ifndef STACK_TASK1
#define STACK_TASK1 4096
#endif
#ifndef STACK_TASK2
#define STACK_TASK2 4096
#endif
#ifndef STACK_TASK3
#define STACK_TASK3 4096
#endif

SerialComm serial(SERIAL_BAUD);

void setup()
{
    serial.begin();
    delay(500);

    tasks_initHardware();

    printf("\r\n===========================================\r\n");
    printf("Dual-Actuator Control Monitor v1.0\r\n");
    printf("Lab 8: Servo + Relay + Filter + Ramp\r\n");
    printf("===========================================\r\n");
    printf("Binary  : Relay=GPIO%d  LED=GPIO%d\r\n", RELAY_PIN, LED_PIN);
    printf("Analog  : Servo=GPIO%d (PWM 50Hz)\r\n", SERVO_PIN);
    printf("Joystick: X=GPIO%d Y=GPIO%d SW=GPIO%d\r\n",
           JOYSTICK_X_PIN, JOYSTICK_Y_PIN, JOYSTICK_SW_PIN);
    printf("LCD     : 16x2 I2C SDA=GPIO21 SCL=GPIO22 addr=0x27\r\n");
    printf("Filter  : Median(%d) -> EMA(%.1f)\r\n", MEDIAN_WINDOW, (float)EMA_ALPHA);
    printf("Ramp    : %.1f deg/cycle (%d ms)\r\n", (float)RAMP_STEP, TASK2_REC);
    printf("Cond.   : Debounce=%dms  Validation=%dms\r\n",
           DEBOUNCE_TIME_MS, VALIDATION_TIME_MS);
    printf("Tasks   : T1=%dms T2=%dms T3=%dms\r\n",
           TASK1_REC, TASK2_REC, TASK3_REC);
    printf("Serial  : set <angle>  on  off  center  status\r\n");
    printf("Sync    : mutex on all shared state\r\n");

    xTaskCreate(Task1_Input,        "T1-Input", STACK_TASK1, NULL, 3, NULL);
    xTaskCreate(Task2_Conditioning, "T2-Cond",  STACK_TASK2, NULL, 3, NULL);
    xTaskCreate(Task3_Report,       "T3-Report",STACK_TASK3, NULL, 2, NULL);

    printf("Created 3 FreeRTOS tasks. Starting...\r\n\r\n");

    tasks_startupBlink();
}

void loop()
{
}
