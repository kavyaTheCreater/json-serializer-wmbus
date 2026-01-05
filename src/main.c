#include <stdio.h>
#include <string.h>
#include "json_serializer.h"

int main(void)
{
    gateway_data_t data = {0};
    char buffer[4096];

    strcpy(data.gateway_id, "gateway_1234");
    strcpy(data.date, "1970-01-01");
    strcpy(data.device_type, "stromleser");
    data.interval_minutes = 15;
    data.total_readings = 1;
    data.device_count = 1;

    device_reading_t *r = &data.readings[0];
    strcpy(r->media, "water");
    strcpy(r->meter, "waterstarm");
    strcpy(r->device_id, "stromleser_50898527");
    strcpy(r->unit, "m3");
    r->data_count = 1;

    strcpy(r->data[0].timestamp, "1970-01-01 00:00");
    strcpy(r->data[0].meter_datetime, "1970-01-01 00:00");
    r->data[0].total_value = 107.752;
    strcpy(r->data[0].status, "OK");

    if (serialize_to_json(&data, buffer, sizeof(buffer)) == JSON_OK) {
        printf("%s\n", buffer);
    } else {
        printf("Serialization failed\n");
    }

    return 0;
}
