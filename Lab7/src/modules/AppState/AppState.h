//=============================================================================
// AppState.h - Mutex-protected shared state between FreeRTOS tasks
// Lab 7: ON-OFF Control state — command, conditioned, relay, toggle count
//=============================================================================

#ifndef APP_STATE_H
#define APP_STATE_H

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

/** Discrete command / relay state */
typedef enum
{
    CMD_OFF = 0,
    CMD_ON  = 1
} CmdState_t;

/** Initialise the shared mutex. Call once before starting the scheduler. */
void appstate_init(void);

//=============================================================================
// Command state — what the user requested (joystick / serial)
//=============================================================================

void       appstate_setCommand(CmdState_t cmd);
CmdState_t appstate_getCommand(void);

//=============================================================================
// Conditioned state — after debounce + validation
//=============================================================================

void       appstate_setConditioned(CmdState_t cmd);
CmdState_t appstate_getConditioned(void);

//=============================================================================
// Relay (actual actuator state)
//=============================================================================

void appstate_setRelayState(bool on);
bool appstate_getRelayState(void);

//=============================================================================
// Toggle counter
//=============================================================================

void     appstate_incrementToggleCount(void);
uint32_t appstate_getToggleCount(void);

//=============================================================================
// Serial command buffer (single-slot, one command at a time)
//=============================================================================

void appstate_setSerialCmd(const char *cmd);
bool appstate_hasSerialCmd(void);
void appstate_getSerialCmd(char *buf, size_t len);

#endif // APP_STATE_H
