# Soft Laminator Data Acquisition System (DAQ)

An IoT-based Data Acquisition System designed to monitor critical operating parameters of a Soft Laminator (Profile Wrapping) machine in real time. This system supports predictive maintenance and lamination quality control by collecting, transmitting, storing, and visualizing machine operating data.

## Overview

The system monitors three critical parameters of the Soft Laminator machine:

- **Heater Roll Temperature** – Monitors the operating temperature of the heater roll.
- **Heater Dry Zone Temperature** – Monitors the temperature inside the heater dry zone.
- **Roll Spacing** – Measures the distance between the laminating rolls.

Sensor data is processed by an ESP32 microcontroller and transmitted to a MySQL database through an Ethernet connection using the W5500 module. The collected data is displayed on a web-based dashboard, allowing operators and maintenance personnel to monitor machine conditions and review historical measurements.

The system also incorporates LED indicators and a buzzer to provide alerts when abnormal operating conditions are detected.

## Key Features

- **Real-Time Data Acquisition:** Continuously collects temperature and distance measurements from machine components.
- **Machine Condition Monitoring:** Tracks critical operating parameters to support machine performance evaluation.
- **Ethernet Communication:** Transmits sensor data to the server using the W5500 Ethernet module.
- **Database Integration:** Stores measurement data in a MySQL database for historical analysis.
- **Web-Based Dashboard:** Displays real-time measurements and historical data.
- **Alert System:** Uses LEDs and a buzzer to indicate abnormal operating conditions.
- **Predictive Maintenance Support:** Provides historical operating data to help identify potential machine abnormalities and support maintenance planning.

## Hardware Components

| Component | Function |
|---|---|
| ESP32 | Main microcontroller for data acquisition and processing |
| DS18B20 Temperature Sensor | Measures heater roll and heater dry zone temperatures |
| VL53L0X Distance Sensor | Measures laminating roll spacing |
| W5500 Ethernet Module | Provides Ethernet communication |
| LED Indicators | Visual machine status indication |
| Buzzer | Audible warning for abnormal conditions |

## Software & Technologies

- **Programming Language:** C/C++ (Arduino Framework)
- **Microcontroller Platform:** ESP32
- **Sensor Communication:** OneWire, I2C
- **Network Communication:** Ethernet (W5500)
- **Database:** MySQL
- **Data Visualization:** Web-Based Dashboard
- **Development Environment:** Arduino IDE

## System Architecture

The system follows this data acquisition workflow:

1. Sensors collect temperature and distance measurements from the Soft Laminator machine.
2. The ESP32 processes the acquired sensor data.
3. The W5500 Ethernet module establishes communication with the server.
4. Measurement data is transmitted and stored in the MySQL database.
5. The web-based dashboard retrieves and displays the collected data.
6. LED indicators and a buzzer provide notifications when abnormal conditions are detected.

## Measurement Performance

The system was tested by comparing its sensor readings against reference measuring instruments.

| Measurement Parameter | Mean Absolute Error (MAE) | Error |
|---|---:|---:|
| Heater Roll Temperature | 0.38 °C | 0.63% |
| Heater Dry Zone Temperature | 0.44 °C | 0.73% |
| Roll Spacing | 0 mm | 0% |

**Measurement accuracy:** All monitored parameters achieved a measurement error below 1%.

## Project Objectives

- Replace periodic manual measurements with automated data acquisition.
- Improve machine condition monitoring through continuous data collection.
- Provide historical measurement records for maintenance analysis.
- Support predictive maintenance implementation.
- Help maintain consistent lamination quality by monitoring critical machine parameters.

## Applications

This project was developed for industrial manufacturing environments, particularly in electronics manufacturing, where machine operating conditions directly affect production quality and equipment reliability.

## Author

Developed as an Industrial IoT and Data Acquisition project during an internship at **PT Yamaha Electronics Manufacturing Indonesia (YEMI)**.

**Project:** Data Acquisition System to Support Predictive Maintenance on Soft Laminator Machines in an Electronics Manufacturing Company.
