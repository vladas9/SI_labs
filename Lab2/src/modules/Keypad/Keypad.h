//=============================================================================
// Keypad.h - 4x4 Matrix Keypad Module Header
// STDIO integration: scanf() reads from keypad via stdin
//=============================================================================

#ifndef KEYPAD_MODULE_H
#define KEYPAD_MODULE_H

#include <Arduino.h>
#include <stdio.h>

// Keypad dimensions
static const uint8_t KEYPAD_ROWS = 4;
static const uint8_t KEYPAD_COLS = 4;

// Special key constants
static const char KEY_NONE = '\0';
static const char KEY_HASH = '#';
static const char KEY_STAR = '*';

// Debounce delay in milliseconds
static const uint8_t DEBOUNCE_DELAY_MS = 50;

/**
 * @brief 4x4 Matrix Keypad Class
 *
 * Provides abstraction for scanning a 4x4 matrix keypad.
 * Supports debouncing and key press/release detection.
 * Designed for reuse across different projects.
 */
class Keypad
{
private:
    uint8_t rowPins[KEYPAD_ROWS];          // Row pin numbers
    uint8_t colPins[KEYPAD_COLS];          // Column pin numbers
    char keyMap[KEYPAD_ROWS][KEYPAD_COLS]; // Key mapping matrix
    char lastKeyPressed;                   // Last key detected
    unsigned long lastDebounceTime;        // Timestamp for debounce
    bool keyIsPressed;                     // Current key state

    /**
     * @brief Scan the keypad matrix for a pressed key
     *
     * @return char Key character or KEY_NONE if no key pressed
     */
    char scanMatrix();

public:
    /**
     * @brief Construct a new Keypad object
     *
     * @param rows Array of row pin numbers (size KEYPAD_ROWS)
     * @param cols Array of column pin numbers (size KEYPAD_COLS)
     */
    Keypad(const uint8_t rows[KEYPAD_ROWS], const uint8_t cols[KEYPAD_COLS]);

    /**
     * @brief Initialize keypad pins
     * Must be called in setup()
     */
    void begin();

    /**
     * @brief Get the currently pressed key (with debounce)
     *
     * @return char Key character or KEY_NONE if no key pressed
     */
    char getKey();

    /**
     * @brief Check if any key is currently pressed
     *
     * @return true if a key is pressed, false otherwise
     */
    bool isPressed();

    /**
     * @brief Wait for a key press (blocking)
     *
     * @return char The pressed key character
     */
    char waitForKey();

    /**
     * @brief Get the last key that was pressed
     *
     * @return char Last key character
     */
    char getLastKey() const;

    //=========================================================================
    // STDIO Integration — scanf() reads from keypad
    //=========================================================================

    /**
     * @brief Register this Keypad instance as the STDIO stdin source
     * After calling this, scanf() / getchar() will read from keypad.
     */
    void registerAsStdin();

private:
    static Keypad *stdioInstance; // Singleton pointer for STDIO callback

#if defined(__AVR__)
public:
    /**
     * @brief AVR STDIO getchar callback for scanf() -> Keypad
     * Blocks until a key is pressed (waitForKey).
     *
     * @param stream FILE stream pointer (unused)
     * @return int Key character code
     */
    static int keypadGetchar(FILE *stream);

    static FILE keypadStream; // AVR FILE stream for stdin
#endif
};

#endif // KEYPAD_MODULE_H
