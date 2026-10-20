#include "freertos/FreeRTOS.h"

const UBaseType_t LOW_TASK_PRIORITY = 1;
const UBaseType_t MEDIUM_TASK_PRIORITY = 2;
const UBaseType_t HIGH_TASK_PRIORITY = 3;
const UBaseType_t ULTRA_HIGH_TASK_PRIORITY = 4;

void sensorReader(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    const TickType_t xFrequency = pdMS_TO_TICKS(500);
    while (true)
    {
        printf("[Sensor] Data read...\r\n");
        if (xTaskNotifyWait(0, 0, NULL, 0) == pdTRUE)
        {
            xLastWakeTime = xTaskGetTickCount();
        }
        xTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}
void workerTask(void *pvParameters)
{
    printf("[Worker] Processing event...\r\n");
    vTaskDelete(NULL);
}

void eventTrigger(void *pvParameters)
{
    const TickType_t taskFrequency = pdMS_TO_TICKS(3000);
    while (true)
    {
        xTaskCreate(workerTask, "Worker Task", 4096, NULL, HIGH_TASK_PRIORITY, NULL);
        vTaskDelay(taskFrequency);
    }
}

void maintenanceMode(void *pvParameters)
{
    const TickType_t taskFrequency = pdMS_TO_TICKS(10000);
    const TickType_t maintenanceModeDuration = pdMS_TO_TICKS(2000);
    TaskHandle_t *sensorReaderTaskHandle = static_cast<TaskHandle_t *>(pvParameters);
    while (true)
    {
        vTaskDelay(taskFrequency);
        vTaskSuspend(*sensorReaderTaskHandle);
        printf("[Maintenance] System paused for 2 seconds.\r\n");
        vTaskDelay(maintenanceModeDuration);
        xTaskNotify(*sensorReaderTaskHandle, 0, eNoAction);
        vTaskResume(*sensorReaderTaskHandle);
        
    }
}
extern "C" void app_main(void)
{
    static TaskHandle_t sensorReaderTaskHandle;
    xTaskCreate(sensorReader, "Sensor Reades", 4096, NULL, MEDIUM_TASK_PRIORITY, &sensorReaderTaskHandle);
    xTaskCreate(eventTrigger, "Event Trigger", 4096, NULL, LOW_TASK_PRIORITY, NULL);
    xTaskCreate(maintenanceMode, "Maintenance Mode", 4096, &sensorReaderTaskHandle, ULTRA_HIGH_TASK_PRIORITY, NULL);
}
