# Smart Home IoT Automation System

An ESP32-based Smart Home IoT project that monitors environmental conditions and demonstrates automated responses using sensors and **ThingsBoard Cloud**.

## Project Overview

This project uses an ESP32 with four sensors to monitor temperature, gas levels, light intensity, and human motion. Sensor data is sent to ThingsBoard through MQTT, allowing users to monitor the system through a cloud dashboard.

## Features

- Temperature and humidity sensing using DHT22
- Gas detection using MQ-2
- Light intensity monitoring using LDR
- Motion detection using PIR
- Automatic LED control based on light and motion
- Temperature-based fan status and gas-based buzzer status
- Real-time cloud monitoring through ThingsBoard

## Hardware Components

| Component | ESP32 Pin |
|---|---:|
| PIR Sensor | GPIO 5 |
| DHT22 | GPIO 4 |
| MQ-2 Gas Sensor | GPIO 34 |
| LDR | GPIO 35 |
| LED | GPIO 21 |

## Automation Logic

- **Fan status:** ON when temperature exceeds 30°C.
- **Buzzer status:** ON when gas reading exceeds 3500.
- **LED:** ON when the environment is dark and motion is detected.

*Note: In the provided code, fan and buzzer are logical status indicators; only the LED is directly controlled.*

## Cloud Integration

The ESP32 publishes sensor readings and automation statuses to **ThingsBoard Cloud** using MQTT. Data is updated every 2 seconds and can be displayed on a ThingsBoard dashboard.

## Wokwi Simulation

The project can be simulated online using Wokwi:

[Open Smart Home IoT Project on Wokwi](https://wokwi.com/projects/461750333465674753)

The project simulation was downloaded from Wokwi.

## Technologies Used

- ESP32 and Arduino IDE
- C/C++
- MQTT Protocol
- ThingsBoard Cloud
- Wokwi Simulator

## Repository Structure

```text
smart-home-iot-automation/
├── README.md
├── code/
│   └── smart_home_automation.ino
├── screenshots/
└── docs/
    └── Smart_Home_IoT_Report.pdf
```

## Project Purpose

This project demonstrates how IoT technology can be used to monitor home environments, automate basic actions, and visualize real-time sensor data through a cloud platform.
