//=============================================================================
// Signals.cpp - Mutex-protected shared state implementation
//=============================================================================

#include "Signals.h"

static SemaphoreHandle_t xSignalMutex = NULL;

static volatile int   s_analogRaw    = 0;
static volatile float s_digitalTempC = 0.0f;
static volatile bool  s_digitalValid = false;
static ConditionedData     s_conditioned     = {0, 0, 0, 0.0f, 0};
static ConditionedTempData s_conditionedTemp = {0.0f, 0.0f, 0.0f, 0.0f, false};
static volatile bool   s_soundAlert  = false;
static volatile bool   s_tempAlert   = false;
static const char     *s_soundStr    = "OK     ";
static const char     *s_tempStr     = "OK     ";

//=============================================================================

void signals_init(void)
{
    xSignalMutex = xSemaphoreCreateMutex();
}

void sig_setAnalogRaw(int rawAdc)
{
    if (xSemaphoreTake(xSignalMutex, portMAX_DELAY) == pdTRUE)
    {
        s_analogRaw = rawAdc;
        xSemaphoreGive(xSignalMutex);
    }
}

void sig_getAnalogRaw(int *rawAdc)
{
    if (xSemaphoreTake(xSignalMutex, portMAX_DELAY) == pdTRUE)
    {
        *rawAdc = s_analogRaw;
        xSemaphoreGive(xSignalMutex);
    }
}

void sig_setDigitalTemp(float tempC, bool valid)
{
    if (xSemaphoreTake(xSignalMutex, portMAX_DELAY) == pdTRUE)
    {
        s_digitalTempC = tempC;
        s_digitalValid = valid;
        xSemaphoreGive(xSignalMutex);
    }
}

bool sig_getDigitalTemp(float *tempC)
{
    bool valid = false;
    if (xSemaphoreTake(xSignalMutex, portMAX_DELAY) == pdTRUE)
    {
        *tempC = s_digitalTempC;
        valid  = s_digitalValid;
        xSemaphoreGive(xSignalMutex);
    }
    return valid;
}

void sig_setConditioned(const ConditionedData &data)
{
    if (xSemaphoreTake(xSignalMutex, portMAX_DELAY) == pdTRUE)
    {
        s_conditioned = data;
        xSemaphoreGive(xSignalMutex);
    }
}

ConditionedData sig_getConditioned(void)
{
    ConditionedData out = {0, 0, 0, 0.0f, 0};
    if (xSemaphoreTake(xSignalMutex, portMAX_DELAY) == pdTRUE)
    {
        out = s_conditioned;
        xSemaphoreGive(xSignalMutex);
    }
    return out;
}

void sig_setAlerts(bool soundAlert, bool tempAlert,
                   const char *soundStr, const char *tempStr)
{
    if (xSemaphoreTake(xSignalMutex, portMAX_DELAY) == pdTRUE)
    {
        s_soundAlert = soundAlert;
        s_tempAlert  = tempAlert;
        s_soundStr   = soundStr;
        s_tempStr    = tempStr;
        xSemaphoreGive(xSignalMutex);
    }
}

void sig_setConditionedTemp(const ConditionedTempData &data)
{
    if (xSemaphoreTake(xSignalMutex, portMAX_DELAY) == pdTRUE)
    {
        s_conditionedTemp = data;
        xSemaphoreGive(xSignalMutex);
    }
}

ConditionedTempData sig_getConditionedTemp(void)
{
    ConditionedTempData out = {0.0f, 0.0f, 0.0f, 0.0f, false};
    if (xSemaphoreTake(xSignalMutex, portMAX_DELAY) == pdTRUE)
    {
        out = s_conditionedTemp;
        xSemaphoreGive(xSignalMutex);
    }
    return out;
}

AlertStatus sig_getAlerts(void)
{
    AlertStatus st = {false, false, "OK     ", "OK     "};
    if (xSemaphoreTake(xSignalMutex, portMAX_DELAY) == pdTRUE)
    {
        st.soundAlert = s_soundAlert;
        st.tempAlert  = s_tempAlert;
        st.soundStr   = s_soundStr;
        st.tempStr    = s_tempStr;
        xSemaphoreGive(xSignalMutex);
    }
    return st;
}
