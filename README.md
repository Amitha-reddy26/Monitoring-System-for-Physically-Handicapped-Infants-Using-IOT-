# Smart Monitoring System for Physically Handicapped Infants Using IoT

## Live Demo

[🚀 Launch Interactive Monitoring Dashboard](https://amitha-reddy26.github.io/Monitoring-System-for-Physically-Handicapped-Infants-Using-IOT-/)

Explore simulated accelerometer readings, gesture detection,
fall pattern alerts, and interactive sensor visualization
directly in your browser without physical hardware.

## Overview

InfantCare is an IoT-based motion monitoring prototype designed
to explore sensor-based activity recognition, gesture detection,
and fall pattern detection using an ESP32 microcontroller and
MPU6050 accelerometer and gyroscope.

The project explores assistive monitoring technologies for
infants with physical disabilities.

This repository contains a portfolio reconstruction with two
independent components:

- Embedded firmware for ESP32 and MPU6050 hardware
- An interactive web dashboard using simulated sensor data

## Features

- Three-axis accelerometer data processing
- Gyroscope integration
- Gesture recognition using threshold-based detection
- Low-acceleration and impact pattern detection
- Wi-Fi-based sensor communication
- JSON API for sensor readings
- Interactive monitoring dashboard
- Dynamic accelerometer graphs
- Timestamped activity history
- Visual event notifications
- Responsive desktop and mobile interface
- Hardware-independent browser simulation

## Technologies Used

| Technology | Purpose |
|------------|---------|
| ESP32 | Microcontroller and wireless communication |
| MPU6050 | Accelerometer and gyroscope |
| Arduino C++ | Embedded system programming |
| I2C | Sensor communication |
| Wi-Fi | Wireless data transmission |
| HTML5 | Dashboard structure |
| CSS3 | Responsive interface |
| JavaScript | Simulation and event processing |
| Canvas API | Sensor data visualization |
| JSON | Sensor data exchange |

## System Architecture

### Hardware Architecture

```text
       MPU6050 Sensor
              |
              v
      I2C Communication
              |
              v
      ESP32 Microcontroller
              |
              v
    Sensor Data Processing
              |
              v
     Motion Classification
              |
              v
      Wi-Fi Access Point
              |
              v
       Local Web Server
              |
              v
     Monitoring Dashboard
```

### Simulation Architecture

```text
   Synthetic Sensor Data
             |
             v
   Acceleration Calculation
             |
             v
    Motion Pattern Detection
             |
             v
     Dashboard Visualization
             |
             v
    Alerts and Activity Logs
```

## Hardware Requirements

| Component | Quantity |
|-----------|----------|
| ESP32 Development Board | 1 |
| MPU6050 Sensor Module | 1 |
| Breadboard | 1 |
| Jumper Wires | 4 |
| USB Data Cable | 1 |

## Hardware Connections

Use a 3.3 V compatible MPU6050 breakout.

| MPU6050 Pin | ESP32 Pin |
|-------------|-----------|
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

### Wiring Diagram

```text
      ESP32                  MPU6050
   +----------+            +----------+
   |          |            |          |
   |     3.3V |------------| VCC      |
   |      GND |------------| GND      |
   |  GPIO 21 |------------| SDA      |
   |  GPIO 22 |------------| SCL      |
   |          |            |          |
   +----------+            +----------+
```

## Motion Detection Algorithm

### Acceleration Magnitude

The total acceleration magnitude is calculated using
three-axis accelerometer readings.

```text
A = sqrt(Ax² + Ay² + Az²)
```

Where:

- Ax represents X-axis acceleration.
- Ay represents Y-axis acceleration.
- Az represents Z-axis acceleration.
- A represents total acceleration magnitude.

Acceleration values are expressed in units of g.

### Gesture Detection

The prototype identifies tilt gestures using changes
in acceleration along the X-axis.

Gesture detection includes:

- Threshold comparison
- Acceleration magnitude validation
- Duplicate event suppression
- Gesture counter updates

### Fall Pattern Detection

The prototype uses a two-stage detection algorithm.

1. Identify a low-acceleration event.
2. Check for a subsequent impact within a time window.
3. Register a possible fall pattern.
4. Update the event counter and display a notification.

### Illustrative Thresholds

| Parameter | Value |
|-----------|-------|
| Low Acceleration | Below 0.35 g |
| Impact Threshold | Above 2.5 g |
| Gesture Threshold | Above 0.8 g on absolute X-axis |
| Impact Detection Window | 600 ms |
| Firmware Sampling Interval | Approximately 20 ms |
| Browser Simulation Interval | 200 ms |

These thresholds are illustrative engineering parameters
and have not been clinically validated.

## Project Structure

```text
iot-infant-monitoring-system/
│
├── firmware/
│   └── infant_monitor.ino
│
├── index.html
├── style.css
├── script.js
└── README.md
```

## Browser Simulation

The browser dashboard provides an interactive demonstration
without requiring physical hardware.

### Available Simulation Controls

| Control | Function |
|---------|----------|
| Resting Sensor | Simulates stationary readings |
| Simulate Movement | Generates changing acceleration values |
| Simulate Gesture | Generates a tilt gesture |
| Simulate Fall Pattern | Generates low acceleration followed by impact |
| Reset Simulation | Resets counters and sensor readings |
| Clear History | Clears activity records |

## Installation and Setup

### 1. Clone the repository

```bash
git clone https://github.com/Amitha-reddy26/Monitoring-System-for-Physically-Handicapped-Infants-Using-IOT-.git
```

### 2. Navigate to the project directory

```bash
cd Monitoring-System-for-Physically-Handicapped-Infants-Using-IOT-
```

### 3. Run the simulation

Open index.html in a modern web browser.

Alternatively, start a local development server.

```bash
python3 -m http.server 8000 --bind 127.0.0.1
```

While the server is running, open `http://localhost:8000`
in your browser.

## ESP32 Firmware Setup

### Required Software

- Arduino IDE
- ESP32 Board Support Package

### Required Libraries

- Adafruit MPU6050
- Adafruit Unified Sensor
- Adafruit BusIO

The ESP32 board package provides Wire, WiFi and WebServer.

### Upload Instructions

1. Install Arduino IDE.
2. Install the ESP32 board support package.
3. Install the required libraries using Library Manager.
4. Connect the MPU6050 module to the ESP32.
5. Open infant_monitor.ino in Arduino IDE.
6. Allow Arduino IDE to create the matching sketch folder
   if prompted.
7. Select the appropriate ESP32 board and USB port.
8. Upload the firmware.
9. Open Serial Monitor at 115200 baud.
10. Restart the board to view network credentials.

## Wireless Communication

The ESP32 creates a local Wi-Fi access point.

- Network Name: InfantCare-Demo
- Password: Generated during startup
- Communication Protocol: HTTP
- Data Format: JSON

Connect to the access point and open the IP address
displayed in Serial Monitor.

## API Endpoints

| Endpoint | Method | Description |
|----------|--------|-------------|
| `/` | GET | Local monitoring dashboard |
| `/data` | GET | Sensor readings in JSON format |

### Example JSON Response

```json
{
    "x": 0.02,
    "y": 0.01,
    "z": 0.99,
    "acceleration": 0.99,
    "gyroX": 0.01,
    "gyroY": 0.02,
    "gyroZ": 0.01,
    "sensorTemperature": 27.50,
    "motionStatus": "Idle",
    "gestureCount": 3,
    "fallCount": 0
}
```

The temperature value represents the sensor's internal
temperature and does not measure body temperature.

## Demonstration Scenarios

| Scenario | Expected Behavior |
|----------|-------------------|
| Stationary sensor | Idle status |
| Simulated movement | Changing acceleration graph |
| Tilt gesture | Gesture counter increases |
| Simulated impact sequence | Visual warning and event count |
| Reset | Counters return to zero |

## Future Enhancements

- MQTT-based communication
- Cloud-based sensor data storage
- Machine learning-based activity classification
- Historical sensor data analytics
- Mobile application integration
- Hardware calibration and controlled validation
- Authenticated wireless communication
- Automated sensor testing

## Limitations and Disclaimer

This project is an educational IoT prototype.

The browser dashboard uses synthetic sensor readings.
The ESP32 firmware requires physical hardware testing,
calibration and validation.

The detection algorithm may produce false positives
and false negatives.

This system must not be used for actual infant monitoring,
medical assessment or safety-critical decisions.

## Author

**Amitha Reddy Basu**

Master's in Data Science  
New Jersey Institute of Technology (NJIT)

[GitHub Profile](https://github.com/Amitha-reddy26)