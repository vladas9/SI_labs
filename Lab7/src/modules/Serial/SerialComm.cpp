//=============================================================================
// SerialComm.cpp - Serial Communication Module Implementation
// STDIO-based serial communication for task reporting
//=============================================================================

#include "SerialComm.h"

//-----------------------------------------------------------------------------
// AVR stdio stream setup (redirects printf to hardware Serial)
//-----------------------------------------------------------------------------
#if defined(__AVR__)
static int uart_putchar(char c, FILE *stream)
{
    Serial.write(c);
    return 0;
}

static FILE uart_stream;
#endif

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

#if defined(ESP32)
    // ESP32 ROM bootloader outputs at 74880 baud before app starts,
    // which appears as garbled characters at 115200.  Flush the UART
    // and print a clear separator so the first real output is clean.
    Serial.flush(); // wait for TX to finish
    delay(100);
    while (Serial.available())
        Serial.read();      // discard RX garbage
    Serial.print("\r\n\r\n\r\n"); // push past bootloader noise
#endif

#if defined(__AVR__)
    // Redirect stdout to hardware Serial so printf() works
    fdev_setup_stream(&uart_stream, uart_putchar, NULL, _FDEV_SETUP_WRITE);
    stdout = &uart_stream;
#endif
}

bool SerialComm::available()
{
    return Serial.available() > 0;
}
