#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "app.h"
#include "services/ecu_manager.h"


static ecu_state_t current_state = ECU_STATE_INIT;

static void app_state_machine(void)
{
    if (ecu_is_fault_active())
    {
        current_state = ECU_STATE_FAULT;
    }

    switch (current_state)
    {
        case ECU_STATE_INIT:
            printf("[STATE] INIT\n");
            current_state = ECU_STATE_NORMAL;
            break;

        case ECU_STATE_NORMAL:
            printf("[STATE] NORMAL\n");
            break;

        case ECU_STATE_FAULT:
            printf("[STATE] FAULT\n");
            break;

        default:
            current_state = ECU_STATE_FAULT;
            break;
    }
}


void app_task(void *pvParameter)
{
    static int counter = 0;
    while (1)
    {
        app_state_machine();
        vTaskDelay(pdMS_TO_TICKS(1000));
        counter++;
        if (counter == 5)
        {
            ecu_set_fault();
        }       
    }
}

void app_init(void)
{
    xTaskCreate(app_task, "app_task", 4096, NULL, 5, NULL);
}
