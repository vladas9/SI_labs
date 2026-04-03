//=============================================================================
// SerialComm.h - Serial Communication Module Header
// STDIO-based serial communication for task reporting
//=============================================================================

#ifndef SERIAL_COMM_H
#define SERIAL_COMM_H

#include <Arduino.h>
#include <stdio.h>

/**
 * @brief Serial Communication Class
 *
 * Provides STDIO-based serial communication abstraction.
 * Redirects printf() to Serial for the Idle task reporting.
 * Uses STDIO paradigm (printf/delay in main loop) as required
 * for sequential scheduler reporting.
 */
class SerialComm
{
private:
    unsigned long baudRate; // Serial baud rate

public:
    /**
     * @brief Construct a new SerialComm object
     *
     * @param baud Baud rate for serial communication (default: 9600)
     */
    SerialComm(unsigned long baud = 9600);

    /**
     * @brief Initialize serial communication and redirect STDIO
     * Must be called in setup()
     */
    void begin();

    /**
     * @brief Check if data is available to read
     *
     * @return true if data available, false otherwise
     */
    bool available();
};

#endif // SERIAL_COMM_H
