//=============================================================================
// main.cpp - Main Application Entry Point
// Keypad Code Verification System with LCD Display
//
// Author: SI Lab Student
// Date: 20 February 2026
// Platform: Arduino Mega 2560 (configurable via platformio.ini)
//=============================================================================

#include <Arduino.h>
#include <stdio.h>
#include "modules/Led/Led.h"
#include "modules/Lcd/Lcd.h"
#include "modules/Keypad/Keypad.h"
#include "modules/Serial/SerialComm.h"
#include "modules/CodeValidator/CodeValidator.h"

//=============================================================================
// Configuration from build flags (platformio.ini)
//=============================================================================

// Serial baud rate
#ifndef SERIAL_BAUD
#define SERIAL_BAUD 9600
#endif

// LED pins
#ifndef GREEN_LED_PIN
#define GREEN_LED_PIN 10
#endif

#ifndef RED_LED_PIN
#define RED_LED_PIN 11
#endif

// LCD I2C configuration
#ifndef LCD_I2C_ADDR
#define LCD_I2C_ADDR 0x27
#endif

// LCD dimensions
#ifndef LCD_COLS
#define LCD_COLS 16
#endif

#ifndef LCD_ROWS
#define LCD_ROWS 2
#endif

// Keypad row pins (D2-D5)
#ifndef KEYPAD_ROW1
#define KEYPAD_ROW1 2
#endif

#ifndef KEYPAD_ROW2
#define KEYPAD_ROW2 3
#endif

#ifndef KEYPAD_ROW3
#define KEYPAD_ROW3 4
#endif

#ifndef KEYPAD_ROW4
#define KEYPAD_ROW4 5
#endif

// Keypad column pins (D6-D9)
#ifndef KEYPAD_COL1
#define KEYPAD_COL1 6
#endif

#ifndef KEYPAD_COL2
#define KEYPAD_COL2 7
#endif

#ifndef KEYPAD_COL3
#define KEYPAD_COL3 8
#endif

#ifndef KEYPAD_COL4
#define KEYPAD_COL4 9
#endif

// Code length
#ifndef CODE_LENGTH
#define CODE_LENGTH 4
#endif

//=============================================================================
// Valid access codes (configurable)
//=============================================================================

static const char *VALID_CODE_1 = "1234";
static const char *VALID_CODE_2 = "5678";
static const char *VALID_CODE_3 = "0000";

//=============================================================================
// Global Objects
//=============================================================================

// Serial communication (STDIO redirection)
SerialComm serial(SERIAL_BAUD);

// LEDs for feedback
Led greenLed(GREEN_LED_PIN, true);
Led redLed(RED_LED_PIN, true);

// LCD display (I2C mode)
Lcd lcd(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS);

// Keypad pin arrays
static const uint8_t rowPins[KEYPAD_ROWS] = {
    KEYPAD_ROW1, KEYPAD_ROW2, KEYPAD_ROW3, KEYPAD_ROW4};
static const uint8_t colPins[KEYPAD_COLS] = {
    KEYPAD_COL1, KEYPAD_COL2, KEYPAD_COL3, KEYPAD_COL4};

// Keypad scanner
Keypad keypad(rowPins, colPins);

// Code validator
CodeValidator validator(&greenLed, &redLed, &lcd, CODE_LENGTH);

//=============================================================================
// Application Configuration
//=============================================================================

static const char *APP_NAME = "Code Lock System v1.0";
static const char *APP_PLATFORM =
#ifdef PLATFORM_ARDUINO_MEGA
    "Arduino Mega 2560"
#elif defined(PLATFORM_ARDUINO_UNO)
    "Arduino Uno"
#elif defined(PLATFORM_ESP32)
    "ESP32"
#else
    "Unknown Platform"
#endif
    ;

//=============================================================================
// Setup Function
//=============================================================================

void setup()
{
    // Initialize serial communication (debug terminal only)
    serial.begin();
    delay(500);

    // Initialize LEDs
    greenLed.begin();
    redLed.begin();

    // Initialize LCD
    lcd.begin();

    // Direct LCD test — verify I2C works before STDIO setup
    lcd.printAt(0, 0, "LCD Init OK");
    delay(500);
    lcd.clear();

    // Initialize keypad
    keypad.begin();

    // Register STDIO streams: printf() -> LCD, scanf() -> Keypad
    lcd.registerAsStdout();
    keypad.registerAsStdin();

    // Add valid codes
    validator.addValidCode(VALID_CODE_1);
    validator.addValidCode(VALID_CODE_2);
    validator.addValidCode(VALID_CODE_3);

    // Display welcome on Serial terminal (debug output)
    SerialComm::log("===========================================");
    SerialComm::log(APP_NAME);
    SerialComm::log("===========================================");
    SerialComm::log("Platform: ", APP_PLATFORM);
    SerialComm::log("Green LED Pin: ", GREEN_LED_PIN);
    SerialComm::log("Red LED Pin: ", RED_LED_PIN);
    SerialComm::log("Code Length: ", CODE_LENGTH);
    SerialComm::log("LCD: I2C display");
    SerialComm::log("Keypad: 4x4 matrix on D2-D9");
    SerialComm::log("");
    SerialComm::log("Instructions:");
    SerialComm::log("  - Enter code on keypad");
    SerialComm::log("  - Press '#' to confirm");
    SerialComm::log("  - Press '*' to clear entry");
    SerialComm::log("");

    // Display welcome on LCD via printf (stdout -> LCD)
    printf("\fCode Lock");
    printf("\nSystem v1.0");
    delay(2000);

    // Visual feedback - blink both LEDs on startup
    greenLed.blink(2, 150);
    redLed.blink(2, 150);

    // Show initial entry screen
    validator.updateDisplay();

    SerialComm::log("[READY] System initialized. Waiting for code entry...");
}

//=============================================================================
// Main Loop Function
//=============================================================================

void loop()
{
    // Read key from keypad using scanf (stdin -> Keypad)
    // scanf blocks until a key is pressed
    char key;
    scanf("%c", &key);

    // Feed key to code validator
    ValidationResult result = validator.processKey(key);

    // Log result to serial terminal (debug output)
    switch (result)
    {
    case CODE_VALID:
        SerialComm::log("[RESULT] Access GRANTED");
        break;
    case CODE_INVALID:
        SerialComm::log("[RESULT] Access DENIED");
        break;
    case CODE_INCOMPLETE:
        // Still entering code, no action needed
        break;
    }
}
