# Architecture decisions

The MPU-6050 sends readings to the ESP32 over I²C. The ESP32 drives the buzzer and sends metrics to Grafana Cloud over Wi-Fi.

## 1. Use cushion tilt to detect sitting

A person sitting still can produce as little vibration as an empty chair. The sensor worked best on the side of the cushion, where sitting changes its resting angle. The ESP32 checks tilt after movement settles and compares it with the empty-chair reading. Reset the board with the chair empty after moving the sensor. [Detector code](../lib/occupancy/occupancy.cpp)

## 2. Send readings directly to Grafana

The ESP32 already has Wi-Fi, and Grafana can accept the readings directly. This avoids running an MQTT broker or a separate server. The board sends a reading about every five seconds and on state changes. It uses a write-only token over HTTPS, with server certificate checks disabled. Readings missed during an outage are lost. [Upload code](../src/main.cpp)

## 3. Run the alarm on the ESP32

The timer and buzzer work from the sensor readings, so the alarm doesn't need a reply from Grafana. Slow uploads or Wi-Fi retries can still delay sensing because they run in the same loop. [Timer code](../src/OccupancyTimer.cpp)
