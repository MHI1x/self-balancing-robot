# Wiring

```mermaid
flowchart LR
  BAT[2 x 18650] --> SW[Switch]
  SW --> VM[TB6612 VM]
  SW --> BUCK[Buck 5.0 V]
  BUCK --> ESP[ESP32-S3 5V pin]
  ESP -->|3V3| LOGIC[MPU6050, encoders, TB6612 VCC and STBY]
  ESP -->|I2C| IMU[MPU6050]
  ESP -->|GPIO 4-7, 15, 16| DRV[TB6612 inputs]
  DRV --> MOT[Motors]
  MOT -->|encoders, GPIO 11-14| ESP
```

| Signal | GPIO |
|---|---|
| SDA, SCL, INT | 8, 9, 10 |
| PWMA, AIN1, AIN2 | 4, 5, 6 |
| PWMB, BIN1, BIN2 | 7, 15, 16 |
| Left encoder A, B | 11, 12 |
| Right encoder A, B | 13, 14 |

Left motor on AO1/AO2, right motor on BO1/BO2. Join all grounds, including battery negative.

**Checks:** set the buck to 5.0 V before connecting it. Switch the battery off while USB is plugged in. Check pins against your board's pinout.
