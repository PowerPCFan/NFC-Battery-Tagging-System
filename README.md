# NFC-Battery-Tagging-System
System that stores information about batteries on NFC tags for FRC teams (ESP32 C++ PlatformIO).

## Hardware Wiring
| Component | Pin | ESP32 GPIO |
| :--- | :--- | :--- |
| **I2C LCD (1602)** | SDA | **GPIO 25** |
| | SCL | **GPIO 26** |
| | VCC / GND | 5V / GND |
| **MFRC522 RFID/NFC** | SDA / NSS (CS) | **GPIO 5** |
| | SCK | **GPIO 18** |
| | MOSI | **GPIO 23** |
| | MISO | **GPIO 19** |
| | RST | **GPIO 22** |
| | 3.3V / GND | 3.3V / GND |
| **BOOT Button** | Onboard | **GPIO 0** |

---

## Build & Flash (PlatformIO)

### Option 1: VS Code PlatformIO Extension
1. Open this folder in VS Code with the **PlatformIO IDE** extension installed.
2. Click the **Build** (✓) or **Upload** (→) buttons in the bottom toolbar.
3. Open the Serial Monitor at **115200 baud**.

### Option 2: PlatformIO CLI
```bash
# Install PlatformIO CLI (if not already installed)
brew install platformio
# or: pip install platformio

# Compile & Upload
pio run --target upload

# Open Serial Monitor
pio device monitor -b 115200
```