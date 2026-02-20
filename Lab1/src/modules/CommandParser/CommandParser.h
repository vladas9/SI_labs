//=============================================================================
// CommandParser.h - Command Parser Module Header
// Reusable command parsing and execution functionality
//=============================================================================

#ifndef COMMAND_PARSER_H
#define COMMAND_PARSER_H

#include <Arduino.h>

// Forward declarations
class Led;
class SerialComm;

/**
 * @brief Command Parser Class
 *
 * Parses and executes commands received from serial interface.
 * Provides extensible command handling system.
 */
class CommandParser
{
private:
    Led *ledPtr;           // Pointer to LED controller
    SerialComm *serialPtr; // Pointer to Serial communication

    /**
     * @brief Convert string to lowercase
     *
     * @param str String to convert (modified in place)
     */
    void toLowerCase(char *str);

    /**
     * @brief Trim whitespace from string
     *
     * @param str String to trim
     * @return char* Trimmed string
     */
    char *trim(char *str);

    /**
     * @brief Compare two strings (case insensitive)
     *
     * @param str1 First string
     * @param str2 Second string
     * @return true if strings match, false otherwise
     */
    bool compareIgnoreCase(const char *str1, const char *str2);

public:
    /**
     * @brief Construct a new CommandParser object
     *
     * @param led Pointer to LED controller
     * @param serial Pointer to Serial communication
     */
    CommandParser(Led *led, SerialComm *serial);

    /**
     * @brief Parse and execute command
     *
     * @param command Command string to parse
     * @return true if command was valid, false otherwise
     */
    bool parseCommand(const char *command);

    /**
     * @brief Execute LED ON command
     */
    void executeLedOn();

    /**
     * @brief Execute LED OFF command
     */
    void executeLedOff();

    /**
     * @brief Execute HELP command
     */
    void executeHelp();

    /**
     * @brief Execute STATUS command
     */
    void executeStatus();

    /**
     * @brief Handle unknown command
     *
     * @param command Unknown command string
     */
    void handleUnknownCommand(const char *command);
};

#endif // COMMAND_PARSER_H
