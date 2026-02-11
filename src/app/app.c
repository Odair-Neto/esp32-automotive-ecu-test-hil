#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "app.h"

void app_task(void *pvParameter)
{
    while (1)
    {
        printf("Application layer running...\n");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void app_init(void)
{
    xTaskCreate(app_task, "app_task", 4096, NULL, 5, NULL);
}
