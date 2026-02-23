//=============================================================================
// Keypad.cpp - 4x4 Matrix Keypad Module Implementation
// Reusable keypad scanning functionality using STDIO (scanf-style)
//=============================================================================

#include "Keypad.h"

// Standard 4x4 keypad layout
static const char DEFAULT_KEY_MAP[KEYPAD_ROWS][KEYPAD_COLS] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}};

Keypad::Keypad(const uint8_t rows[KEYPAD_ROWS], const uint8_t cols[KEYPAD_COLS])
    : lastKeyPressed(KEY_NONE), lastDebounceTime(0), keyIsPressed(false)
{
    for (uint8_t i = 0; i < KEYPAD_ROWS; i++)
    {
        rowPins[i] = rows[i];
    }
    for (uint8_t i = 0; i < KEYPAD_COLS; i++)
    {
        colPins[i] = cols[i];
    }

    // Copy default key map
    for (uint8_t r = 0; r < KEYPAD_ROWS; r++)
    {
        for (uint8_t c = 0; c < KEYPAD_COLS; c++)
        {
            keyMap[r][c] = DEFAULT_KEY_MAP[r][c];
        }
    }
}

void Keypad::begin()
{
    // Configure row pins as OUTPUT
    for (uint8_t i = 0; i < KEYPAD_ROWS; i++)
    {
        pinMode(rowPins[i], OUTPUT);
        digitalWrite(rowPins[i], HIGH);
    }

    // Configure column pins as INPUT with pull-up
    for (uint8_t i = 0; i < KEYPAD_COLS; i++)
    {
        pinMode(colPins[i], INPUT_PULLUP);
    }
}

char Keypad::scanMatrix()
{
    for (uint8_t row = 0; row < KEYPAD_ROWS; row++)
    {
        // Set current row LOW
        digitalWrite(rowPins[row], LOW);

        for (uint8_t col = 0; col < KEYPAD_COLS; col++)
        {
            // Check if column pin is LOW (key pressed)
            if (digitalRead(colPins[col]) == LOW)
            {
                // Restore row HIGH before returning
                digitalWrite(rowPins[row], HIGH);
                return keyMap[row][col];
            }
        }

        // Restore row HIGH
        digitalWrite(rowPins[row], HIGH);
    }

    return KEY_NONE;
}

char Keypad::getKey()
{
    char currentKey = scanMatrix();
    unsigned long currentTime = millis();

    if (currentKey != KEY_NONE)
    {
        if (!keyIsPressed &&
            (currentTime - lastDebounceTime) > DEBOUNCE_DELAY_MS)
        {
            lastDebounceTime = currentTime;
            keyIsPressed = true;
            lastKeyPressed = currentKey;
            return currentKey;
        }
    }
    else
    {
        keyIsPressed = false;
    }

    return KEY_NONE;
}

bool Keypad::isPressed()
{
    return scanMatrix() != KEY_NONE;
}

char Keypad::waitForKey()
{
    char key = KEY_NONE;
    while (key == KEY_NONE)
    {
        key = getKey();
    }
    return key;
}

char Keypad::getLastKey() const
{
    return lastKeyPressed;
}

//=============================================================================
// STDIO Integration — scanf() reads from keypad
//=============================================================================

Keypad *Keypad::stdioInstance = nullptr;
#if defined(__AVR__)
FILE Keypad::keypadStream;
#endif

void Keypad::registerAsStdin()
{
    stdioInstance = this;
#if defined(__AVR__)
    fdev_setup_stream(&keypadStream, NULL, keypadGetchar, _FDEV_SETUP_READ);
    stdin = &keypadStream;
#endif
}

#if defined(__AVR__)
int Keypad::keypadGetchar(FILE *stream)
{
    if (stdioInstance == nullptr)
        return _FDEV_EOF;

    // Block until a key is pressed (debounced)
    return (int)stdioInstance->waitForKey();
}
#endif
