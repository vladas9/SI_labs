#include <Arduino.h>
#include <stdio.h>
#include "modules/Led/Led.h"
#include "modules/Serial/SerialComm.h"
#include "modules/CommandParser/CommandParser.h"

//=============================================================================
// Configuration
//=============================================================================

// Get pin configuration from build flags (platformio.ini)
#ifndef LED_PIN
#define LED_PIN 13 // Default to built-in LED
#endif

#ifndef SERIAL_BAUD
#define SERIAL_BAUD 9600 // Default baud rate
#endif

//=============================================================================
// Global Objects
//=============================================================================

Led statusLed(LED_PIN, true);     // LED controller
SerialComm serial(SERIAL_BAUD);   // Serial communication
CommandParser parser(&statusLed); // Command parser

//=============================================================================
// Application Configuration
//=============================================================================

const char *APP_NAME = "LED Control System v1.0";
const char *APP_PLATFORM =
#ifdef PLATFORM_ARDUINO_MEGA
    "Arduino Mega 2560"
#elif defined(PLATFORM_ARDUINO_UNO)
    "Arduino Uno"
#elif defined(PLATFORM_ESP32)
    "ESP32"
#elif defined(PLATFORM_ESP8266)
    "ESP8266"
#else
    "Unknown Platform"
#endif
    ;

//=============================================================================
// Setup Function
//=============================================================================

void setup()
{
    serial.begin();
    delay(500);

    // Initialize LED
    statusLed.begin();

    // Display welcome message
    printf("\n");
    printf("===========================================\n");
    printf("%s\n", APP_NAME);
    printf("===========================================\n");
    printf("\n");
    printf("Platform: %s\n", APP_PLATFORM);
    printf("LED Pin: %d\n", LED_PIN);
    printf("Baud Rate: %lu\n", (unsigned long)SERIAL_BAUD);
    printf("\n");
    printf("Type 'help' for available commands\n");
    printf("\n");

    statusLed.blink(3, 150);
}

void loop()
{
    char command[64];
    printf("> ");
    fflush(stdout);

    if (scanf(" %63[^\n]", command) == 1)
    {
        parser.parseCommand(command);
    }
}
