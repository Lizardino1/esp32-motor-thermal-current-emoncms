# ESP32 Motor PWM Controller with Thermal and Current Telemetry

Controls a motor driver through ESP32 PWM while monitoring motor current and thermocouple temperature. Process values are sampled locally and published to EmonCMS over HTTP for remote monitoring.

## Hardware

- ESP32 development board
- PWM-capable motor driver
- Analog current sensor
- K-type thermocouple
- MAX6675 thermocouple interface
- 2.4 GHz Wi-Fi network
- EmonCMS server

## Dependencies

- **Platform:** Arduino core for ESP32
- **Third-party libraries:** `MAX6675 thermocouple library`
- **Core headers used:** `WiFi.h`, `HTTPClient.h`

## Configuration

- Set `YOUR_WIFI_SSID`, `YOUR_WIFI_PASSWORD`, `YOUR_EMONCMS_HOST`, and `YOUR_EMONCMS_API_KEY` before flashing.

## Build and Upload

1. Install the Espressif ESP32 board package in Arduino IDE.
2. Install the third-party libraries listed above, if any.
3. Apply the project configuration described above.
4. Open `EMONCMSBanga.ino` and select the correct ESP32 board and serial port.
5. Compile and upload the firmware.

## Operation

- Motor PWM is generated on GPIO 25 at 7 kHz with 10-bit resolution.
- The current sensor uses GPIO 32.
- MAX6675 connections are DO GPIO 19, CS GPIO 23, and CLK GPIO 5.
- Serial diagnostics run at 115200 baud.

## Project Files

- `EMONCMSBanga.ino` — main firmware sketch.

## Author

Lizardino1
