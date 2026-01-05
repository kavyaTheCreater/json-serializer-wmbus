# JSON Serialization Library for w-M-Bus Firmware

## Overview
This project implements an embedded-friendly JSON serialization library for
w-M-Bus smart meter data. The library converts structured internal data
into a fixed, predefined JSON format suitable for gateway or backend interfaces.

The focus is on:
- Clean API design
- Deterministic memory usage
- Embedded suitability
- Exact JSON schema compliance

No w-M-Bus radio communication, OMS parsing, encryption, or transport logic
is included.

---

## Platform & Language Choice
- **Language:** C (C99)
- **Demonstration Platform:** GCC (command-line build)

The code is written in standard C without platform-specific dependencies,
making it directly portable to STM32CubeIDE, ESP-IDF (ESP32), or Arduino.

---

## Project Structure
include/ Public API header
src/ Core serialization logic and demo application
examples/ Platform-specific usage examples
docs/ Design and memory documentation

yaml
Copy code

---

## Build & Run
```bash
make
make run
Public API
serialize_to_json()

get_max_json_size()

See API_REFERENCE.md for details.

JSON Output
The generated JSON strictly follows the schema defined in the assignment.

Example:

bash
Copy code
examples/example_output.json
Design Principles
No dynamic memory allocation

Caller-provided output buffer

Explicit error handling

Fixed-size internal structures

Transport-agnostic core logic

Possible Extensions
Unit tests

OMS frame decoding

Streaming serialization

Integration with UART / MQTT / HTTP layers