//=============================================================================
// Tasks.cpp - FreeRTOS Application Task Implementations
// Sensors: KY-038 (analog sound, ADC GPIO34) + DS18B20 (digital temp, GPIO4)
// Display: 16x2 I2C LCD (0x27, SDA=GPIO21, SCL=GPIO22) + STDIO serial
// Lab 6: Signal Conditioning (saturation, median, weighted avg) + threshold alert
//=============================================================================

#include "Tasks.h"
#include <stdio.h>
#include <stdlib.h>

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
#ifndef ANALOG_SAT_MIN
#define ANALOG_SAT_MIN 0
#endif
#ifndef ANALOG_SAT_MAX
#define ANALOG_SAT_MAX 4095
#endif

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
// Both sensors use the same Conditioning module (float pipeline)
// KY-038: 0–4095 ADC range, 5-sample median (fast, 50 ms period)
// DS18B20: -10–85 °C range, 3-sample median (slow, 1000 ms period)
static Conditioning soundConditioning(ANALOG_SAT_MIN, ANALOG_SAT_MAX, 5);
static Conditioning tempConditioning(-10.0f, 85.0f, 3);
static Threshold     soundThresh((float)SOUND_THRESH, (float)SOUND_HYSTERESIS,
                                 ALERT_DEBOUNCE_MS);
static Threshold     tempThresh((float)TEMP_THRESH, (float)TEMP_HYSTERESIS,
                                ALERT_DEBOUNCE_MS);
static Lcd           lcd(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS);

//=============================================================================

void tasks_initHardware(void)
{
    greenLed.begin();
    redLed.begin();
    tempSensor.begin();
    soundSensor.begin();
    Wire.begin(21, 22);
    lcd.begin();
    signals_init();

    lcd.showSplash("Signal Cond.", "Initialising...");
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
//=============================================================================

void Task1_AnalogAcq(void *pvParameters)
{
    (void)pvParameters;
    if (TASK1_OFFSET > 0) vTaskDelay(pdMS_TO_TICKS(TASK1_OFFSET));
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
//=============================================================================

void Task2_DigitalAcq(void *pvParameters)
{
    (void)pvParameters;
    if (TASK2_OFFSET > 0) vTaskDelay(pdMS_TO_TICKS(TASK2_OFFSET));
    TickType_t xLastWake = xTaskGetTickCount();

    for (;;)
    {
        float tempC = tempSensor.readTempC();
        bool  valid = tempSensor.isLastReadValid();
        sig_setDigitalTemp(tempC, valid);

        ConditionedTempData ct;
        ct.raw   = tempC;
        ct.valid = valid;
        if (valid)
        {
            float conditioned = tempConditioning.process(tempC);
            ct.saturated      = tempConditioning.getLastSaturated();
            ct.median         = tempConditioning.getLastMedian();
            ct.weightedAvg    = conditioned;
        }
        else
        {
            ct.saturated   = 0.0f;
            ct.median      = 0.0f;
            ct.weightedAvg = 0.0f;
        }
        sig_setConditionedTemp(ct);

        printf("[T2] DS18B20: raw=%.2fC sat=%.2fC med=%.2fC avg=%.2fC valid=%s\n",
               ct.raw, ct.saturated, ct.median, ct.weightedAvg,
               valid ? "YES" : "NO");
        fflush(stdout);

        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(TASK2_REC));
    }
}

//=============================================================================
// Task 3 — Signal Conditioning (50 ms)
// Saturation → Median filter (5-sample) → Weighted avg [0.25 / 0.50 / 0.25]
// Publishes all intermediate pipeline values for display
//=============================================================================

void Task3_Conditioning(void *pvParameters)
{
    (void)pvParameters;
    if (TASK3_OFFSET > 0) vTaskDelay(pdMS_TO_TICKS(TASK3_OFFSET));
    TickType_t xLastWake = xTaskGetTickCount();

    for (;;)
    {
        int rawAdc = 0;
        sig_getAnalogRaw(&rawAdc);

        float conditioned = soundConditioning.process((float)rawAdc);

        ConditionedData cd;
        cd.raw         = rawAdc;
        cd.saturated   = (int)soundConditioning.getLastSaturated();
        cd.median      = (int)soundConditioning.getLastMedian();
        cd.weightedAvg = conditioned;
        cd.percent     = soundSensor.rawToPercent((int)conditioned);

        sig_setConditioned(cd);

        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(TASK3_REC));
    }
}

//=============================================================================
// Task 4 — Threshold Alert with Hysteresis + Debounce (100 ms)
// Logs intermediate conditioning values and alert states to serial
//=============================================================================

void Task4_ThresholdAlert(void *pvParameters)
{
    (void)pvParameters;
    if (TASK4_OFFSET > 0) vTaskDelay(pdMS_TO_TICKS(TASK4_OFFSET));
    TickType_t xLastWake = xTaskGetTickCount();

    for (;;)
    {
        ConditionedData     cd = sig_getConditioned();
        ConditionedTempData ct = sig_getConditionedTemp();
        soundThresh.update(cd.weightedAvg);

        float tempC = 0.0f;
        bool  tValid = sig_getDigitalTemp(&tempC);
        if (ct.valid) tempThresh.update(ct.weightedAvg);

        bool anyAlert = soundThresh.isAlert() || tempThresh.isAlert();
        if (anyAlert) { redLed.turnOn();  greenLed.turnOff(); }
        else          { greenLed.turnOn(); redLed.turnOff();  }

        sig_setAlerts(soundThresh.isAlert(), tempThresh.isAlert(),
                      soundThresh.getStatusStr(), tempThresh.getStatusStr());

        printf("[T4] Snd: Raw:%4d Sat:%4d Med:%4d Avg:%6.1f Pct:%3d%% -> %s\n",
               cd.raw, cd.saturated, cd.median, cd.weightedAvg, cd.percent,
               soundThresh.getStatusStr());
        printf("[T4] Tmp: Raw:%.2f Sat:%.2f Med:%.2f Avg:%.2f -> %s\n",
               ct.raw, ct.saturated, ct.median, ct.weightedAvg,
               tempThresh.getStatusStr());
        fflush(stdout);

        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(TASK4_REC));
    }
}

//=============================================================================
// Task 5 — LCD Display & Serial Report (500 ms)
//
// 16x2 LCD layout:
//   Row 0: "S:NNNN->NN% T:##C"
//   Row 1: "Snd:XXXX Tp:XXXX"
//=============================================================================

static unsigned long reportCount = 0;

static const char *shortStatus(const char *s)
{
    if (s[0] == 'A') return "ALRT";
    if (s[0] == 'P') return "PEND";
    if (s[0] == 'C') return "CLR ";
    return "OK  ";
}

void Task5_Display(void *pvParameters)
{
    (void)pvParameters;
    if (TASK5_OFFSET > 0) vTaskDelay(pdMS_TO_TICKS(TASK5_OFFSET));
    TickType_t xLastWake = xTaskGetTickCount();
    char line[17];

    for (;;)
    {
        reportCount++;

        ConditionedData     cd  = sig_getConditioned();
        ConditionedTempData ct  = sig_getConditionedTemp();
        AlertStatus         al  = sig_getAlerts();

        // Row 0: sound median + level % + conditioned temp
        snprintf(line, sizeof(line), "S:%-4d T:%5.2fC ",
                 cd.median, ct.valid ? ct.weightedAvg : 0.0f);
        lcd.printAt(0, 0, line);

        // Row 1: alert status
        snprintf(line, sizeof(line), "Snd:%-4s Tp:%-4s",
                 shortStatus(al.soundStr), shortStatus(al.tempStr));
        lcd.printAt(0, 1, line);

        printf("\n==========================================\n");
        printf("[REPORT #%lu]  Uptime: %lu ms\n", reportCount, millis());
        printf("==========================================\n");
        printf("  KY-038  | Raw: %4d | Sat: %4d | Med: %4d"
               " | Avg: %6.1f | Lvl: %3d%%\n",
               cd.raw, cd.saturated, cd.median, cd.weightedAvg, cd.percent);
        printf("  DS18B20 | Raw: %6.2fC | Sat: %6.2fC | Med: %6.2fC"
               " | Avg: %6.2fC | Valid: %s\n",
               ct.raw, ct.saturated, ct.median, ct.weightedAvg,
               ct.valid ? "YES" : "NO ");
        printf("  Alerts  | Sound: %-8s | Temp: %-8s\n",
               al.soundStr, al.tempStr);
        printf("  Thresh  | Sound>%d ADC (hyst %d)"
               " | Temp>%.0fC (hyst %.0fC) | Debounce=%dms\n",
               SOUND_THRESH, SOUND_HYSTERESIS,
               (float)TEMP_THRESH, (float)TEMP_HYSTERESIS,
               ALERT_DEBOUNCE_MS);
        printf("==========================================\n");
        fflush(stdout);

        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(TASK5_REC));
    }
}
