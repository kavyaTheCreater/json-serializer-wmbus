/*
 * Example usage in STM32CubeIDE
 */

#include "json_serializer.h"

void send_json_over_uart(void)
{
    gateway_data_t data;
    char buffer[2048];

    /* Populate data */
    /* serialize_to_json(&data, buffer, sizeof(buffer)); */
    /* HAL_UART_Transmit(&huart, (uint8_t*)buffer, strlen(buffer), HAL_MAX_DELAY); */
}
