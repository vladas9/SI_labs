//=============================================================================
// Lcd.cpp - LCD Display Module Implementation
// Reusable LCD 16x2 / 20x4 display via I2C (PCF8574 backpack)
//=============================================================================

#include "Lcd.h"
#include <string.h>

// Static member initialization
Lcd *Lcd::stdioInstance = nullptr;
#if defined(__AVR__)
FILE Lcd::lcdStream;
#endif

Lcd::Lcd(uint8_t i2cAddr, uint8_t cols, uint8_t rowCount)
    : lcd(i2cAddr, cols, rowCount),
      columns(cols), rows(rowCount), isInitialized(false),
      cursorCol(0), cursorRow(0)
{
}

void Lcd::begin()
{
    delay(50); // Wait for LCD power stabilization
    lcd.init();
    delay(100); // Wait for HD44780 boot sequence
    lcd.backlight();
    isInitialized = true;
    cursorCol = 0;
    cursorRow = 0;
    lcd.clear();
    delay(5); // Wait for clear command to finish
    lcd.setCursor(0, 0);
}

void Lcd::clear()
{
    if (!isInitialized)
        return;
    lcd.clear();
}

void Lcd::setCursor(uint8_t col, uint8_t row)
{
    if (!isInitialized)
        return;
    if (col >= columns)
        col = columns - 1;
    if (row >= rows)
        row = rows - 1;
    lcd.setCursor(col, row);
}

void Lcd::printText(const char *text)
{
    if (!isInitialized)
        return;
    lcd.print(text);
}

void Lcd::printAt(uint8_t col, uint8_t row, const char *text)
{
    setCursor(col, row);
    lcd.print(text);
}

void Lcd::clearRow(uint8_t row)
{
    if (!isInitialized)
        return;
    setCursor(0, row);
    for (uint8_t i = 0; i < columns; i++)
    {
        lcd.write(' ');
    }
    setCursor(0, row);
}

void Lcd::printCentered(uint8_t row, const char *text)
{
    if (!isInitialized)
        return;
    clearRow(row);
    uint8_t textLen = strlen(text);
    uint8_t startCol = 0;
    if (textLen < columns)
    {
        startCol = (columns - textLen) / 2;
    }
    printAt(startCol, row, text);
}

void Lcd::showSplash(const char *line1, const char *line2)
{
    clear();
    printCentered(0, line1);
    printCentered(1, line2);
}

uint8_t Lcd::getColumns() const
{
    return columns;
}

uint8_t Lcd::getRows() const
{
    return rows;
}

void Lcd::writeChar(char c)
{
    if (!isInitialized)
        return;
    lcd.write(c);
}

void Lcd::backlightOn()
{
    if (!isInitialized)
        return;
    lcd.backlight();
}

void Lcd::backlightOff()
{
    if (!isInitialized)
        return;
    lcd.noBacklight();
}

//=============================================================================
// STDIO Integration — printf() outputs to LCD
//=============================================================================

void Lcd::registerAsStdout()
{
    stdioInstance = this;
#if defined(__AVR__)
    fdev_setup_stream(&lcdStream, lcdPutchar, NULL, _FDEV_SETUP_WRITE);
    stdout = &lcdStream;
#endif
}

#if defined(__AVR__)
int Lcd::lcdPutchar(char c, FILE *stream)
{
    if (stdioInstance == nullptr || !stdioInstance->isInitialized)
        return 0;

    Lcd *self = stdioInstance;

    if (c == '\f')
    {
        // Form feed: clear LCD and reset cursor
        self->lcd.clear();
        delay(3); // Wait for HD44780 clear command
        self->cursorCol = 0;
        self->cursorRow = 0;
        self->lcd.setCursor(0, 0);
        return 0;
    }

    if (c == '\n')
    {
        // Newline: move to next row, column 0
        self->cursorCol = 0;
        self->cursorRow++;
        if (self->cursorRow >= self->rows)
        {
            self->cursorRow = 0; // Wrap to top
        }
        self->lcd.setCursor(0, self->cursorRow);
        // Clear the new row
        for (uint8_t i = 0; i < self->columns; i++)
        {
            self->lcd.write(' ');
        }
        self->lcd.setCursor(0, self->cursorRow);
        return 0;
    }

    if (c == '\r')
    {
        // Carriage return: move to column 0 of current row
        self->cursorCol = 0;
        self->lcd.setCursor(0, self->cursorRow);
        return 0;
    }

    // Regular character: write to LCD
    self->lcd.write(c);
    self->cursorCol++;

    // Handle column overflow: wrap to next row
    if (self->cursorCol >= self->columns)
    {
        self->cursorCol = 0;
        self->cursorRow++;
        if (self->cursorRow >= self->rows)
        {
            self->cursorRow = 0;
        }
        self->lcd.setCursor(0, self->cursorRow);
    }

    return 0;
}
#endif
