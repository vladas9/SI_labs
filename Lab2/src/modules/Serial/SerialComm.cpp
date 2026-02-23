//=============================================================================
// SerialComm.cpp - Serial Communication Module Implementation
// Debug output via Serial.print() to terminal monitor
//=============================================================================

#include "SerialComm.h"

SerialComm::SerialComm(unsigned long baud)
    : baudRate(baud)
{
}

void SerialComm::begin()
{
    Serial.begin(baudRate);

    // Wait for serial connection (important for some boards)
    while (!Serial && millis() < 3000)
    {
        ; // Wait up to 3 seconds
    }

    // NOTE: STDIO (printf/scanf) is NOT redirected to Serial.
    // stdout -> LCD (via Lcd::registerAsStdout)
    // stdin  -> Keypad (via Keypad::registerAsStdin)
    // Use SerialComm::log() for serial terminal debug output.
}

bool SerialComm::available()
{
    return Serial.available() > 0;
}

void SerialComm::log(const char *msg)
{
    Serial.println(msg);
}

void SerialComm::log(const char *msg, int value)
{
    Serial.print(msg);
    Serial.println(value);
}

void SerialComm::log(const char *msg, const char *value)
{
    Serial.print(msg);
    Serial.println(value);
}
