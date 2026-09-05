#include "freertos/FreeRTOS.h"
#include <esp_random.h>
#include <esp_log.h>

static const char *TAG = "SENSOR APP";

const UBaseType_t MEDIUM_TASK_PRIORITY = 2;
const TickType_t FIRST_SENSOR_READER_TASK_FREQUENCY = pdMS_TO_TICKS(1000);
const TickType_t SECOND_SENSOR_READER_TASK_FREQUENCY = pdMS_TO_TICKS(300);
QueueHandle_t sensorsDataQueue;

void firstSensorReader(void *pvParameters)
{
    uint32_t sensorValue;
    while (true)
    {
        sensorValue = esp_random();
        ESP_LOGI(TAG, "[Sensor 1] Data read %d", sensorValue);
        xQueueSend(sensorsDataQueue, &sensorValue, SECOND_SENSOR_READER_TASK_FREQUENCY);
        vTaskDelay(FIRST_SENSOR_READER_TASK_FREQUENCY);
    }
}
void secondSensorReader(void *pvParameters)
{
    uint32_t sensorValue;
    while (true)
    {
        sensorValue = esp_random();
        xQueueSend(sensorsDataQueue, &sensorValue, SECOND_SENSOR_READER_TASK_FREQUENCY);
        ESP_LOGI(TAG, "[Sensor 2] Data read %d", sensorValue);
        vTaskDelay(SECOND_SENSOR_READER_TASK_FREQUENCY);
    }
}

void sensorConsumer(void *pvParameters)
{
    uint32_t result;
    while (true)
    {
        xQueueReceive(sensorsDataQueue, &result, portMAX_DELAY);
        ESP_LOGI(TAG, "[Receiver] Sensor value: %d", result);
    }
}

extern "C" void app_main(void)
{
    sensorsDataQueue = xQueueCreate(100, sizeof(uint32_t));
    if (sensorsDataQueue == NULL)
    {
        ESP_LOGE(TAG, "Could not create queue, aborting");
    }
    xTaskCreate(firstSensorReader, "First Sensor Reader", 4096, NULL, MEDIUM_TASK_PRIORITY, NULL);
    xTaskCreate(secondSensorReader, "Second Sensor Reader", 4096, NULL, MEDIUM_TASK_PRIORITY, NULL);
    xTaskCreate(sensorConsumer, "Sensor Consumer", 4096, NULL, MEDIUM_TASK_PRIORITY, NULL);
}
