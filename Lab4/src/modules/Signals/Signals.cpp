// Signals.cpp – Mutex-protected shared variables implementation

#include "Signals.h"

// Mutex handle for protecting all shared state
static SemaphoreHandle_t xSignalMutex = NULL;

// --- Internal shared state (never accessed directly by tasks) ------------

static volatile bool s_newPressAvailable = false;
static volatile unsigned long s_pressDuration = 0;
static volatile bool s_isShortPress = false;

static volatile unsigned long s_totalPresses = 0;
static volatile unsigned long s_shortPresses = 0;
static volatile unsigned long s_longPresses = 0;
static volatile unsigned long s_totalShortDuration = 0;
static volatile unsigned long s_totalLongDuration = 0;

// -------------------------------------------------------------------------
void signals_init(void)
{
    xSignalMutex = xSemaphoreCreateMutex();
}

// --- Task 1 provider: publish a new press event --------------------------

void sig_setNewPress(unsigned long duration, bool isShort)
{
    if (xSemaphoreTake(xSignalMutex, portMAX_DELAY) == pdTRUE)
    {
        s_pressDuration = duration;
        s_isShortPress = isShort;
        s_newPressAvailable = true;
        xSemaphoreGive(xSignalMutex);
    }
}

// --- Task 2 consumer: read & clear press event ---------------------------

bool sig_getNewPress(unsigned long *duration, bool *isShort)
{
    bool available = false;
    if (xSemaphoreTake(xSignalMutex, portMAX_DELAY) == pdTRUE)
    {
        if (s_newPressAvailable)
        {
            *duration = s_pressDuration;
            *isShort = s_isShortPress;
            s_newPressAvailable = false;
            available = true;
        }
        xSemaphoreGive(xSignalMutex);
    }
    return available;
}

// --- Task 2 provider: accumulate statistics ------------------------------

void sig_addShortPress(unsigned long duration)
{
    if (xSemaphoreTake(xSignalMutex, portMAX_DELAY) == pdTRUE)
    {
        s_totalPresses++;
        s_shortPresses++;
        s_totalShortDuration += duration;
        xSemaphoreGive(xSignalMutex);
    }
}

void sig_addLongPress(unsigned long duration)
{
    if (xSemaphoreTake(xSignalMutex, portMAX_DELAY) == pdTRUE)
    {
        s_totalPresses++;
        s_longPresses++;
        s_totalLongDuration += duration;
        xSemaphoreGive(xSignalMutex);
    }
}

// --- Task 3 consumer: snapshot & reset -----------------------------------

PressStats sig_getStats(void)
{
    PressStats st = {0, 0, 0, 0, 0};
    if (xSemaphoreTake(xSignalMutex, portMAX_DELAY) == pdTRUE)
    {
        st.totalPresses = s_totalPresses;
        st.shortPresses = s_shortPresses;
        st.longPresses = s_longPresses;
        st.totalShortDuration = s_totalShortDuration;
        st.totalLongDuration = s_totalLongDuration;
        xSemaphoreGive(xSignalMutex);
    }
    return st;
}

void sig_resetStats(void)
{
    if (xSemaphoreTake(xSignalMutex, portMAX_DELAY) == pdTRUE)
    {
        s_totalPresses = 0;
        s_shortPresses = 0;
        s_longPresses = 0;
        s_totalShortDuration = 0;
        s_totalLongDuration = 0;
        xSemaphoreGive(xSignalMutex);
    }
}
