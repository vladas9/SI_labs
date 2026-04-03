//=============================================================================
// Tasks.cpp - FreeRTOS Application Task Implementations
// Sensors: KY-038 (analog sound, ADC GPIO34) + DS18B20 (digital temp, GPIO4)
// Display: 16x2 I2C LCD (0x27, SDA=GPIO21, SCL=GPIO22) + STDIO serial
//=============================================================================

#include "Tasks.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <Wire.h>
#include "modules/Led/Led.h"
#include "modules/Lcd/Lcd.h"
#include "modules/AnalogSensor/AnalogSensor.h"
#include "modules/DigitalSensor/DigitalSensor.h"
#include "modules/Conditioning/Conditioning.h"
#include "modules/Threshold/Threshold.h"
#include "modules/Signals/Signals.h"

//=============================================================================
// Compile-time defaults (overridden by platformio.ini -D flags)
//=============================================================================

#ifndef SOUND_SENSOR_PIN
#define SOUND_SENSOR_PIN 34
#endif
#ifndef DS18B20_PIN
#define DS18B20_PIN 4
#endif
#ifndef GREEN_LED_PIN
#define GREEN_LED_PIN 25
#endif
#ifndef RED_LED_PIN
#define RED_LED_PIN 26
#endif
#ifndef LCD_I2C_ADDR
#define LCD_I2C_ADDR 0x27
#endif
#ifndef LCD_COLS
#define LCD_COLS 16
#endif
#ifndef LCD_ROWS
#define LCD_ROWS 2
#endif
#ifndef SOUND_THRESH_HIGH
#define SOUND_THRESH_HIGH 2500
#endif
#ifndef SOUND_HYSTERESIS
#define SOUND_HYSTERESIS 200
#endif
#ifndef TEMP_THRESH_HIGH
#define TEMP_THRESH_HIGH 30
#endif
#ifndef TEMP_HYSTERESIS
#define TEMP_HYSTERESIS 1
#endif
#ifndef ALERT_DEBOUNCE_MS
#define ALERT_DEBOUNCE_MS 500
#endif
#ifndef ANALOG_SAT_MIN
#define ANALOG_SAT_MIN 0
#endif
#ifndef ANALOG_SAT_MAX
#define ANALOG_SAT_MAX 4095
#endif

// Task timing
#ifndef TASK1_REC
#define TASK1_REC 50
#endif
#ifndef TASK1_OFFSET
#define TASK1_OFFSET 0
#endif
#ifndef TASK2_REC
#define TASK2_REC 1000
#endif
#ifndef TASK2_OFFSET
#define TASK2_OFFSET 10
#endif
#ifndef TASK3_REC
#define TASK3_REC 50
#endif
#ifndef TASK3_OFFSET
#define TASK3_OFFSET 5
#endif
#ifndef TASK4_REC
#define TASK4_REC 100
#endif
#ifndef TASK4_OFFSET
#define TASK4_OFFSET 20
#endif
#ifndef TASK5_REC
#define TASK5_REC 500
#endif
#ifndef TASK5_OFFSET
#define TASK5_OFFSET 50
#endif

//=============================================================================
// Hardware instances
//=============================================================================

static Led           greenLed(GREEN_LED_PIN, true);
static Led           redLed(RED_LED_PIN, true);
static AnalogSensor  soundSensor(SOUND_SENSOR_PIN, 4095);
static DigitalSensor tempSensor(DS18B20_PIN);
static Conditioning  conditioning(ANALOG_SAT_MIN, ANALOG_SAT_MAX);
static Threshold     soundThresh((float)SOUND_THRESH_HIGH, (float)SOUND_HYSTERESIS,
                                 ALERT_DEBOUNCE_MS);
static Threshold     tempThresh((float)TEMP_THRESH_HIGH, (float)TEMP_HYSTERESIS,
                                ALERT_DEBOUNCE_MS);
static Lcd           lcd(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS);

//=============================================================================

void tasks_initHardware(void)
{
    greenLed.begin();
    redLed.begin();
    tempSensor.begin();
    soundSensor.begin();
    Wire.begin(21, 22); // SDA=GPIO21, SCL=GPIO22
    lcd.begin();
    signals_init();

    lcd.showSplash("Sensor Monitor", "Initialising...");
    delay(1500);
    lcd.clear();
}

void tasks_startupBlink(void)
{
    greenLed.blink(3, 120);
    redLed.blink(3, 120);
}

//=============================================================================
// Task 1 — KY-038 Analog Sound Acquisition (50 ms)
// Reads raw ADC value and publishes it via Signals
//=============================================================================

void Task1_AnalogAcq(void *pvParameters)
{
    (void)pvParameters;

    if (TASK1_OFFSET > 0)
        vTaskDelay(pdMS_TO_TICKS(TASK1_OFFSET));

    TickType_t xLastWake = xTaskGetTickCount();

    for (;;)
    {
        int raw = soundSensor.readRaw();
        sig_setAnalogRaw(raw);

        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(TASK1_REC));
    }
}

//=============================================================================
// Task 2 — DS18B20 Digital Temperature Acquisition (1000 ms)
// requestTemperatures() blocks ~750 ms (12-bit conversion)
// This is fine inside the 1000 ms period
//=============================================================================

void Task2_DigitalAcq(void *pvParameters)
{
    (void)pvParameters;

    if (TASK2_OFFSET > 0)
        vTaskDelay(pdMS_TO_TICKS(TASK2_OFFSET));

    TickType_t xLastWake = xTaskGetTickCount();

    for (;;)
    {
        float tempC = tempSensor.readTempC(); // blocking ~750 ms
        bool  valid = tempSensor.isLastReadValid();

        sig_setDigitalTemp(tempC, valid);

        printf("[T2] DS18B20: %.2f C  valid=%s\n", tempC, valid ? "YES" : "NO");
        fflush(stdout);

        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(TASK2_REC));
    }
}

//=============================================================================
// Task 3 — Signal Conditioning (50 ms)
// Applies saturation → median filter (5-sample) → weighted avg [.25/.50/.25]
//=============================================================================

void Task3_Conditioning(void *pvParameters)
{
    (void)pvParameters;

    if (TASK3_OFFSET > 0)
        vTaskDelay(pdMS_TO_TICKS(TASK3_OFFSET));

    TickType_t xLastWake = xTaskGetTickCount();

    for (;;)
    {
        int rawAdc = 0;
        sig_getAnalogRaw(&rawAdc);

        float conditioned = conditioning.process(rawAdc);

        ConditionedData cd;
        cd.saturated  = conditioning.getLastSaturated();
        cd.median     = conditioning.getLastMedian();
        cd.weightedAvg = conditioned;
        cd.percent    = soundSensor.rawToPercent((int)conditioned);

        sig_setConditioned(cd);

        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(TASK3_REC));
    }
}

//=============================================================================
// Task 4 — Threshold Alert with Hysteresis + Debounce (100 ms)
// Green LED = all OK, Red LED = any sensor in ALERT state
//=============================================================================

void Task4_ThresholdAlert(void *pvParameters)
{
    (void)pvParameters;

    if (TASK4_OFFSET > 0)
        vTaskDelay(pdMS_TO_TICKS(TASK4_OFFSET));

    TickType_t xLastWake = xTaskGetTickCount();

    for (;;)
    {
        // Sound threshold — uses weighted-avg conditioned ADC value
        ConditionedData cd = sig_getConditioned();
        soundThresh.update(cd.weightedAvg);

        // Temperature threshold — uses DS18B20 reading
        float tempC = 0.0f;
        bool  tValid = sig_getDigitalTemp(&tempC);
        if (tValid)
            tempThresh.update(tempC);

        bool anyAlert = soundThresh.isAlert() || tempThresh.isAlert();

        if (anyAlert)
        {
            redLed.turnOn();
            greenLed.turnOff();
        }
        else
        {
            greenLed.turnOn();
            redLed.turnOff();
        }

        sig_setAlerts(soundThresh.isAlert(), tempThresh.isAlert(),
                      soundThresh.getStatusStr(), tempThresh.getStatusStr());

        // Log intermediate conditioning and alert states to serial
        printf("[T4] Sat:%4d Med:%4d Avg:%6.1f Pct:%3d%%"
               "  Snd:%s  Tmp:%s (%.1fC)\n",
               cd.saturated, cd.median, cd.weightedAvg, cd.percent,
               soundThresh.getStatusStr(), tempThresh.getStatusStr(),
               tValid ? tempC : 0.0f);
        fflush(stdout);

        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(TASK4_REC));
    }
}

//=============================================================================
// Task 5 — LCD Display & Serial Report (500 ms)
//
// 16x2 LCD layout:
//   Row 0: "S:####  T:##.#C "   (sound ADC, DS18B20 temp)
//   Row 1: "Snd:XXXX Tp:XXXX"  (alert status 4-char each)
//=============================================================================

static unsigned long reportCount = 0;

// Truncate a 7-char status string to 4 chars for 16x2 LCD
static const char *shortStatus(const char *s)
{
    if (s[0] == 'A') return "ALRT";   // "ALERT! "
    if (s[0] == 'P') return "PEND";   // "PENDING"
    if (s[0] == 'C') return "CLR ";   // "CLRING "
    return "OK  ";                     // "OK     "
}

void Task5_Display(void *pvParameters)
{
    (void)pvParameters;

    if (TASK5_OFFSET > 0)
        vTaskDelay(pdMS_TO_TICKS(TASK5_OFFSET));

    TickType_t xLastWake = xTaskGetTickCount();
    char line[17]; // 16 chars + null terminator

    for (;;)
    {
        reportCount++;

        ConditionedData cd   = sig_getConditioned();
        AlertStatus     al   = sig_getAlerts();
        float tempC = 0.0f;
        bool  tValid = sig_getDigitalTemp(&tempC);

        // --- LCD Row 0: "S:NNNN  T:NN.NC " ---
        snprintf(line, sizeof(line), "S:%-4d  T:%5.1fC",
                 cd.median,
                 tValid ? tempC : 0.0f);
        lcd.printAt(0, 0, line);

        // --- LCD Row 1: "Snd:XXXX Tp:XXXX" ---
        snprintf(line, sizeof(line), "Snd:%-4s Tp:%-4s",
                 shortStatus(al.soundStr), shortStatus(al.tempStr));
        lcd.printAt(0, 1, line);

        // --- Structured serial report ---
        printf("\n==========================================\n");
        printf("[REPORT #%lu]  Uptime: %lu ms\n", reportCount, millis());
        printf("==========================================\n");
        printf("  KY-038  | Sat: %4d | Med: %4d"
               " | Avg: %6.1f | Level: %3d%%\n",
               cd.saturated, cd.median, cd.weightedAvg, cd.percent);
        printf("  DS18B20 | Temp: %6.2f C | Valid: %s\n",
               tValid ? tempC : 0.0f, tValid ? "YES" : "NO ");
        printf("  Alerts  | Sound: %-8s | Temp: %-8s\n",
               al.soundStr, al.tempStr);
        printf("  Thresh  | Sound>=%d ADC (hyst %d)"
               " | Temp>=%.0fC (hyst %.0fC) | Debounce=%dms\n",
               SOUND_THRESH_HIGH, SOUND_HYSTERESIS,
               (float)TEMP_THRESH_HIGH, (float)TEMP_HYSTERESIS,
               ALERT_DEBOUNCE_MS);
        printf("==========================================\n");
        fflush(stdout);

        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(TASK5_REC));
    }
}
