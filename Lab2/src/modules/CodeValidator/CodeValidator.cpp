//=============================================================================
// CodeValidator.cpp - Code Validation Module Implementation
// Validates codes entered via keypad against stored valid codes
//=============================================================================

#include "CodeValidator.h"
#include "../Led/Led.h"
#include "../Lcd/Lcd.h"
#include "../Keypad/Keypad.h"
#include "../Serial/SerialComm.h"
#include <stdio.h>
#include <string.h>

// Feedback timing constants (milliseconds)
static const uint16_t FEEDBACK_DISPLAY_MS = 2000;
static const uint16_t LED_BLINK_DELAY_MS = 150;
static const uint8_t LED_BLINK_COUNT = 3;

CodeValidator::CodeValidator(Led *greenLed, Led *redLed, Lcd *lcd,
                             uint8_t expectedLength)
    : enteredLength(0), validCodeCount(0), codeLength(expectedLength),
      greenLedPtr(greenLed), redLedPtr(redLed), lcdPtr(lcd)
{
    enteredCode[0] = '\0';
    // Initialize valid codes array
    for (uint8_t i = 0; i < MAX_STORED_CODES; i++)
    {
        validCodes[i][0] = '\0';
    }
}

bool CodeValidator::addValidCode(const char *code)
{
    if (validCodeCount >= MAX_STORED_CODES)
    {
        return false;
    }

    strncpy(validCodes[validCodeCount], code, MAX_CODE_LENGTH);
    validCodes[validCodeCount][MAX_CODE_LENGTH] = '\0';
    validCodeCount++;

    SerialComm::log("[INFO] Valid code added, total: ", validCodeCount);
    return true;
}

ValidationResult CodeValidator::processKey(char key)
{
    // '#' key confirms/submits the code
    if (key == KEY_HASH)
    {
        if (enteredLength == codeLength)
        {
            bool isValid = validateCode();
            if (isValid)
            {
                SerialComm::log("[OK] Code is VALID: ", enteredCode);
                showValidFeedback();   // resets entry + shows ____
                return CODE_VALID;
            }
            else
            {
                SerialComm::log("[FAIL] Code is INVALID: ", enteredCode);
                showInvalidFeedback(); // resets entry + shows ____
                return CODE_INVALID;
            }
        }
        else
        {
            // Code not complete yet
            SerialComm::log("[WARN] Code incomplete");
            return CODE_INCOMPLETE;
        }
    }

    // '*' key clears the current entry
    if (key == KEY_STAR)
    {
        resetEntry();
        updateDisplay();
        SerialComm::log("[INFO] Entry cleared");
        return CODE_INCOMPLETE;
    }

    // Ignore letter keys (A, B, C, D)
    if (key >= 'A' && key <= 'D')
    {
        return CODE_INCOMPLETE;
    }

    // Add digit to entered code
    if (enteredLength < codeLength)
    {
        enteredCode[enteredLength] = key;
        enteredLength++;
        enteredCode[enteredLength] = '\0';

        char keyMsg[] = "[KEY] 'X' pressed";
        keyMsg[6] = key;
        SerialComm::log(keyMsg);
        updateDisplay();

        // Auto-validate when all digits have been entered
        if (enteredLength == codeLength)
        {
            delay(300); // Brief pause so user sees the last digit
            bool isValid = validateCode();
            if (isValid)
            {
                SerialComm::log("[OK] Code is VALID: ", enteredCode);
                showValidFeedback();   // resets entry + shows ____
                return CODE_VALID;
            }
            else
            {
                SerialComm::log("[FAIL] Code is INVALID: ", enteredCode);
                showInvalidFeedback(); // resets entry + shows ____
                return CODE_INVALID;
            }
        }
    }

    return CODE_INCOMPLETE;
}

bool CodeValidator::validateCode()
{
    for (uint8_t i = 0; i < validCodeCount; i++)
    {
        if (strcmp(enteredCode, validCodes[i]) == 0)
        {
            return true;
        }
    }
    return false;
}

void CodeValidator::resetEntry()
{
    enteredLength = 0;
    enteredCode[0] = '\0';
}

const char *CodeValidator::getEnteredCode() const
{
    return enteredCode;
}

uint8_t CodeValidator::getEnteredLength() const
{
    return enteredLength;
}

uint8_t CodeValidator::getExpectedLength() const
{
    return codeLength;
}

void CodeValidator::showValidFeedback()
{
    // Turn off red LED, activate green LED
    redLedPtr->turnOff();
    greenLedPtr->turnOn();

    // Display success message on LCD using printf (stdout -> LCD)
    printf("\fACCESS GRANTED");
    printf("\n Code Correct!");

    SerialComm::log("[LCD] ACCESS GRANTED");

    // Keep feedback visible
    delay(FEEDBACK_DISPLAY_MS);

    // Turn off green LED
    greenLedPtr->turnOff();

    // Reset entry and restore prompt display (shows ____)
    resetEntry();
    updateDisplay();
}

void CodeValidator::showInvalidFeedback()
{
    // Turn off green LED, blink red LED
    greenLedPtr->turnOff();

    // Display error message on LCD using printf (stdout -> LCD)
    printf("\fACCESS DENIED");
    printf("\n Invalid Code!");

    SerialComm::log("[LCD] ACCESS DENIED");

    // Blink red LED for feedback
    redLedPtr->blink(LED_BLINK_COUNT, LED_BLINK_DELAY_MS);
    redLedPtr->turnOn();

    // Keep feedback visible
    delay(FEEDBACK_DISPLAY_MS);

    // Turn off red LED
    redLedPtr->turnOff();

    // Reset entry and restore prompt display (shows ____)
    resetEntry();
    updateDisplay();
}

void CodeValidator::updateDisplay()
{
    // Use printf to write to LCD (stdout -> LCD)
    // \f clears LCD, then print prompt and masked code
    printf("\fEnter Code:");

    // Build masked code display: asterisks for entered, underscores for remaining
    char displayBuffer[MAX_CODE_LENGTH + 1];
    uint8_t i;
    for (i = 0; i < enteredLength; i++)
    {
        displayBuffer[i] = '*';
    }
    // Fill remaining with underscores
    for (; i < codeLength; i++)
    {
        displayBuffer[i] = '_';
    }
    displayBuffer[codeLength] = '\0';

    printf("\n      %s", displayBuffer);
}
