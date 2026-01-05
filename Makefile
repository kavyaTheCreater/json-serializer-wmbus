# Makefile for JSON Serialization Library Demo

# Compiler settings
CC = gcc
CFLAGS = -Wall -Wextra -Werror -O2 -std=c99 -I./include
LDFLAGS = -lm

# Directories
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build

# Source files
SOURCES = $(SRC_DIR)/json_serializer.c $(SRC_DIR)/main.c
OBJECTS = $(BUILD_DIR)/json_serializer.o $(BUILD_DIR)/main.o
TARGET = $(BUILD_DIR)/json_demo

# Default target
all: directories $(TARGET)

# Create build directory
directories:
	@mkdir -p $(BUILD_DIR)

# Link executable
$(TARGET): $(OBJECTS)
	@echo "Linking $@..."
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS)
	@echo "Build successful!"

# Compile source files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Run the demo
run: all
	@echo "Running demo..."
	@./$(TARGET)

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	@rm -rf $(BUILD_DIR)
	@echo "Clean complete!"

# Debug build with symbols
debug: CFLAGS += -g -DDEBUG
debug: clean all

# Show help
help:
	@echo "Available targets:"
	@echo "  all     - Build the project (default)"
	@echo "  run     - Build and run the demo"
	@echo "  clean   - Remove build artifacts"
	@echo "  debug   - Build with debug symbols"
	@echo "  help    - Show this help message"

.PHONY: all directories run clean debug help