// main.cpp – Signal Conditioning Monitor (FreeRTOS, Preemptive)
// Lab 6: Part 2 – Analog Signal Conditioning + Threshold Alerting
// Sensors: KY-038 analog sound (GPIO34 ADC) + DS18B20 digital temp (GPIO4 1-Wire)
// Conditioning: saturation, median filter (5-sample), weighted avg [.25/.50/.25]
// Alerting: hysteresis + software debounce
// Display: 16x2 I2C LCD (SDA=GPIO21, SCL=GPIO22, addr=0x27) + STDIO serial

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>
#include <stdio.h>

#include "modules/Serial/SerialComm.h"
#include "modules/Tasks/Tasks.h"

#ifndef SERIAL_BAUD
#define SERIAL_BAUD 115200
#endif
#ifndef SOUND_SENSOR_PIN
#define SOUND_SENSOR_PIN 34
#endif
#ifndef DS18B20_PIN
#define DS18B20_PIN 4
#endif
#ifndef SOUND_THRESH
#define SOUND_THRESH 2000
#endif
#ifndef SOUND_HYSTERESIS
#define SOUND_HYSTERESIS 200
#endif
#ifndef TEMP_THRESH
#define TEMP_THRESH 25
#endif
#ifndef TEMP_HYSTERESIS
#define TEMP_HYSTERESIS 1
#endif
#ifndef ALERT_DEBOUNCE_MS
#define ALERT_DEBOUNCE_MS 500
#endif
#ifndef TASK1_REC
#define TASK1_REC 50
#endif
#ifndef TASK2_REC
#define TASK2_REC 1000
#endif
#ifndef TASK3_REC
#define TASK3_REC 50
#endif
#ifndef TASK4_REC
#define TASK4_REC 100
#endif
#ifndef TASK5_REC
#define TASK5_REC 500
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
#ifndef STACK_TASK4
#define STACK_TASK4 4096
#endif
#ifndef STACK_TASK5
#define STACK_TASK5 8192
#endif

SerialComm serial(SERIAL_BAUD);

void setup()
{
    serial.begin();
    delay(500);

    tasks_initHardware();

    printf("\n===========================================\n");
    printf("Signal Conditioning Monitor v1.0\n");
    printf("Lab 6: KY-038 Analog + DS18B20 Digital\n");
    printf("===========================================\n\n");
    printf("Pins      : KY-038=GPIO%d  DS18B20=GPIO%d\n",
           SOUND_SENSOR_PIN, DS18B20_PIN);
    printf("LCD       : 16x2 I2C SDA=GPIO21 SCL=GPIO22 addr=0x27\n");
    printf("LEDs      : Green=GPIO25 (OK)  Red=GPIO26 (ALERT)\n");
    printf("Cond.     : Saturation -> Median(5) -> WAvg[.25/.50/.25]\n");
    printf("Thresholds: Sound>%d ADC (hyst %d)"
           " | Temp>%.0fC (hyst %.0fC)\n",
           SOUND_THRESH, SOUND_HYSTERESIS,
           (float)TEMP_THRESH, (float)TEMP_HYSTERESIS);
    printf("Debounce  : %d ms\n", ALERT_DEBOUNCE_MS);
    printf("Tasks     : T1=%dms T2=%dms T3=%dms T4=%dms T5=%dms\n",
           TASK1_REC, TASK2_REC, TASK3_REC, TASK4_REC, TASK5_REC);
    printf("Sync      : mutex on all shared signals\n");
    fflush(stdout);

    xTaskCreate(Task1_AnalogAcq,      "T1-SndAcq",  STACK_TASK1, NULL, 5, NULL);
    xTaskCreate(Task2_DigitalAcq,     "T2-TmpAcq",  STACK_TASK2, NULL, 4, NULL);
    xTaskCreate(Task3_Conditioning,   "T3-Cond",    STACK_TASK3, NULL, 3, NULL);
    xTaskCreate(Task4_ThresholdAlert, "T4-Alert",   STACK_TASK4, NULL, 2, NULL);
    xTaskCreate(Task5_Display,        "T5-Display", STACK_TASK5, NULL, 1, NULL);

    printf("Created 5 FreeRTOS tasks. Starting scheduler...\n\n");
    fflush(stdout);

    tasks_startupBlink();
}

void loop()
{
}
