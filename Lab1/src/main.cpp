//=============================================================================
// main.cpp - Main Application Entry Point
// LED Control System via Serial Interface
//
// Author: SI Lab Student
// Date: 12 February 2026
// Platform: Arduino Mega 2560 (configurable via platformio.ini)
//=============================================================================

#include <Arduino.h>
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

Led statusLed(LED_PIN, true);              // LED controller
SerialComm serial(SERIAL_BAUD);            // Serial communication
CommandParser parser(&statusLed, &serial); // Command parser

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
    // Initialize serial communication
    serial.begin();
    delay(500); // Short delay for stability

    // Initialize LED
    statusLed.begin();

    // Display welcome message
    serial.printWelcome(APP_NAME);
    serial.printf("Platform: %s\n", APP_PLATFORM);
    serial.printf("LED Pin: %d\n", LED_PIN);
    serial.printf("Baud Rate: %lu\n", (unsigned long)SERIAL_BAUD);
    serial.println("");
    serial.println("Type 'help' for available commands");
    serial.println("");

    // Visual feedback - blink LED on startup
    statusLed.blink(3, 150);

    // Show prompt
    serial.printPrompt("> ");
}

//=============================================================================
// Main Loop Function
//=============================================================================

void loop()
{
    // Update serial communication (read incoming data)
    serial.update();

    // Check if a complete command has been received
    if (serial.isCommandReady())
    {
        // Get the command
        const char *command = serial.getCommand();

        // Parse and execute the command
        parser.parseCommand(command);

        // Clear command buffer
        serial.clearCommand();

        // Display prompt for next command
        serial.printPrompt("> ");
    }
}
