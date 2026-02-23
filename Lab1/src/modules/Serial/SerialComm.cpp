//=============================================================================
// SerialComm.cpp - Serial Communication Module Implementation
// Reusable STDIO-based serial communication functionality
//=============================================================================

#include "SerialComm.h"
#include <Arduino.h>
#include <stdio.h>
#include <string.h>

//-----------------------------------------------------------------------------
// AVR stdio stream setup (redirects printf/scanf to/from hardware Serial)
//-----------------------------------------------------------------------------
#if defined(__AVR__)
static int uart_putchar(char c, FILE *stream)
{
    Serial.write(c);
    return 0;
}

static int uart_getchar(FILE *stream)
{
    while (!Serial.available())
        ;
    int c = Serial.read();
    if (c == '\r')
        c = '\n'; // Normalize CR to LF for scanf
    if (c == '\n')
        Serial.print("\r\n"); // Echo proper line ending
    else
        Serial.write(c); // Echo regular character
    return c;
}

static FILE uart_stream;
#endif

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

#if defined(__AVR__)
    // Redirect stdout and stdin to hardware Serial so printf/scanf work
    fdev_setup_stream(&uart_stream, uart_putchar, uart_getchar, _FDEV_SETUP_RW);
    stdout = &uart_stream;
    stdin = &uart_stream;
#endif

    clearCommand();
}

bool SerialComm::available()
{
    return Serial.available() > 0;
}

void SerialComm::update()
{
    if (commandReady)
        return;

    if (!Serial.available())
        return;

    // Use scanf to read a complete command line from stdin (STDIO)
    // Leading space skips any leftover whitespace/newlines from previous input
    if (scanf(" %63[^\n]", commandBuffer) == 1)
    {
        commandReady = true;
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
