// main.cpp – ON-OFF Control Monitor (FreeRTOS, Preemptive)
// Lab 7: ON-OFF Control + Signal Conditioning (Debounce + Validation)
// Inputs: Joystick switch (GPIO25) + Serial (on / off / toggle / status)
// Actuators: Relay (GPIO23) + LED (GPIO26)
// Conditioning: Debounce (50 ms) + Validation (100 ms)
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
#ifndef JOYSTICK_SW_PIN
#define JOYSTICK_SW_PIN 25
#endif
#ifndef DEBOUNCE_TIME_MS
#define DEBOUNCE_TIME_MS 50
#endif
#ifndef VALIDATION_TIME_MS
#define VALIDATION_TIME_MS 100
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
    printf("ON-OFF Control Monitor v1.0\r\n");
    printf("Lab 7: Relay + Joystick + Signal Conditioning\r\n");
    printf("===========================================\r\n");
    printf("Pins  : Relay=GPIO%d  LED=GPIO%d  Joy=GPIO%d\r\n",
           RELAY_PIN, LED_PIN, JOYSTICK_SW_PIN);
    printf("LCD   : 16x2 I2C SDA=GPIO21 SCL=GPIO22 addr=0x27\r\n");
    printf("Cond. : Debounce=%dms  Validation=%dms\r\n",
           DEBOUNCE_TIME_MS, VALIDATION_TIME_MS);
    printf("Tasks : T1=%dms T2=%dms T3=%dms\r\n",
           TASK1_REC, TASK2_REC, TASK3_REC);
    printf("Serial: on  off  toggle  status\r\n");
    printf("Sync  : mutex on all shared state\r\n");

    xTaskCreate(Task1_Input, "T1-Input", STACK_TASK1, NULL, 3, NULL);
    xTaskCreate(Task2_Conditioning, "T2-Cond", STACK_TASK2, NULL, 3, NULL);
    xTaskCreate(Task3_Report, "T3-Report", STACK_TASK3, NULL, 2, NULL);

    printf("Created 3 FreeRTOS tasks. Starting...\r\n\r\n");

    tasks_startupBlink();
}

void loop()
{
}
