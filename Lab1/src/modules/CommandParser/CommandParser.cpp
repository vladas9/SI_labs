//=============================================================================
// CommandParser.cpp - Command Parser Module Implementation
// Reusable command parsing and execution functionality
//=============================================================================

#include "CommandParser.h"
#include "../Led/Led.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

CommandParser::CommandParser(Led *led)
    : ledPtr(led)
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
    printf("[OK] LED turned ON\n");
}

void CommandParser::executeLedOff()
{
    ledPtr->turnOff();
    printf("[OK] LED turned OFF\n");
}

void CommandParser::executeHelp()
{
    printf("\n");
    printf("Available Commands:\n");
    printf("------------------\n");
    printf("  led on    - Turn LED ON\n");
    printf("  led off   - Turn LED OFF\n");
    printf("  status    - Show current LED status\n");
    printf("  help      - Show this help message\n");
    printf("\n");
}

void CommandParser::executeStatus()
{
    printf("[INFO] LED Status: %s\n",
           ledPtr->getState() ? "ON" : "OFF");
}

void CommandParser::handleUnknownCommand(const char *command)
{
    printf("[ERROR] Unknown command: '%s'\n", command);
    printf("[INFO] Type 'help' for available commands\n");
}
