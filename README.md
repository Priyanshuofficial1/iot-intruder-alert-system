![IoT Intruder Alert System cover](assets/project-cover.png)

# IoT Intruder Alert System

This is an ESP32-based IoT security project using a PIR motion sensor, buzzer, and Telegram alert flow.

I built this project idea to connect hardware with cybersecurity concepts like monitoring, alerting, and protecting device credentials.

## Components

- ESP32 development board
- PIR motion sensor
- Active buzzer
- Jumper wires
- Breadboard
- Telegram bot for alerts

## Wiring

| Component | ESP32 Pin |
| --- | --- |
| PIR OUT | GPIO 27 |
| PIR VCC | 5V |
| PIR GND | GND |
| Buzzer + | GPIO 26 |
| Buzzer - | GND |

## How It Works

1. PIR sensor detects motion.
2. ESP32 reads the sensor value.
3. Buzzer turns on for a short alert.
4. ESP32 sends a Telegram message.
5. Cooldown prevents repeated spam alerts.

## Setup

1. Open `firmware/esp32_intruder_alert.ino` in Arduino IDE.
2. Install ESP32 board support.
3. Replace Wi-Fi and Telegram values with your own local values.
4. Upload the code to ESP32.
5. Open Serial Monitor at `115200`.

## What I Learned

- Reading sensor input with ESP32
- Triggering hardware output using GPIO
- Sending alerts through a web API
- Why IoT credentials should never be committed publicly

## Improvements I Want to Add

- Store secrets outside the main code
- Add camera support using ESP32-CAM
- Add dashboard logging
- Add RFID-based enable/disable mode
