# Code Lock System - Lab 2
**User Interaction: STDIO — LCD + Keypad**

## Project Overview
A modular, platform-agnostic Code Lock System that uses a 4x4 matrix keypad for code input, a 16x2 LCD for display output, and colored LEDs for access feedback. The STDIO library is used for debug output via printf() to the serial terminal. The architecture is designed to work on any microcontroller platform through configuration files.

## Features
- 4x4 matrix keypad scanning with debounce
- 16x2 LCD display (4-bit mode) for user prompts and feedback
- Code validation against multiple stored valid codes
- Green LED for valid code (ACCESS GRANTED)
- Red LED for invalid code (ACCESS DENIED)
- Masked code display (asterisks) for security
- STDIO integration (printf) for serial debug monitoring
- Modular architecture with reusable components (Led module reused from Lab 1)
- Platform-agnostic design (Arduino Mega, Uno, ESP32)
- No magic numbers — all values defined as named constants or build flags

## Project Structure
```
Lab2/
├── platformio.ini          # Build configuration (pin assignments, platform selection)
├── config.ini              # Reference configuration file
├── README.md               # This file
├── src/
│   ├── main.cpp            # Application entry point
│   └── modules/
│       ├── Led/            # LED control (reused from Lab 1)
│       │   ├── Led.h
│       │   └── Led.cpp
│       ├── Lcd/            # LCD 16x2 display module
│       │   ├── Lcd.h
│       │   └── Lcd.cpp
│       ├── Keypad/         # 4x4 matrix keypad scanner
│       │   ├── Keypad.h
│       │   └── Keypad.cpp
│       ├── Serial/         # Serial comm + STDIO redirection
│       │   ├── SerialComm.h
│       │   └── SerialComm.cpp
│       └── CodeValidator/  # Code entry and validation logic
│           ├── CodeValidator.h
│           └── CodeValidator.cpp
└── report/
    ├── generate_report.py  # Auto-generate .docx lab report
    ├── generate_diagrams.py # Auto-generate architecture diagrams
    └── diagrams/            # Generated diagram source and images
```

## Hardware Setup

### Circuit Connections (Arduino Mega 2560)

| Component | Arduino Pin(s) | Notes |
|-----------|---------------|-------|
| LCD RS | D8 | Register Select |
| LCD EN | D9 | Enable |
| LCD D4-D7 | D4-D7 | 4-bit data bus |
| Green LED | D10 | Via 220Ω resistor to GND |
| Red LED | D11 | Via 220Ω resistor to GND |
| Keypad Rows | D22-D25 | OUTPUT pins |
| Keypad Cols | D26-D29 | INPUT_PULLUP pins |
| LCD VDD | 5V | Power |
| LCD VSS | GND | Ground |
| LCD V0 | Potentiometer | Contrast adjustment |

### Keypad Layout
```
[1] [2] [3] [A]
[4] [5] [6] [B]
[7] [8] [9] [C]
[*] [0] [#] [D]
```
- **Digits (0-9):** Code entry
- **#:** Submit/confirm code
- **\*:** Clear current entry
- **A-D:** Ignored

## Platform Configuration

### Current Platform: Arduino Mega 2560
To change platform, edit `platformio.ini`:

```ini
[platformio]
default_envs = arduino_mega
```

### Supported Platforms
- **Arduino Mega 2560** (default) — Full pin support, 9600 baud
- **Arduino Uno** — Limited pins (uses analog pins for keypad rows), 9600 baud
- **ESP32** — 115200 baud, different pin assignments

## Building and Uploading

### Using PlatformIO

1. **Build the project:**
   ```
   PlatformIO: Build (Ctrl+Alt+B)
   ```

2. **Upload to board:**
   ```
   PlatformIO: Upload (Ctrl+Alt+U)
   ```

3. **Open Serial Monitor:**
   ```
   PlatformIO: Serial Monitor (Ctrl+Alt+S)
   ```

### Using Terminal Commands

```bash
# Build project
pio run

# Upload to board
pio run --target upload

# Open serial monitor
pio device monitor
```

## Default Valid Codes

| Code | Description |
|------|-------------|
| `1234` | Default valid code 1 |
| `5678` | Default valid code 2 |
| `0000` | Default valid code 3 |

Codes can be modified in `main.cpp` or configured via the CodeValidator API.

## Usage Example

### Serial Monitor Output
```
===========================================
Code Lock System v1.0
===========================================

Platform: Arduino Mega 2560
Green LED Pin: 10
Red LED Pin: 11
LCD: 16x2 (RS=8, EN=9)
Keypad: 4x4 (Rows: 22-25, Cols: 26-29)
Code Length: 4 digits
Baud Rate: 9600

Instructions:
  - Enter 4-digit code on keypad
  - Press '#' to confirm
  - Press '*' to clear entry

[READY] System initialized. Waiting for code entry...

[KEY] '1' pressed (1/4)
[KEY] '2' pressed (2/4)
[KEY] '3' pressed (3/4)
[KEY] '4' pressed (4/4)
[OK] Code '1234' is VALID
[LCD] ACCESS GRANTED
[RESULT] Access GRANTED
```

### LCD Display States
```
+----------------+    +----------------+    +----------------+    +----------------+
|  Code Lock     |    |  Enter Code:   |    | ACCESS GRANTED |    | ACCESS DENIED  |
|  System v1.0   |    |     **__       |    | Code Correct!  |    | Invalid Code!  |
+----------------+    +----------------+    +----------------+    +----------------+
   Splash Screen        Code Entry           Valid Code            Invalid Code
```

## Generating Report

```bash
cd report

# Generate diagrams (requires Graphviz)
python3 generate_diagrams.py

# Generate .docx report (requires python-docx)
pip install python-docx
python3 generate_report.py
```
