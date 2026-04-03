//=============================================================================
// Tasks.cpp - FreeRTOS Application Task Implementations
// Lab 7: ON-OFF Control + Signal Conditioning (Debounce + Validation)
// Inputs: Joystick switch (GPIO25) + Serial (on/off/toggle/status)
// Actuators: Relay (GPIO23) + LED (GPIO26)
// Display: 16x2 I2C LCD (0x27, SDA=GPIO21, SCL=GPIO22) + STDIO serial
//=============================================================================

#include "Tasks.h"
#include <string.h>

// Serial.printf is unreliable in some ESP32 Arduino/FreeRTOS builds.
// Use this wrapper instead: snprintf into a fixed buffer, then Serial.print.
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
#include "modules/SignalConditioner/SignalConditioner.h"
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
#ifndef JOYSTICK_SW_PIN
#define JOYSTICK_SW_PIN 25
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
static Joystick         joystick(JOYSTICK_SW_PIN);
static SignalConditioner conditioner(DEBOUNCE_TIME_MS, VALIDATION_TIME_MS);
static Lcd              lcd(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS);

//=============================================================================

void tasks_initHardware(void)
{
    led.begin();
    relay.begin();
    joystick.begin();
    Wire.begin(21, 22);
    lcd.begin();
    appstate_init();

    lcd.showSplash("ON-OFF Control", "Initialising...");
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
// Reads joystick switch (toggle on press) + serial commands
//=============================================================================

void Task1_Input(void *pvParameters)
{
    (void)pvParameters;
    if (TASK1_OFFSET > 0) vTaskDelay(pdMS_TO_TICKS(TASK1_OFFSET));
    TickType_t xLastWake = xTaskGetTickCount();

    for (;;)
    {
        CmdState_t current = appstate_getCommand();

        // Joystick press → toggle command
        if (joystick.wasPressed())
        {
            CmdState_t next = (current == CMD_ON) ? CMD_OFF : CMD_ON;
            appstate_setCommand(next);
            serialLog("[T1] Joystick toggle -> %s\r\n", next == CMD_ON ? "ON" : "OFF");
            Serial.print("");
        }

        // Serial command parsing
        processSerialInput();
        if (appstate_hasSerialCmd())
        {
            char raw[32];
            appstate_getSerialCmd(raw, sizeof(raw));

            char cmd[32];
            if (sscanf(raw, "%31s", cmd) == 1)
            {
                if (strcmp(cmd, "on") == 0)
                {
                    appstate_setCommand(CMD_ON);
                    serialLog("[T1] Serial: ON\r\n");
                }
                else if (strcmp(cmd, "off") == 0)
                {
                    appstate_setCommand(CMD_OFF);
                    serialLog("[T1] Serial: OFF\r\n");
                }
                else if (strcmp(cmd, "toggle") == 0)
                {
                    CmdState_t next = (current == CMD_ON) ? CMD_OFF : CMD_ON;
                    appstate_setCommand(next);
                    serialLog("[T1] Serial: toggle -> %s\r\n", next == CMD_ON ? "ON" : "OFF");
                }
                else if (strcmp(cmd, "status") == 0)
                {
                    serialLog("[STATUS] Cmd:%s Conditioned:%s Relay:%s Toggles:%lu\r\n",
                           appstate_getCommand()    == CMD_ON ? "ON" : "OFF",
                           appstate_getConditioned() == CMD_ON ? "ON" : "OFF",
                           appstate_getRelayState()           ? "ON" : "OFF",
                           (unsigned long)appstate_getToggleCount());
                }
                else
                {
                    serialLog("[T1] Unknown: '%s'. Commands: on off toggle status\r\n", cmd);
                }
                Serial.print("");
            }
        }

        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(TASK1_REC));
    }
}

//=============================================================================
// Task 2 — Signal Conditioning (50 ms)
// Debounce + Validation → drive relay and LED
//=============================================================================

void Task2_Conditioning(void *pvParameters)
{
    (void)pvParameters;
    if (TASK2_OFFSET > 0) vTaskDelay(pdMS_TO_TICKS(TASK2_OFFSET));
    TickType_t xLastWake = xTaskGetTickCount();

    for (;;)
    {
        CmdState_t rawCmd   = appstate_getCommand();
        int        result   = conditioner.process((int)rawCmd);
        CmdState_t conditioned = (CmdState_t)result;
        CmdState_t previous    = appstate_getConditioned();

        appstate_setConditioned(conditioned);

        if (conditioned != previous)
        {
            bool on = (conditioned == CMD_ON);
            relay.setState(on);
            led.setState(on);
            appstate_setRelayState(on);
            appstate_incrementToggleCount();

            serialLog("[T2] Relay %s (toggle #%lu)\r\n",
                   on ? "ON" : "OFF",
                   (unsigned long)appstate_getToggleCount());
            Serial.print("");
        }

        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(TASK2_REC));
    }
}

//=============================================================================
// Task 3 — LCD Display & Serial Report (500 ms)
//
// 16x2 LCD layout:
//   Row 0: "Cmd:ON  Rly:ON "
//   Row 1: "Cnd:ON   T:####"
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

        CmdState_t cmd   = appstate_getCommand();
        CmdState_t cond  = appstate_getConditioned();
        bool       relay = appstate_getRelayState();
        uint32_t   tgl   = appstate_getToggleCount();

        const char *cmdStr  = (cmd  == CMD_ON) ? "ON " : "OFF";
        const char *condStr = (cond == CMD_ON) ? "ON " : "OFF";
        const char *rlyStr  = relay             ? "ON " : "OFF";

        // Row 0: command + relay state
        snprintf(line, sizeof(line), "Cmd:%s Rly:%s", cmdStr, rlyStr);
        lcd.printAt(0, 0, line);

        // Row 1: conditioned state + toggle count
        snprintf(line, sizeof(line), "Cnd:%s  T:%4lu", condStr, (unsigned long)tgl);
        lcd.printAt(0, 1, line);

        // Serial plotter
        serialLog("Cmd:%d,Conditioned:%d,Relay:%d\r\n",
               (int)cmd, (int)cond, relay ? 1 : 0);

        // Full report every 10 x 500ms = 5 seconds
        if (reportCount % 10 == 0)
        {
            serialLog("\r\n==========================================\r\n");
            serialLog("[REPORT #%lu]  Uptime: %lu ms\r\n", reportCount, millis());
            serialLog("==========================================\r\n");
            serialLog("  Command     : %s\r\n", cmdStr);
            serialLog("  Conditioned : %s\r\n", condStr);
            serialLog("  Relay       : %s\r\n", rlyStr);
            serialLog("  Toggles     : %lu\r\n", (unsigned long)tgl);
            serialLog("  Debounce    : %d ms\r\n", DEBOUNCE_TIME_MS);
            serialLog("  Validation  : %d ms\r\n", VALIDATION_TIME_MS);
            serialLog("==========================================\r\n");
        }
        Serial.print("");

        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(TASK3_REC));
    }
}
