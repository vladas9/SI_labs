//=============================================================================
// SerialComm.h - Serial Communication Module Header
// Reusable STDIO-based serial communication functionality
//=============================================================================

#ifndef SERIAL_COMM_H
#define SERIAL_COMM_H

#include <stdint.h>
#include <stdarg.h>

// Maximum command buffer size
#define MAX_COMMAND_LENGTH 64

/**
 * @brief Serial Communication Class
 *
 * Provides STDIO-based serial communication abstraction.
 * Handles input/output operations with proper buffering.
 */
class SerialComm
{
private:
    unsigned long baudRate;                 // Serial baud rate
    char commandBuffer[MAX_COMMAND_LENGTH]; // Input buffer
    uint8_t bufferIndex;                    // Current position in buffer
    bool commandReady;                      // Flag indicating complete command received

public:
    /**
     * @brief Construct a new SerialComm object
     *
     * @param baud Baud rate for serial communication (default: 9600)
     */
    SerialComm(unsigned long baud = 9600);

    /**
     * @brief Initialize serial communication
     * Must be called in setup()
     */
    void begin();

    /**
     * @brief Print string to serial
     *
     * @param text Text to print
     */
    void print(const char *text);

    /**
     * @brief Print string with newline to serial
     *
     * @param text Text to print
     */
    void println(const char *text);

    /**
     * @brief Print formatted string to serial (printf-style)
     *
     * @param format Format string
     * @param ... Variable arguments
     */
    void printf(const char *format, ...);

    /**
     * @brief Check if data is available to read
     *
     * @return true if data available, false otherwise
     */
    bool available();

    /**
     * @brief Read incoming data and process commands
     * Should be called in loop()
     */
    void update();

    /**
     * @brief Check if a complete command is ready
     *
     * @return true if command ready, false otherwise
     */
    bool isCommandReady();

    /**
     * @brief Get the received command
     *
     * @return const char* Pointer to command string
     */
    const char *getCommand();

    /**
     * @brief Clear command buffer and reset state
     */
    void clearCommand();

    /**
     * @brief Print welcome message
     *
     * @param message Welcome message to display
     */
    void printWelcome(const char *message);

    /**
     * @brief Print command prompt
     *
     * @param prompt Prompt string to display
     */
    void printPrompt(const char *prompt);
};

#endif // SERIAL_COMM_H
