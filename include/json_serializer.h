/**
 * @file json_serializer.h
 * @brief Embedded-friendly JSON serialization library for w-M-Bus meter data
 * @author Your Name
 * @date 2026-01-05
 */

#ifndef JSON_SERIALIZER_H
#define JSON_SERIALIZER_H

#include <stdint.h>
#include <stddef.h>

/* Configuration Constants */
#define MAX_DEVICE_ID_LEN 32
#define MAX_GATEWAY_ID_LEN 32
#define MAX_DATE_LEN 16
#define MAX_DEVICE_TYPE_LEN 32
#define MAX_MEDIA_LEN 16
#define MAX_METER_LEN 32
#define MAX_UNIT_LEN 8
#define MAX_STATUS_LEN 16
#define MAX_TIMESTAMP_LEN 20

#define MAX_DATA_POINTS 10
#define MAX_READINGS 5

/* Error Codes */
typedef enum {
    JSON_OK = 0,
    JSON_ERR_NULL_POINTER = -1,
    JSON_ERR_BUFFER_TOO_SMALL = -2,
    JSON_ERR_INVALID_INPUT = -3,
    JSON_ERR_OVERFLOW = -4
} json_error_t;

/* Data Point Structure */
typedef struct {
    char timestamp[MAX_TIMESTAMP_LEN];
    char meter_datetime[MAX_TIMESTAMP_LEN];
    double total_value;
    char status[MAX_STATUS_LEN];
} data_point_t;

/* Device Reading Structure */
typedef struct {
    char media[MAX_MEDIA_LEN];
    char meter[MAX_METER_LEN];
    char device_id[MAX_DEVICE_ID_LEN];
    char unit[MAX_UNIT_LEN];
    data_point_t data[MAX_DATA_POINTS];
    uint8_t data_count;
} device_reading_t;

/* Gateway Data Structure */
typedef struct {
    char gateway_id[MAX_GATEWAY_ID_LEN];
    char date[MAX_DATE_LEN];
    char device_type[MAX_DEVICE_TYPE_LEN];
    uint16_t interval_minutes;
    uint16_t total_readings;
    uint8_t device_count;
    device_reading_t readings[MAX_READINGS];
} gateway_data_t;

/**
 * @brief Serialize gateway data to JSON format
 * 
 * @param data Pointer to gateway data structure
 * @param output_buffer Buffer to write JSON string
 * @param buffer_size Size of output buffer
 * @return json_error_t Error code (JSON_OK on success)
 * 
 * @note Estimated max JSON size: ~2KB per gateway with default limits
 * @note Buffer must be pre-allocated by caller
 */
json_error_t serialize_to_json(const gateway_data_t *data, 
                                char *output_buffer, 
                                size_t buffer_size);

/**
 * @brief Get estimated maximum JSON size for given data
 * 
 * @param data Pointer to gateway data structure
 * @return size_t Estimated maximum size in bytes
 */
size_t get_max_json_size(const gateway_data_t *data);

#endif /* JSON_SERIALIZER_H */