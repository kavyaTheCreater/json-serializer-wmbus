# API Reference - JSON Serialization Library

## Quick Reference

### Include Header
```c
#include "json_serializer.h"
```

### Basic Usage Pattern
```c
// 1. Declare data structure
gateway_data_t data;

// 2. Allocate output buffer
char buffer[4096];

// 3. Populate data
strcpy(data.gateway_id, "gateway_001");
// ... populate other fields ...

// 4. Serialize
json_error_t result = serialize_to_json(&data, buffer, sizeof(buffer));

// 5. Check result
if (result == JSON_OK) {
    // Success - use buffer
    printf("%s\n", buffer);
} else {
    // Handle error
    printf("Error: %d\n", result);
}
```

## Data Structures

### data_point_t

Single meter reading data point.

| Field | Type | Size | Description |
|-------|------|------|-------------|
| timestamp | char[] | 20 | Reading timestamp "YYYY-MM-DD HH:MM" |
| meter_datetime | char[] | 20 | Meter's internal timestamp |
| total_value | double | 8 | Total meter value (numeric) |
| status | char[] | 16 | Status string (e.g., "OK", "ERROR") |

**Example:**
```c
data_point_t point;
strcpy(point.timestamp, "2026-01-05 14:30");
strcpy(point.meter_datetime, "2026-01-05 14:30");
point.total_value = 1234.567;
strcpy(point.status, "OK");
```

### device_reading_t

Readings from a single device/meter.

| Field | Type | Size | Description |
|-------|------|------|-------------|
| media | char[] | 16 | Media type (water, electricity, gas) |
| meter | char[] | 32 | Meter model/type |
| device_id | char[] | 32 | Unique device identifier |
| unit | char[] | 8 | Unit (m3, kWh, etc.) |
| data | data_point_t[] | varies | Array of data points |
| data_count | uint8_t | 1 | Number of data points (max 10) |

**Example:**
```c
device_reading_t reading;
strcpy(reading.media, "water");
strcpy(reading.meter, "ultrasonic");
strcpy(reading.device_id, "water_001");
strcpy(reading.unit, "m3");
reading.data_count = 1;
// Add data points to reading.data[0], reading.data[1], etc.
```

### gateway_data_t

Top-level gateway data container.

| Field | Type | Size | Description |
|-------|------|------|-------------|
| gateway_id | char[] | 32 | Gateway identifier |
| date | char[] | 16 | Date "YYYY-MM-DD" |
| device_type | char[] | 32 | Device type descriptor |
| interval_minutes | uint16_t | 2 | Reading interval in minutes |
| total_readings | uint16_t | 2 | Total number of readings |
| device_count | uint8_t | 1 | Number of devices (max 5) |
| readings | device_reading_t[] | varies | Array of device readings |

**Example:**
```c
gateway_data_t data;
strcpy(data.gateway_id, "gw_main_001");
strcpy(data.date, "2026-01-05");
strcpy(data.device_type, "smart_meter");
data.interval_minutes = 15;
data.total_readings = 2;
data.device_count = 2;
// Add readings to data.readings[0], data.readings[1], etc.
```

## Functions

### serialize_to_json()

**Prototype:**
```c
json_error_t serialize_to_json(
    const gateway_data_t *data,
    char *output_buffer,
    size_t buffer_size
);
```

**Parameters:**
- `data` - Pointer to populated gateway_data_t structure (must not be NULL)
- `output_buffer` - Pre-allocated buffer for JSON output (must not be NULL)
- `buffer_size` - Size of output_buffer in bytes

**Returns:**
- `JSON_OK` (0) - Success, JSON written to buffer
- `JSON_ERR_NULL_POINTER` (-1) - data or output_buffer is NULL
- `JSON_ERR_BUFFER_TOO_SMALL` (-2) - Buffer too small for output
- `JSON_ERR_INVALID_INPUT` (-3) - Invalid data (e.g., device_count > MAX_READINGS)
- `JSON_ERR_OVERFLOW` (-4) - Numeric overflow detected

**Notes:**
- Output buffer must be pre-allocated by caller
- Recommended buffer size: 2048-4096 bytes
- Generated JSON is null-terminated
- Thread-safe (no global state)

**Example:**
```c
gateway_data_t data;
char buffer[4096];

// ... populate data ...

json_error_t result = serialize_to_json(&data, buffer, sizeof(buffer));

switch (result) {
    case JSON_OK:
        printf("Success: %s\n", buffer);
        break;
    case JSON_ERR_BUFFER_TOO_SMALL:
        printf("Buffer too small, need %zu bytes\n", get_max_json_size(&data));
        break;
    default:
        printf("Error code: %d\n", result);
}
```

### get_max_json_size()

**Prototype:**
```c
size_t get_max_json_size(const gateway_data_t *data);
```

**Parameters:**
- `data` - Pointer to gateway_data_t structure

**Returns:**
- Estimated maximum JSON output size in bytes

**Notes:**
- Provides conservative estimate
- Use for buffer size planning
- Actual size may be smaller

**Example:**
```c
gateway_data_t data;
// ... populate data ...

size_t required_size = get_max_json_size(&data);
char *buffer = malloc(required_size);
if (buffer != NULL) {
    serialize_to_json(&data, buffer, required_size);
    // ... use buffer ...
    free(buffer);
}
```

## Configuration Constants

Located in `json_serializer.h`:

```c
#define MAX_DEVICE_ID_LEN 32      // Max device ID string length
#define MAX_GATEWAY_ID_LEN 32     // Max gateway ID string length
#define MAX_DATE_LEN 16           // Max date string length
#define MAX_DEVICE_TYPE_LEN 32    // Max device type string length
#define MAX_MEDIA_LEN 16          // Max media type string length
#define MAX_METER_LEN 32          // Max meter type string length
#define MAX_UNIT_LEN 8            // Max unit string length
#define MAX_STATUS_LEN 16         // Max status string length
#define MAX_TIMESTAMP_LEN 20      // Max timestamp string length
#define MAX_DATA_POINTS 10        // Max data points per device
#define MAX_READINGS 5            // Max devices per gateway
```

**Modify these constants** to adjust memory usage and capacity limits based on your application needs.

## Error Codes

```c
typedef enum {
    JSON_OK = 0,                    // Success
    JSON_ERR_NULL_POINTER = -1,     // NULL pointer argument
    JSON_ERR_BUFFER_TOO_SMALL = -2, // Output buffer insufficient
    JSON_ERR_INVALID_INPUT = -3,    // Invalid input data
    JSON_ERR_OVERFLOW = -4          // Numeric overflow
} json_error_t;
```

## JSON Output Format

The library generates JSON with the following structure:

```json
[
  {
    "gatewayId": "string",
    "date": "YYYY-MM-DD",
    "deviceType": "string",
    "interval_minutes": number,
    "total_readings": number,
    "values": {
      "device_count": number,
      "readings": [
        {
          "media": "string",
          "meter": "string",
          "deviceId": "string",
          "unit": "string",
          "data": [
            {
              "timestamp": "YYYY-MM-DD HH:MM",
              "meter_datetime": "YYYY-MM-DD HH:MM",
              "total_<unit>": number,
              "status": "string"
            }
          ]
        }
      ]
    }
  }
]
```

**Key points:**
- Root element is always an array
- Numbers are serialized as numbers (not strings)
- Field names are fixed and must not be changed
- The "total_<unit>" field uses the unit from device_reading_t

## Memory Requirements

### Stack Usage
- `serialize_to_json()`: ~100 bytes
- `get_max_json_size()`: ~20 bytes

### Heap Usage
- None (no dynamic allocation)

### Data Structure Sizes
- `data_point_t`: ~72 bytes
- `device_reading_t`: ~800 bytes (with 10 data points)
- `gateway_data_t`: ~4100 bytes (with 5 readings)

### Recommended Buffer Sizes
- Single device, single point: 512 bytes
- Single device, multiple points: 1024 bytes
- Multiple devices: 2048-4096 bytes

## Common Patterns

### Pattern 1: Simple Single Reading
```c
gateway_data_t data = {0};
strcpy(data.gateway_id, "gw_001");
strcpy(data.date, "2026-01-05");
strcpy(data.device_type, "meter");
data.interval_minutes = 15;
data.total_readings = 1;
data.device_count = 1;

strcpy(data.readings[0].media, "water");
strcpy(data.readings[0].meter, "ultrasonic");
strcpy(data.readings[0].device_id, "dev_001");
strcpy(data.readings[0].unit, "m3");
data.readings[0].data_count = 1;

strcpy(data.readings[0].data[0].timestamp, "2026-01-05 10:00");
strcpy(data.readings[0].data[0].meter_datetime, "2026-01-05 10:00");
data.readings[0].data[0].total_value = 123.456;
strcpy(data.readings[0].data[0].status, "OK");

char buffer[1024];
serialize_to_json(&data, buffer, sizeof(buffer));
```

### Pattern 2: Multiple Data Points
```c
gateway_data_t data = {0};
// ... set gateway fields ...

device_reading_t *reading = &data.readings[0];
// ... set reading fields ...

reading->data_count = 3;
for (int i = 0; i < 3; i++) {
    sprintf(reading->data[i].timestamp, "2026-01-05 %02d:00", 10 + i);
    sprintf(reading->data[i].meter_datetime, "2026-01-05 %02d:00", 10 + i);
    reading->data[i].total_value = 100.0 + i * 0.5;
    strcpy(reading->data[i].status, "OK");
}
```

### Pattern 3: Error Handling
```c
json_error_t result = serialize_to_json(&data, buffer, sizeof(buffer));

if (result != JSON_OK) {
    switch (result) {
        case JSON_ERR_NULL_POINTER:
            log_error("NULL pointer provided");
            break;
        case JSON_ERR_BUFFER_TOO_SMALL:
            log_error("Buffer too small, need %zu bytes", 
                     get_max_json_size(&data));
            break;
        case JSON_ERR_INVALID_INPUT:
            log_error("Invalid input data");
            break;
        default:
            log_error("Unknown error: %d", result);
    }
    return -1;
}

// Success - process buffer
process_json(buffer);
```

### Pattern 4: Dynamic Buffer Allocation
```c
gateway_data_t data;
// ... populate data ...

size_t required = get_max_json_size(&data);
char *buffer = malloc(required);

if (buffer == NULL) {
    return JSON_ERR_NULL_POINTER;
}

json_error_t result = serialize_to_json(&data, buffer, required);
if (result == JSON_OK) {
    send_to_backend(buffer);
}

free(buffer);
```

## Thread Safety

- **serialize_to_json()**: Thread-safe (no global state, no static variables)
- **get_max_json_size()**: Thread-safe (read-only operation)
- **Data structures**: Not thread-safe (caller must synchronize access)

## Performance Notes

- Time complexity: O(n × m) where n = devices, m = data points per device
- Typical execution time: <1ms on ARM Cortex-M4 @ 168MHz
- No heap allocations during serialization
- Deterministic execution time

## Limitations

1. Maximum 5 devices per gateway (configurable)
2. Maximum 10 data points per device (configurable)
3. Fixed string buffer sizes (overflow protection included)
4. No Unicode support (ASCII/UTF-8 subset only)
5. No floating-point special values (NaN, Inf)

## Best Practices

1. **Always check return values**
   ```c
   if (serialize_to_json(&data, buffer, size) != JSON_OK) {
       // Handle error
   }
   ```

2. **Initialize structures to zero**
   ```c
   gateway_data_t data = {0};
   ```

3. **Use sizeof for buffer sizes**
   ```c
   char buf[2048];
   serialize_to_json(&data, buf, sizeof(buf));
   ```

4. **Validate input data**
   ```c
   if (data.device_count > MAX_READINGS) {
       return JSON_ERR_INVALID_INPUT;
   }
   ```

5. **Pre-calculate buffer size**
   ```c
   size_t needed = get_max_json_size(&data);
   if (needed > sizeof(buffer)) {
       // Allocate larger buffer or reduce data
   }
   ```

## Examples

See `src/main.c` for complete working examples including:
- Basic single device reading
- Complex multi-device scenario
- Error handling demonstration
- Buffer size validation