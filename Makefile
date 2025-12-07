# Makefile for Blowfish File Encryption Utility
# Supports both MinGW/GCC and MSVC compilers on Windows

# Compiler selection - uncomment the one you're using
CC = gcc
# CC = cl

# Target executable name
TARGET = blowfish.exe

# Source files
SOURCES = Main.c Blowfish.c
HEADERS = Blowfish.h

# Object files
OBJECTS = Main.o Blowfish.o

# Compiler flags
ifeq ($(CC),gcc)
    # GCC/MinGW flags
    CFLAGS = -Wall -Wextra -O2 -std=c99
    LDFLAGS = 
else
    # MSVC flags
    CFLAGS = /W4 /O2 /nologo
    LDFLAGS = /nologo
endif

# Default target
all: $(TARGET)

# Build executable
$(TARGET): $(OBJECTS)
ifeq ($(CC),gcc)
	$(CC) $(LDFLAGS) -o $(TARGET) $(OBJECTS)
else
	$(CC) $(LDFLAGS) /Fe:$(TARGET) $(OBJECTS)
endif
	@echo.
	@echo Build complete! Run '$(TARGET) -h' for usage information.

# Compile source files (GCC)
ifeq ($(CC),gcc)
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@
else
# Compile source files (MSVC)
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) /c $<
endif

# Clean build artifacts
clean:
ifeq ($(CC),gcc)
	rm -f $(OBJECTS) $(TARGET)
else
	del /Q $(OBJECTS) $(TARGET) 2>nul
endif
	@echo Clean complete.

# Run self-test
test: $(TARGET)
	./$(TARGET) -t

# Help target
help:
	@echo Blowfish Encryption Utility - Build Instructions
	@echo.
	@echo Available targets:
	@echo   make all    - Build the executable (default)
	@echo   make clean  - Remove build artifacts
	@echo   make test   - Build and run self-test
	@echo   make help   - Show this help message
	@echo.
	@echo Compiler options:
	@echo   Edit CC variable to use 'gcc' (MinGW) or 'cl' (MSVC)

.PHONY: all clean test help

