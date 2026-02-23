//=============================================================================
// SerialComm.h - Serial Communication Module Header
// Reusable STDIO-based serial communication functionality
//=============================================================================

#ifndef SERIAL_COMM_H
#define SERIAL_COMM_H

#include <stdint.h>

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
};

#endif // SERIAL_COMM_H
