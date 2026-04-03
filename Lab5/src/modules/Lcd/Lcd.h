//=============================================================================
// Lcd.h - LCD Display Module Header
// Reusable LCD 16x2 / 20x4 display via I2C (PCF8574 backpack)
//=============================================================================

#ifndef LCD_H
#define LCD_H

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <stdio.h>

// LCD dimensions
static const uint8_t LCD_COLS_16X2 = 16;
static const uint8_t LCD_ROWS_16X2 = 2;
static const uint8_t LCD_COLS_20X4 = 20;
static const uint8_t LCD_ROWS_20X4 = 4;

// Default I2C address for PCF8574 LCD backpack
static const uint8_t LCD_DEFAULT_I2C_ADDR = 0x27;

/**
 * @brief LCD Display Class (I2C)
 *
 * Provides abstraction for LCD display operations using I2C backpack
 * (PCF8574-based). Only requires SDA/SCL pins (no extra GPIOs).
 * Integrates with STDIO for printf-style output.
 * Supports 16x2 and 20x4 LCD displays.
 */
class Lcd
{
private:
    LiquidCrystal_I2C lcd; // LiquidCrystal_I2C instance
    uint8_t columns;       // Number of columns
    uint8_t rows;          // Number of rows
    bool isInitialized;    // Initialization flag
    uint8_t cursorCol;     // Current cursor column (for STDIO tracking)
    uint8_t cursorRow;     // Current cursor row (for STDIO tracking)

    static Lcd *stdioInstance; // Singleton pointer for STDIO callback

public:
    /**
     * @brief Construct a new Lcd object (I2C mode)
     *
     * @param i2cAddr I2C address of the LCD backpack (default: 0x27)
     * @param cols Number of columns (default: 16)
     * @param rowCount Number of rows (default: 2)
     */
    Lcd(uint8_t i2cAddr = LCD_DEFAULT_I2C_ADDR,
        uint8_t cols = LCD_COLS_16X2,
        uint8_t rowCount = LCD_ROWS_16X2);

    /**
     * @brief Initialize the LCD display
     * Must be called in setup()
     */
    void begin();

    /**
     * @brief Clear the entire display
     */
    void clear();

    /**
     * @brief Set cursor position
     *
     * @param col Column (0-based)
     * @param row Row (0-based)
     */
    void setCursor(uint8_t col, uint8_t row);

    /**
     * @brief Print a string at current cursor position
     *
     * @param text Text to display
     */
    void printText(const char *text);

    /**
     * @brief Print a string at a specific position
     *
     * @param col Column (0-based)
     * @param row Row (0-based)
     * @param text Text to display
     */
    void printAt(uint8_t col, uint8_t row, const char *text);

    /**
     * @brief Clear a specific row
     *
     * @param row Row to clear (0-based)
     */
    void clearRow(uint8_t row);

    /**
     * @brief Print a centered text on a specific row
     *
     * @param row Row (0-based)
     * @param text Text to center and display
     */
    void printCentered(uint8_t row, const char *text);

    /**
     * @brief Display a welcome/splash screen
     *
     * @param line1 First line text
     * @param line2 Second line text
     */
    void showSplash(const char *line1, const char *line2);

    /**
     * @brief Get number of columns
     *
     * @return uint8_t Number of columns
     */
    uint8_t getColumns() const;

    /**
     * @brief Get number of rows
     *
     * @return uint8_t Number of rows
     */
    uint8_t getRows() const;

    /**
     * @brief Write a single character (for STDIO integration)
     *
     * @param c Character to write
     */
    void writeChar(char c);

    /**
     * @brief Turn on the LCD backlight
     */
    void backlightOn();

    /**
     * @brief Turn off the LCD backlight
     */
    void backlightOff();

    //=========================================================================
    // STDIO Integration — printf() outputs to LCD
    //=========================================================================

    /**
     * @brief Register this LCD instance as the STDIO stdout target
     * After calling this, printf() will write to this LCD.
     */
    void registerAsStdout();

#if defined(__AVR__)
    /**
     * @brief AVR STDIO putchar callback for printf() -> LCD
     * Handles cursor tracking, newline, carriage return, form feed.
     *
     * @param c Character to write
     * @param stream FILE stream pointer (unused)
     * @return int 0 on success
     */
    static int lcdPutchar(char c, FILE *stream);

    static FILE lcdStream; // AVR FILE stream for stdout
#endif
};

#endif // LCD_H
