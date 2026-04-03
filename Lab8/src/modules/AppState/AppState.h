//=============================================================================
// AppState.h - Mutex-protected shared state between FreeRTOS tasks
// Lab 8: Dual-Actuator Control state — servo angle + relay + alerts
//=============================================================================

#ifndef APP_STATE_H
#define APP_STATE_H

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

/** Alert flags (bit-field) */
typedef enum
{
    ALERT_NONE     = 0,
    ALERT_LIMIT_LO = 1,
    ALERT_LIMIT_HI = 2,
    ALERT_RAMPING  = 4
} AlertFlag_t;

/** Initialise the shared mutex. Call once before starting the scheduler. */
void appstate_init(void);

//=============================================================================
// Target angle — what the user commanded (joystick / serial)
//=============================================================================

void  appstate_setTarget(float angle);
float appstate_getTarget(void);

//=============================================================================
// Conditioned angle — after filter pipeline (saturate + median + EMA)
//=============================================================================

void  appstate_setConditioned(float angle);
float appstate_getConditioned(void);

//=============================================================================
// Actual angle — current servo position (after ramp)
//=============================================================================

void  appstate_setActual(float angle);
float appstate_getActual(void);

//=============================================================================
// Alert flags
//=============================================================================

void    appstate_setAlert(uint8_t flags);
uint8_t appstate_getAlert(void);

//=============================================================================
// Relay (binary actuator — powers the servo)
//=============================================================================

void appstate_setRelayCmd(bool on);
bool appstate_getRelayCmd(void);
void appstate_setRelayState(bool on);
bool appstate_getRelayState(void);

//=============================================================================
// Serial command buffer (single-slot)
//=============================================================================

void appstate_setSerialCmd(const char *cmd);
bool appstate_hasSerialCmd(void);
void appstate_getSerialCmd(char *buf, size_t len);

#endif // APP_STATE_H
