#include "json_serializer.h"
#include <stdio.h>
#include <string.h>

/* ================= Internal Helpers ================= */

#define CHECK_PTR(p) \
    do { if ((p) == NULL) return JSON_ERR_NULL_POINTER; } while (0)

#define CHECK_SPACE(n) \
    do { if ((n) >= remaining) return JSON_ERR_BUFFER_TOO_SMALL; } while (0)

/* Append raw string */
#define APPEND_STR(s)                          \
    do {                                      \
        size_t len = strlen(s);               \
        CHECK_SPACE(len);                     \
        memcpy(ptr, (s), len);                \
        ptr += len;                           \
        remaining -= len;                     \
    } while (0)

/* Append formatted string */
#define APPEND_FMT(...)                                            \
    do {                                                           \
        int written = snprintf(ptr, remaining, __VA_ARGS__);      \
        if (written < 0 || (size_t)written >= remaining)          \
            return JSON_ERR_BUFFER_TOO_SMALL;                      \
        ptr += written;                                            \
        remaining -= written;                                      \
    } while (0)

/* ================= Public API ================= */

json_error_t serialize_to_json(const gateway_data_t *data,
                               char *output_buffer,
                               size_t buffer_size)
{
    CHECK_PTR(data);
    CHECK_PTR(output_buffer);

    char *ptr = output_buffer;
    size_t remaining = buffer_size;

    /* Basic input validation */
    if (data->device_count > MAX_READINGS)
        return JSON_ERR_INVALID_INPUT;

    APPEND_STR("[\n");
    APPEND_STR("  {\n");

    APPEND_FMT("    \"gatewayId\": \"%s\",\n", data->gateway_id);
    APPEND_FMT("    \"date\": \"%s\",\n", data->date);
    APPEND_FMT("    \"deviceType\": \"%s\",\n", data->device_type);
    APPEND_FMT("    \"interval_minutes\": %u,\n", data->interval_minutes);
    APPEND_FMT("    \"total_readings\": %u,\n", data->total_readings);

    APPEND_STR("    \"values\": {\n");
    APPEND_FMT("      \"device_count\": %u,\n", data->device_count);
    APPEND_STR("      \"readings\": [\n");

    /* Loop through devices */
    for (uint8_t i = 0; i < data->device_count; i++) {
        const device_reading_t *dev = &data->readings[i];

        if (dev->data_count > MAX_DATA_POINTS)
            return JSON_ERR_INVALID_INPUT;

        APPEND_STR("        {\n");
        APPEND_FMT("          \"media\": \"%s\",\n", dev->media);
        APPEND_FMT("          \"meter\": \"%s\",\n", dev->meter);
        APPEND_FMT("          \"deviceId\": \"%s\",\n", dev->device_id);
        APPEND_FMT("          \"unit\": \"%s\",\n", dev->unit);

        APPEND_STR("          \"data\": [\n");

        /* Loop through data points */
        for (uint8_t j = 0; j < dev->data_count; j++) {
            const data_point_t *dp = &dev->data[j];

            APPEND_STR("            {\n");
            APPEND_FMT("              \"timestamp\": \"%s\",\n", dp->timestamp);
            APPEND_FMT("              \"meter_datetime\": \"%s\",\n", dp->meter_datetime);
            APPEND_FMT("              \"total_m3\": %.3f,\n", dp->total_value);
            APPEND_FMT("              \"status\": \"%s\"\n", dp->status);

            if (j < dev->data_count - 1)
                APPEND_STR("            },\n");
            else
                APPEND_STR("            }\n");
        }

        APPEND_STR("          ]\n");

        if (i < data->device_count - 1)
            APPEND_STR("        },\n");
        else
            APPEND_STR("        }\n");
    }

    APPEND_STR("      ]\n");
    APPEND_STR("    }\n");
    APPEND_STR("  }\n");
    APPEND_STR("]\n");

    /* Null-terminate */
    if (remaining == 0)
        return JSON_ERR_BUFFER_TOO_SMALL;

    *ptr = '\0';
    return JSON_OK;
}

/* Conservative size estimate */
size_t get_max_json_size(const gateway_data_t *data)
{
    (void)data;
    return 4096; /* Safe upper bound for defined limits */
}
