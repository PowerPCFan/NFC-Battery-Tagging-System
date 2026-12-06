# NFC-Battery-Tagging-System

System that stores information about batteries on NFC tags for FRC teams

## Hardware Wiring

| Component      | Pin            | ESP32 GPIO  |
| :------------- | :------------- | :---------- |
| **NFC reader** | SDA / NSS (CS) | **GPIO 5**  |
|                | SCK            | **GPIO 18** |
|                | MOSI           | **GPIO 23** |
|                | MISO           | **GPIO 19** |
|                | RST            | **GPIO 22** |
|                | 3.3V           | 3.3V        |
|                | GND            | GND         |

## Build & Flash

Use the pioarduino extension in VSCode to build and flash the project to an esp32.
