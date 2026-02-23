//=============================================================================
// SerialComm.h - Serial Communication Module Header
// Debug output via Serial.print() to terminal monitor
//=============================================================================

#ifndef SERIAL_COMM_H
#define SERIAL_COMM_H

#include <Arduino.h>

/**
 * @brief Serial Communication Class
 *
 * Provides debug output to the serial terminal monitor.
 * Uses Serial.print() / Serial.println() for terminal output.
 * STDIO (printf/scanf) is NOT routed here — printf goes to LCD,
 * scanf reads from Keypad. This module is for debug logging only.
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
     * @brief Initialize serial communication (no STDIO redirection)
     * Must be called in setup()
     */
    void begin();

    /**
     * @brief Check if data is available to read
     *
     * @return true if data available, false otherwise
     */
    bool available();

    /**
     * @brief Log a message to the serial terminal
     *
     * @param msg Message string to log
     */
    static void log(const char *msg);

    /**
     * @brief Log a formatted message with an integer value
     *
     * @param msg Message prefix
     * @param value Integer value to append
     */
    static void log(const char *msg, int value);

    /**
     * @brief Log a formatted message with a string value
     *
     * @param msg Message prefix
     * @param value String value to append
     */
    static void log(const char *msg, const char *value);
};

#endif // SERIAL_COMM_H
