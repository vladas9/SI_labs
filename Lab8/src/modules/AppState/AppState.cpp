//=============================================================================
// AppState.cpp - Mutex-protected shared state Implementation
// Lab 8: Dual-Actuator Control state
//=============================================================================

#include "AppState.h"
#include <string.h>

static SemaphoreHandle_t xMutex = NULL;

static float   gTarget      = 90.0f;
static float   gConditioned = 90.0f;
static float   gActual      = 90.0f;
static uint8_t gAlert       = ALERT_NONE;

static bool gRelayCmd   = false;
static bool gRelayState = false;

static char gSerialCmd[32] = {0};
static bool gHasSerialCmd  = false;

void appstate_init(void)
{
    xMutex = xSemaphoreCreateMutex();
}

//=============================================================================

void appstate_setTarget(float angle)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    gTarget = angle;
    xSemaphoreGive(xMutex);
}

float appstate_getTarget(void)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    float v = gTarget;
    xSemaphoreGive(xMutex);
    return v;
}

//=============================================================================

void appstate_setConditioned(float angle)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    gConditioned = angle;
    xSemaphoreGive(xMutex);
}

float appstate_getConditioned(void)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    float v = gConditioned;
    xSemaphoreGive(xMutex);
    return v;
}

//=============================================================================

void appstate_setActual(float angle)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    gActual = angle;
    xSemaphoreGive(xMutex);
}

float appstate_getActual(void)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    float v = gActual;
    xSemaphoreGive(xMutex);
    return v;
}

//=============================================================================

void appstate_setAlert(uint8_t flags)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    gAlert = flags;
    xSemaphoreGive(xMutex);
}

uint8_t appstate_getAlert(void)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    uint8_t a = gAlert;
    xSemaphoreGive(xMutex);
    return a;
}

//=============================================================================

void appstate_setRelayCmd(bool on)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    gRelayCmd = on;
    xSemaphoreGive(xMutex);
}

bool appstate_getRelayCmd(void)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    bool r = gRelayCmd;
    xSemaphoreGive(xMutex);
    return r;
}

void appstate_setRelayState(bool on)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    gRelayState = on;
    xSemaphoreGive(xMutex);
}

bool appstate_getRelayState(void)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    bool r = gRelayState;
    xSemaphoreGive(xMutex);
    return r;
}

//=============================================================================

void appstate_setSerialCmd(const char *cmd)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    strncpy(gSerialCmd, cmd, sizeof(gSerialCmd) - 1);
    gSerialCmd[sizeof(gSerialCmd) - 1] = '\0';
    gHasSerialCmd = true;
    xSemaphoreGive(xMutex);
}

bool appstate_hasSerialCmd(void)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    bool h = gHasSerialCmd;
    xSemaphoreGive(xMutex);
    return h;
}

void appstate_getSerialCmd(char *buf, size_t len)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    strncpy(buf, gSerialCmd, len - 1);
    buf[len - 1] = '\0';
    gHasSerialCmd = false;
    xSemaphoreGive(xMutex);
}
