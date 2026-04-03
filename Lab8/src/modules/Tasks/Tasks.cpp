//=============================================================================
// Tasks.cpp - FreeRTOS Application Task Implementations
// Lab 8: Dual-Actuator Control (Servo + Relay)
// Inputs: Joystick X/Y (servo angle) + SW (relay toggle) + Serial
// Actuators: Relay (GPIO23, binary) + Servo (GPIO19, PWM 50 Hz)
// Conditioning: Saturate → Median(5) → EMA(0.3) → Ramp(2 deg/cycle)
// Display: 16x2 I2C LCD (0x27, SDA=GPIO21, SCL=GPIO22) + STDIO serial
//=============================================================================

#include "Tasks.h"
#include <string.h>
#include <math.h>

static void serialLog(const char *fmt, ...)
{
    char _buf[256];
    va_list _args;
    va_start(_args, fmt);
    vsnprintf(_buf, sizeof(_buf), fmt, _args);
    va_end(_args);
    Serial.print(_buf);
}

#include <Wire.h>
#include "modules/Led/Led.h"
#include "modules/Lcd/Lcd.h"
#include "modules/Relay/Relay.h"
#include "modules/Joystick/Joystick.h"
#include "modules/Servo/Servo.h"
#include "modules/SignalConditioner/SignalConditioner.h"
#include "modules/SignalFilter/SignalFilter.h"
#include "modules/AppState/AppState.h"

//=============================================================================
// Compile-time defaults (overridden by platformio.ini -D flags)
//=============================================================================

#ifndef LED_PIN
#define LED_PIN 26
#endif
#ifndef RELAY_PIN
#define RELAY_PIN 23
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
#ifndef JOYSTICK_CENTER
#define JOYSTICK_CENTER 1860
#endif
#ifndef JOYSTICK_DEADZONE
#define JOYSTICK_DEADZONE 400
#endif
#ifndef SERVO_PIN
#define SERVO_PIN 19
#endif
#ifndef SERVO_PWM_CH
#define SERVO_PWM_CH 0
#endif
#ifndef SERVO_PWM_FREQ
#define SERVO_PWM_FREQ 50
#endif
#ifndef SERVO_PWM_RES
#define SERVO_PWM_RES 16
#endif
#ifndef SERVO_MIN_US
#define SERVO_MIN_US 500
#endif
#ifndef SERVO_MAX_US
#define SERVO_MAX_US 2500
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
#define TASK3_REC 500
#endif
#ifndef TASK3_OFFSET
#define TASK3_OFFSET 50
#endif

//=============================================================================
// Hardware instances
//=============================================================================

static Led              led(LED_PIN, true);
static Relay            relay(RELAY_PIN);
static Joystick         joystick(JOYSTICK_X_PIN, JOYSTICK_Y_PIN, JOYSTICK_SW_PIN,
                                 JOYSTICK_CENTER, JOYSTICK_DEADZONE);
static Servo            servo(SERVO_PIN, SERVO_PWM_CH, SERVO_PWM_FREQ,
                              SERVO_PWM_RES, SERVO_MIN_US, SERVO_MAX_US);
static SignalConditioner relayCond(DEBOUNCE_TIME_MS, VALIDATION_TIME_MS);
static SignalFilter      servoFilter;
static Lcd               lcd(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS);

//=============================================================================

void tasks_initHardware(void)
{
    led.begin();
    relay.begin();
    joystick.begin();
    servo.begin();
    Wire.begin(21, 22);
    lcd.begin();
    appstate_init();

    lcd.showSplash("Dual-Act Control", "Initialising...");
    delay(1500);
    lcd.clear();
}

void tasks_startupBlink(void)
{
    led.blink(3, 120);
}

//=============================================================================
// Serial input helpers
//=============================================================================

static char    serialBuf[32];
static uint8_t serialIdx = 0;

static void processSerialInput(void)
{
    while (Serial.available() > 0)
    {
        char c = (char)Serial.read();
        Serial.write(c);

        if (c == '\n' || c == '\r')
        {
            if (serialIdx > 0)
            {
                serialBuf[serialIdx] = '\0';
                for (uint8_t i = 0; i < serialIdx; i++)
                {
                    if (serialBuf[i] >= 'A' && serialBuf[i] <= 'Z')
                        serialBuf[i] += 32;
                }
                appstate_setSerialCmd(serialBuf);
                serialIdx = 0;
            }
        }
        else if (serialIdx < (uint8_t)(sizeof(serialBuf) - 1))
        {
            serialBuf[serialIdx++] = c;
        }
    }
}

//=============================================================================
// Task 1 — Input Acquisition (50 ms)
// Joystick X/Y → servo target angle | SW → relay toggle | serial commands
//=============================================================================

void Task1_Input(void *pvParameters)
{
    (void)pvParameters;
    if (TASK1_OFFSET > 0) vTaskDelay(pdMS_TO_TICKS(TASK1_OFFSET));
    TickType_t xLastWake = xTaskGetTickCount();

    for (;;)
    {
        // Joystick press → toggle relay power
        if (joystick.wasPressed())
        {
            bool current = appstate_getRelayCmd();
            appstate_setRelayCmd(!current);
            serialLog("[T1] Relay toggle -> %s\r\n", !current ? "ON" : "OFF");
            Serial.print("");
        }

        // Joystick Y axis → increment/decrement servo target
        {
            int   dy    = joystick.readY() - JOYSTICK_CENTER;
            float step  = 1.0f;
            if (dy > JOYSTICK_DEADZONE)
            {
                float t = appstate_getTarget() + step;
                if (t > 180.0f) t = 180.0f;
                appstate_setTarget(t);
            }
            else if (dy < -JOYSTICK_DEADZONE)
            {
                float t = appstate_getTarget() - step;
                if (t < 0.0f) t = 0.0f;
                appstate_setTarget(t);
            }
        }

        // Serial commands
        processSerialInput();
        if (appstate_hasSerialCmd())
        {
            char  raw[32];
            float val;
            char  cmd[16];

            appstate_getSerialCmd(raw, sizeof(raw));

            if (sscanf(raw, "set %f", &val) == 1)
            {
                appstate_setTarget(val);
                serialLog("[T1] Servo target: %.1f\r\n", appstate_getTarget());
            }
            else if (sscanf(raw, "%15s", cmd) == 1)
            {
                if (strcmp(cmd, "on") == 0)
                {
                    appstate_setRelayCmd(true);
                    serialLog("[T1] Relay: ON\r\n");
                }
                else if (strcmp(cmd, "off") == 0)
                {
                    appstate_setRelayCmd(false);
                    serialLog("[T1] Relay: OFF\r\n");
                }
                else if (strcmp(cmd, "center") == 0)
                {
                    appstate_setTarget(90.0f);
                    serialLog("[T1] Servo: center (90)\r\n");
                }
                else if (strcmp(cmd, "status") == 0)
                {
                    serialLog("[STATUS] Relay:%s Target:%.1f Actual:%.1f\r\n",
                           appstate_getRelayState() ? "ON" : "OFF",
                           appstate_getTarget(), appstate_getActual());
                }
                else
                {
                    serialLog("[T1] Unknown: '%s'. Commands: set <angle>, on, off, center, status\r\n", raw);
                }
            }
            Serial.print("");
        }

        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(TASK1_REC));
    }
}

//=============================================================================
// Task 2 — Signal Conditioning (50 ms)
// Relay: debounce + validation
// Servo: saturate → median → EMA → ramp → drive
//=============================================================================

void Task2_Conditioning(void *pvParameters)
{
    (void)pvParameters;
    if (TASK2_OFFSET > 0) vTaskDelay(pdMS_TO_TICKS(TASK2_OFFSET));
    TickType_t xLastWake = xTaskGetTickCount();

    for (;;)
    {
        // --- Binary actuator: Relay ---
        bool relayCmd    = appstate_getRelayCmd();
        int  validated   = relayCond.process((int)relayCmd);
        bool relayOn     = (validated != 0);
        bool prevRelay   = appstate_getRelayState();

        if (relayOn != prevRelay)
        {
            relay.setState(relayOn);
            led.setState(relayOn);
            appstate_setRelayState(relayOn);
            serialLog("[T2] Relay %s\r\n", relayOn ? "ON" : "OFF");
            Serial.print("");
        }

        // --- Analog actuator: Servo ---
        float target   = appstate_getTarget();
        float actual   = appstate_getActual();

        float filtered = servoFilter.process(target, 0.0f, 180.0f);
        appstate_setConditioned(filtered);

        float ramped = SignalFilter::ramp(actual, filtered, RAMP_STEP);

        if (relayOn)
        {
            servo.setAngle(ramped);
        }
        appstate_setActual(ramped);

        // --- Alerts ---
        uint8_t alert = ALERT_NONE;
        if (ramped <= 0.0f + 0.5f)   alert |= ALERT_LIMIT_LO;
        if (ramped >= 180.0f - 0.5f) alert |= ALERT_LIMIT_HI;
        if (fabsf(ramped - filtered) > 1.0f) alert |= ALERT_RAMPING;
        appstate_setAlert(alert);

        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(TASK2_REC));
    }
}

//=============================================================================
// Task 3 — LCD Display & Serial Report (500 ms)
//
// 16x2 LCD layout:
//   Row 0: "Rly:ON  Srv:090"
//   Row 1: "Tgt:090  [ OK ]"
//=============================================================================

static unsigned long reportCount = 0;

void Task3_Report(void *pvParameters)
{
    (void)pvParameters;
    if (TASK3_OFFSET > 0) vTaskDelay(pdMS_TO_TICKS(TASK3_OFFSET));
    TickType_t xLastWake = xTaskGetTickCount();
    char line[17];

    for (;;)
    {
        reportCount++;

        bool    relayState = appstate_getRelayState();
        float   target     = appstate_getTarget();
        float   actual     = appstate_getActual();
        uint8_t alert      = appstate_getAlert();

        const char *status;
        if      (alert & ALERT_RAMPING)  status = "RAMP";
        else if (alert & ALERT_LIMIT_HI) status = "HI! ";
        else if (alert & ALERT_LIMIT_LO) status = "LO! ";
        else                             status = " OK ";

        snprintf(line, sizeof(line), "Rly:%s Srv:%03d",
                 relayState ? "ON " : "OFF", (int)actual);
        lcd.printAt(0, 0, line);

        snprintf(line, sizeof(line), "Tgt:%03d  [%s]", (int)target, status);
        lcd.printAt(0, 1, line);

        // Serial plotter
        serialLog("Relay:%d,Target:%.1f,Actual:%.1f\r\n",
               relayState ? 1 : 0, target, actual);

        // Full report every 10 x 500ms = 5 seconds
        if (reportCount % 10 == 0)
        {
            serialLog("\r\n==========================================\r\n");
            serialLog("[REPORT #%lu]  Uptime: %lu ms\r\n", reportCount, millis());
            serialLog("==========================================\r\n");
            serialLog("  Relay   : %s (binary actuator)\r\n", relayState ? "ON" : "OFF");
            serialLog("  Target  : %.1f deg\r\n", target);
            serialLog("  Actual  : %.1f deg\r\n", actual);
            serialLog("  Filter  : Median(%d) + EMA(%.1f)\r\n", MEDIAN_WINDOW, (float)EMA_ALPHA);
            serialLog("  Ramp    : %.1f deg/cycle\r\n", (float)RAMP_STEP);
            serialLog("  Alert   : %s%s%s%s\r\n",
                   (alert == ALERT_NONE) ? "NONE" : "",
                   (alert & ALERT_LIMIT_LO) ? "LO "  : "",
                   (alert & ALERT_LIMIT_HI) ? "HI "  : "",
                   (alert & ALERT_RAMPING)  ? "RAMP" : "");
            serialLog("==========================================\r\n");
        }
        Serial.print("");

        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(TASK3_REC));
    }
}
