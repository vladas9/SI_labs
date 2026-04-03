#include <Arduino.h>
#include <stdio.h>
#include "modules/Led/Led.h"
#include "modules/Lcd/Lcd.h"
#include "modules/Keypad/Keypad.h"
#include "modules/Serial/SerialComm.h"
#include "modules/CodeValidator/CodeValidator.h"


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


static const char *VALID_CODE_1 = "1234";
static const char *VALID_CODE_2 = "5678";
static const char *VALID_CODE_3 = "0000";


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

Keypad keypad(rowPins, colPins);

CodeValidator validator(&greenLed, &redLed, &lcd, CODE_LENGTH);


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

void setup()
{
    serial.begin();
    delay(500);

    greenLed.begin();
    redLed.begin();

    lcd.begin();

    lcd.printAt(0, 0, "LCD Init OK");
    delay(500);
    lcd.clear();

    keypad.begin();

    lcd.registerAsStdout();
    keypad.registerAsStdin();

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

    printf("\fCode Lock");
    printf("\nSystem v1.0");
    delay(2000);

    greenLed.blink(2, 150);
    redLed.blink(2, 150);

    validator.updateDisplay();

    SerialComm::log("[READY] System initialized. Waiting for code entry...");
}

void loop()
{
    char key;
    scanf("%c", &key);

    ValidationResult result = validator.processKey(key);

    switch (result)
    {
    case CODE_VALID:
        SerialComm::log("[RESULT] Access GRANTED");
        break;
    case CODE_INVALID:
        SerialComm::log("[RESULT] Access DENIED");
        break;
    case CODE_INCOMPLETE:
        break;
    }
}
