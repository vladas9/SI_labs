//=============================================================================
// CommandParser.cpp - Command Parser Module Implementation
// Reusable command parsing and execution functionality
//=============================================================================

#include "CommandParser.h"
#include "../Led/Led.h"
#include "../Serial/SerialComm.h"
#include <string.h>
#include <ctype.h>

CommandParser::CommandParser(Led *led, SerialComm *serial)
    : ledPtr(led), serialPtr(serial)
{
}

void CommandParser::toLowerCase(char *str)
{
    for (int i = 0; str[i]; i++)
    {
        str[i] = tolower(str[i]);
    }
}

char *CommandParser::trim(char *str)
{
    // Trim leading whitespace
    while (isspace((unsigned char)*str))
        str++;

    if (*str == 0)
        return str;

    // Trim trailing whitespace
    char *end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end))
        end--;

    end[1] = '\0';

    return str;
}

bool CommandParser::compareIgnoreCase(const char *str1, const char *str2)
{
    while (*str1 && *str2)
    {
        if (tolower((unsigned char)*str1) != tolower((unsigned char)*str2))
        {
            return false;
        }
        str1++;
        str2++;
    }
    return *str1 == *str2;
}

bool CommandParser::parseCommand(const char *command)
{
    // Create a copy for processing
    char cmdCopy[64];
    strncpy(cmdCopy, command, sizeof(cmdCopy) - 1);
    cmdCopy[sizeof(cmdCopy) - 1] = '\0';

    // Trim and convert to lowercase
    char *trimmedCmd = trim(cmdCopy);

    // Check for empty command
    if (strlen(trimmedCmd) == 0)
    {
        return true; // Silent ignore
    }

    // Parse commands
    if (compareIgnoreCase(trimmedCmd, "led on"))
    {
        executeLedOn();
        return true;
    }
    else if (compareIgnoreCase(trimmedCmd, "led off"))
    {
        executeLedOff();
        return true;
    }
    else if (compareIgnoreCase(trimmedCmd, "help"))
    {
        executeHelp();
        return true;
    }
    else if (compareIgnoreCase(trimmedCmd, "status"))
    {
        executeStatus();
        return true;
    }
    else
    {
        handleUnknownCommand(trimmedCmd);
        return false;
    }
}

void CommandParser::executeLedOn()
{
    ledPtr->turnOn();
    serialPtr->println("[OK] LED turned ON");
}

void CommandParser::executeLedOff()
{
    ledPtr->turnOff();
    serialPtr->println("[OK] LED turned OFF");
}

void CommandParser::executeHelp()
{
    serialPtr->println("");
    serialPtr->println("Available Commands:");
    serialPtr->println("------------------");
    serialPtr->println("  led on    - Turn LED ON");
    serialPtr->println("  led off   - Turn LED OFF");
    serialPtr->println("  status    - Show current LED status");
    serialPtr->println("  help      - Show this help message");
    serialPtr->println("");
}

void CommandParser::executeStatus()
{
    serialPtr->printf("[INFO] LED Status: %s\n",
                      ledPtr->getState() ? "ON" : "OFF");
}

void CommandParser::handleUnknownCommand(const char *command)
{
    serialPtr->printf("[ERROR] Unknown command: '%s'\n", command);
    serialPtr->println("[INFO] Type 'help' for available commands");
}
