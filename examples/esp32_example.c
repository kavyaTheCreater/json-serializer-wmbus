/*
 * Example usage in ESP-IDF
 */

#include "json_serializer.h"
#include "esp_log.h"

void app_main(void)
{
    gateway_data_t data;
    char buffer[2048];

    /* Populate data */
    /* serialize_to_json(&data, buffer, sizeof(buffer)); */
    /* ESP_LOGI("JSON", "%s", buffer); */
}
