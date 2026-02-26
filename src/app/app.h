#ifndef APP_H
#define APP_H

typedef enum
{
    ECU_STATE_INIT = 0,
    ECU_STATE_NORMAL,
    ECU_STATE_FAULT
} ecu_state_t;

void app_init(void);

#endif
