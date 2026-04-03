//=============================================================================
// AppState.cpp - Mutex-protected shared state Implementation
// Lab 7: ON-OFF Control state
//=============================================================================

#include "AppState.h"
#include <string.h>

static SemaphoreHandle_t xMutex       = NULL;

static CmdState_t gCommand    = CMD_OFF;
static CmdState_t gConditioned = CMD_OFF;
static bool        gRelayState = false;
static uint32_t    gToggleCount = 0;

static char  gSerialCmd[32] = {0};
static bool  gHasSerialCmd  = false;

void appstate_init(void)
{
    xMutex = xSemaphoreCreateMutex();
}

//=============================================================================

void appstate_setCommand(CmdState_t cmd)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    gCommand = cmd;
    xSemaphoreGive(xMutex);
}

CmdState_t appstate_getCommand(void)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    CmdState_t c = gCommand;
    xSemaphoreGive(xMutex);
    return c;
}

//=============================================================================

void appstate_setConditioned(CmdState_t cmd)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    gConditioned = cmd;
    xSemaphoreGive(xMutex);
}

CmdState_t appstate_getConditioned(void)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    CmdState_t c = gConditioned;
    xSemaphoreGive(xMutex);
    return c;
}

//=============================================================================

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

void appstate_incrementToggleCount(void)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    gToggleCount++;
    xSemaphoreGive(xMutex);
}

uint32_t appstate_getToggleCount(void)
{
    xSemaphoreTake(xMutex, portMAX_DELAY);
    uint32_t c = gToggleCount;
    xSemaphoreGive(xMutex);
    return c;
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
