# Complete Setup Guide

## Quick Start (5 minutes)

### Prerequisites
- GCC compiler (or platform-specific toolchain)
- Git
- Text editor or IDE

### Step 1: Create Project Structure

```bash
# Create project directory
mkdir json-serializer-wmbus
cd json-serializer-wmbus

# Create subdirectories
mkdir -p src include examples build

# Initialize git repository
git init
```

### Step 2: Add Source Files

Save the following files in their respective directories:

- `include/json_serializer.h` - Header file with API definitions
- `src/json_serializer.c` - Implementation of serialization logic
- `src/main.c` - Demo application
- `Makefile` - Build configuration
- `README.md` - Project documentation
- `.gitignore` - Git ignore rules

### Step 3: Build and Run

```bash
# Compile the project
make

# Run the demo
make run

# Or run directly
./build/json_demo
```

### Step 4: Expected Output

You should see JSON output like this:

```
===========================================
JSON Serialization Library Demo
===========================================

Example 1: Basic Sample Data
-------------------------------------------
Serialization successful!

Generated JSON:
[
  {
    "gatewayId": "gateway_1234",
    "date": "1970-01-01",
    "deviceType": "stromleser",
    "interval_minutes": 15,
    "total_readings": 1,
    "values": {
      "device_count": 1,
      "readings": [
        {
          "media": "water",
          "meter": "waterstarm",
          "deviceId": "stromleser_50898527",
          "unit": "m3",
          "data": [
            {
              "timestamp": "1970-01-01 00:00",
              "meter_datetime": "1970-01-01 00:00",
              "total_m3": 107.752,
              "status": "OK"
            }
          ]
        }
      ]
    }
  }
]
```

## Platform-Specific Setup

### For STM32CubeIDE

1. **Create New Project**
   - Open STM32CubeIDE
   - File → New → STM32 Project
   - Select your target MCU (e.g., STM32F401RE)
   - Name: "json_serializer_wmbus"

2. **Add Source Files**
   ```
   Core/Inc/json_serializer.h
   Core/Src/json_serializer.c
   ```

3. **Modify main.c**
   - Add `#include "json_serializer.h"`
   - Add initialization code in `main()` before `while(1)` loop
   - Configure UART for output (optional)

4. **Configure UART (Optional)**
   - In .ioc file: Enable USART2
   - Baud rate: 115200
   - Add retarget printf() for easier debugging:

   ```c
   int _write(int file, char *ptr, int len) {
       HAL_UART_Transmit(&huart2, (uint8_t*)ptr, len, HAL_MAX_DELAY);
       return len;
   }
   ```

5. **Build and Flash**
   - Project → Build All
   - Run → Debug (or Flash)

### For ESP-IDF (ESP32)

1. **Setup ESP-IDF**
   ```bash
   # Install ESP-IDF
   git clone --recursive https://github.com/espressif/esp-idf.git
   cd esp-idf
   ./install.sh
   . ./export.sh
   ```

2. **Create Project**
   ```bash
   idf.py create-project json_serializer_wmbus
   cd json_serializer_wmbus
   ```

3. **Add Component**
   ```bash
   mkdir -p components/json_serializer/include
   # Copy files:
   # - json_serializer.h to components/json_serializer/include/
   # - json_serializer.c to components/json_serializer/
   ```

4. **Create CMakeLists.txt**
   
   In `components/json_serializer/CMakeLists.txt`:
   ```cmake
   idf_component_register(SRCS "json_serializer.c"
                         INCLUDE_DIRS "include")
   ```

5. **Modify main/main.c**
   ```c
   #include "json_serializer.h"
   
   void app_main(void) {
       gateway_data_t data;
       char buffer[4096];
       
       // Initialize data
       init_sample_data(&data);
       
       // Serialize
       if (serialize_to_json(&data, buffer, sizeof(buffer)) == JSON_OK) {
           printf("%s\n", buffer);
       }
   }
   ```

6. **Build and Flash**
   ```bash
   idf.py build
   idf.py -p /dev/ttyUSB0 flash monitor
   ```

### For Arduino

1. **Create Library Folder**
   ```
   Arduino/libraries/json_serializer/
   ├── json_serializer.h
   ├── json_serializer.c (rename to .cpp)
   └── examples/
       └── basic_example/
           └── basic_example.ino
   ```

2. **Create Arduino Sketch**
   
   `basic_example.ino`:
   ```cpp
   #include "json_serializer.h"
   
   void setup() {
       Serial.begin(115200);
       delay(1000);
       
       gateway_data_t data;
       char buffer[4096];
       
       // Initialize sample data
       strcpy(data.gateway_id, "gateway_1234");
       strcpy(data.date, "2026-01-05");
       strcpy(data.device_type, "stromleser");
       data.interval_minutes = 15;
       data.total_readings = 1;
       data.device_count = 1;
       
       // Add device reading
       strcpy(data.readings[0].media, "water");
       strcpy(data.readings[0].meter, "waterstarm");
       strcpy(data.readings[0].device_id, "arduino_001");
       strcpy(data.readings[0].unit, "m3");
       data.readings[0].data_count = 1;
       
       // Add data point
       strcpy(data.readings[0].data[0].timestamp, "2026-01-05 10:00");
       strcpy(data.readings[0].data[0].meter_datetime, "2026-01-05 10:00");
       data.readings[0].data[0].total_value = 123.456;
       strcpy(data.readings[0].data[0].status, "OK");
       
       // Serialize
       if (serialize_to_json(&data, buffer, sizeof(buffer)) == JSON_OK) {
           Serial.println(buffer);
       } else {
           Serial.println("Serialization failed!");
       }
   }
   
   void loop() {
       delay(5000);
   }
   ```

3. **Upload and Monitor**
   - Open Arduino IDE
   - Select board and port
   - Upload sketch
   - Open Serial Monitor (115200 baud)

## GitHub Setup

### Step 1: Create GitHub Repository

1. Go to https://github.com/new
2. Repository name: `json-serializer-wmbus`
3. Description: "Embedded-friendly JSON serialization library for w-M-Bus smart meter data"
4. Public repository
5. Don't initialize with README (we already have one)

### Step 2: Push to GitHub

```bash
# In your project directory
git add .
git commit -m "Initial commit: JSON serialization library for w-M-Bus"

# Add remote
git remote add origin https://github.com/YOUR_USERNAME/json-serializer-wmbus.git

# Push
git branch -M main
git push -u origin main
```

### Step 3: Add Topics/Tags

On GitHub repository page:
- Click "About" settings gear
- Add topics: `embedded`, `c`, `json`, `stm32`, `esp32`, `wmbus`, `smart-meter`, `iot`, `firmware`

### Step 4: Create Release (Optional)

```bash
git tag -a v1.0.0 -m "Initial release"
git push origin v1.0.0
```

## Verification Checklist

- [ ] Code compiles without warnings
- [ ] Demo runs and produces correct JSON output
- [ ] JSON output matches specification exactly
- [ ] Error handling works (test with small buffer)
- [ ] README.md is complete and clear
- [ ] Code is well-commented
- [ ] Git repository has meaningful commit messages
- [ ] .gitignore excludes build artifacts
- [ ] GitHub repository is public
- [ ] All files are properly organized

## Troubleshooting

### Compilation Errors

**Problem**: `json_serializer.h: No such file or directory`
**Solution**: Add `-I./include` to compiler flags

**Problem**: `undefined reference to serialize_to_json`
**Solution**: Make sure json_serializer.c is being compiled and linked

### Runtime Issues

**Problem**: Garbage output or crashes
**Solution**: Ensure buffer is large enough (use get_max_json_size())

**Problem**: Numbers appear as strings in JSON
**Solution**: Check format specifiers in append_formatted() calls

### Platform-Specific

**STM32**: No output on UART
- Verify UART configuration
- Check baud rate settings
- Ensure HAL_UART_Transmit is called correctly

**ESP32**: Build fails
- Run `idf.py fullclean` then rebuild
- Check CMakeLists.txt configuration

**Arduino**: Won't compile
- Rename .c files to .cpp
- Check library folder structure

## Next Steps

1. Test with real meter data formats
2. Optimize for your specific MCU's memory constraints
3. Add unit tests
4. Integrate with actual hardware
5. Add support for OMS/w-M-Bus frames (when ready)

## Support

For issues or questions:
- Check README.md
- Review code comments
- Open GitHub issue
- Contact: your.email@example.com