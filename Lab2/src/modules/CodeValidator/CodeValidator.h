//=============================================================================
// CodeValidator.h - Code Validation Module Header
// Validates codes entered via keypad against stored valid codes
//=============================================================================

#ifndef CODE_VALIDATOR_H
#define CODE_VALIDATOR_H

#include <Arduino.h>

// Code length and storage limits
static const uint8_t MAX_CODE_LENGTH = 8;
static const uint8_t MAX_STORED_CODES = 5;

// Validation result enumeration
enum ValidationResult
{
    CODE_VALID,
    CODE_INVALID,
    CODE_INCOMPLETE
};

// Forward declarations
class Led;
class Lcd;

/**
 * @brief Code Validator Class
 *
 * Manages code entry, storage, and validation.
 * Provides feedback via LEDs and LCD display.
 */
class CodeValidator
{
private:
    char enteredCode[MAX_CODE_LENGTH + 1];                  // Currently entered code
    uint8_t enteredLength;                                  // Length of entered code
    char validCodes[MAX_STORED_CODES][MAX_CODE_LENGTH + 1]; // Valid code storage
    uint8_t validCodeCount;                                 // Number of stored valid codes
    uint8_t codeLength;                                     // Expected code length

    Led *greenLedPtr; // Pointer to green LED (valid code)
    Led *redLedPtr;   // Pointer to red LED (invalid code)
    Lcd *lcdPtr;      // Pointer to LCD display

public:
    /**
     * @brief Construct a new CodeValidator object
     *
     * @param greenLed Pointer to green LED controller
     * @param redLed Pointer to red LED controller
     * @param lcd Pointer to LCD display
     * @param expectedLength Expected code length (default: 4)
     */
    CodeValidator(Led *greenLed, Led *redLed, Lcd *lcd,
                  uint8_t expectedLength = 4);

    /**
     * @brief Add a valid code to the storage
     *
     * @param code Valid code string
     * @return true if code was added successfully
     * @return false if storage is full
     */
    bool addValidCode(const char *code);

    /**
     * @brief Process a key press from the keypad
     *
     * @param key The pressed key character
     * @return ValidationResult The result of the operation
     */
    ValidationResult processKey(char key);

    /**
     * @brief Validate the currently entered code
     *
     * @return true if code matches a stored valid code
     * @return false if code does not match
     */
    bool validateCode();

    /**
     * @brief Reset the entered code buffer
     */
    void resetEntry();

    /**
     * @brief Get the currently entered code
     *
     * @return const char* Pointer to entered code string
     */
    const char *getEnteredCode() const;

    /**
     * @brief Get the number of digits entered
     *
     * @return uint8_t Number of digits entered
     */
    uint8_t getEnteredLength() const;

    /**
     * @brief Get the expected code length
     *
     * @return uint8_t Expected code length
     */
    uint8_t getExpectedLength() const;

    /**
     * @brief Show valid code feedback (green LED + LCD message)
     */
    void showValidFeedback();

    /**
     * @brief Show invalid code feedback (red LED + LCD message)
     */
    void showInvalidFeedback();

    /**
     * @brief Update the LCD display with masked code entry
     */
    void updateDisplay();
};

#endif // CODE_VALIDATOR_H
