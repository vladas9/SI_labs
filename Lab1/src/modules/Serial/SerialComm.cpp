//=============================================================================
// SerialComm.cpp - Serial Communication Module Implementation
// Reusable STDIO-based serial communication functionality
//=============================================================================

#include "SerialComm.h"
#include <Arduino.h>
#include <stdio.h>
#include <stdarg.h>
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
    return Serial.read();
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

void SerialComm::print(const char *text)
{
    printf("%s", text);
}

void SerialComm::println(const char *text)
{
    printf("%s\n", text);
}

void SerialComm::printf(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    ::vprintf(format, args);
    va_end(args);
}

bool SerialComm::available()
{
    return Serial.available() > 0;
}

void SerialComm::update()
{
    if (commandReady)
        return;

    // Read a complete line using scanf (blocks until newline is entered).
    // The leading space skips any residual whitespace/newline from a prior read.
    if (scanf(" %63[^\n]", commandBuffer) == 1)
    {
        scanf("%*c"); // Consume the trailing newline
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
    printf("%s", prompt);
    fflush(stdout); // Flush so the prompt appears before scanf blocks
}
