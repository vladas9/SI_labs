# LED Control System - Lab 1.1
**Serial Interface Communication using STDIO**

## Project Overview
A modular, platform-agnostic LED control system that uses serial communication (STDIO) to accept text commands for controlling an LED. The architecture is designed to work on any microcontroller platform through configuration files.

## Features
- Serial communication using STDIO library
- Text-based command interface
- LED control (on/off) via serial commands
- Modular architecture with reusable components
- Platform-agnostic design (works on Arduino, ESP32, ESP8266, etc.)
- Configuration-based platform selection via `.ini` files


## Platform Configuration

### Current Platform: Arduino Mega 2560
To change platform, edit `platformio.ini`:

```ini
[platformio]
default_envs = arduino_mega  
```

### Supported Platforms
- **Arduino Mega 2560** (default) - LED Pin 13, 9600 baud
- **Arduino Uno** - LED Pin 13, 9600 baud
- **ESP32** - LED Pin 2, 115200 baud
- **ESP8266** - LED Pin 2, 115200 baud

All pin assignments and baud rates are configured in `platformio.ini` and automatically applied.

## Building and Uploading

### Using PlatformIO

1. **Build the project:**
   ```
   PlatformIO: Build
   ```
   Or press `Ctrl+Alt+B`

2. **Upload to board:**
   ```
   PlatformIO: Upload
   ```
   Or press `Ctrl+Alt+U`

3. **Open Serial Monitor:**
   ```
   PlatformIO: Serial Monitor
   ```
   Or press `Ctrl+Alt+S`

### Using Terminal Commands

```bash
# Build project
pio run

# Upload to board
pio run --target upload

# Open serial monitor
pio device monitor
```

## Available Commands

| Command | Description |
|---------|-------------|
| `led on` | Turn the LED ON |
| `led off` | Turn the LED OFF |
| `status` | Display current LED state |
| `help` | Show available commands |

Commands are case-insensitive.

## Usage Example

```
===========================================
LED Control System v1.0
===========================================

Platform: Arduino Mega 2560
LED Pin: 13
Baud Rate: 9600

Type 'help' for available commands

> help

Available Commands:
------------------
  led on    - Turn LED ON
  led off   - Turn LED OFF
  status    - Show current LED status
  help      - Show this help message

> led on
[OK] LED turned ON
> status
[INFO] LED Status: ON
> led off
[OK] LED turned OFF
> 
```

## Wiring Diagram

### Arduino Mega 2560
```
Arduino Mega 2560
    Pin 13 ----[ 220Ω ]----[LED]---- GND
```

For other platforms, check the LED_PIN definition in `platformio.ini`.

### Adding New Commands
Edit `CommandParser.cpp` and add new command handlers:

```cpp
else if (compareIgnoreCase(trimmedCmd, "led blink")) {
    executeLedBlink();
    return true;
}
```
