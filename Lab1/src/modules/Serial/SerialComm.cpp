//=============================================================================
// SerialComm.cpp - Serial Communication Module Implementation
// Reusable STDIO-based serial communication functionality
//=============================================================================

#include "SerialComm.h"
#include <stdarg.h>
#include <stdio.h>

SerialComm::SerialComm(unsigned long baud)
    : baudRate(baud), bufferIndex(0), commandReady(false)
{
    commandBuffer[0] = '\0';
}

void SerialComm::begin()
{
    Serial.begin(baudRate);

    // Wait for serial connection (important for some boards)
    while (!Serial && millis() < 3000)
    {
        ; // Wait up to 3 seconds
    }

    clearCommand();
}

void SerialComm::print(const char *text)
{
    Serial.print(text);
}

void SerialComm::println(const char *text)
{
    Serial.println(text);
}

void SerialComm::printf(const char *format, ...)
{
    char buffer[128];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    Serial.print(buffer);
}

bool SerialComm::available()
{
    return Serial.available() > 0;
}

void SerialComm::update()
{
    while (Serial.available() > 0 && !commandReady)
    {
        char inChar = (char)Serial.read();

        // Echo character back to terminal
        Serial.print(inChar);

        // Handle backspace
        if (inChar == '\b' || inChar == 127)
        {
            if (bufferIndex > 0)
            {
                bufferIndex--;
                commandBuffer[bufferIndex] = '\0';
                Serial.print(" \b"); // Clear character on terminal
            }
            continue;
        }

        // Handle newline/carriage return
        if (inChar == '\n' || inChar == '\r')
        {
            if (bufferIndex > 0)
            {
                commandBuffer[bufferIndex] = '\0';
                commandReady = true;
                Serial.println(); // New line
            }
            continue;
        }

        // Add character to buffer if there's space
        if (bufferIndex < MAX_COMMAND_LENGTH - 1)
        {
            commandBuffer[bufferIndex++] = inChar;
            commandBuffer[bufferIndex] = '\0';
        }
    }
}

bool SerialComm::isCommandReady()
{
    return commandReady;
}

const char *SerialComm::getCommand()
{
    return commandBuffer;
}

void SerialComm::clearCommand()
{
    bufferIndex = 0;
    commandBuffer[0] = '\0';
    commandReady = false;
}

void SerialComm::printWelcome(const char *message)
{
    println("");
    println("===========================================");
    println(message);
    println("===========================================");
    println("");
}

void SerialComm::printPrompt(const char *prompt)
{
    print(prompt);
}
