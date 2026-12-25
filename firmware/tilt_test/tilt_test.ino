// Untested on hardware. Assumes sensor flat, X axis pointing forward.
#include <Wire.h>
const int MPU = 0x68;
float angle = 0, gyroBias = 0;
unsigned long last;

bool readMPU(float &ax, float &az, float &gy) {
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(MPU, 14) != 14) return false;
  int16_t v[7];
  for (int i = 0; i < 7; i++) {
    int hi = Wire.read();
    int lo = Wire.read();
    v[i] = (hi << 8) | lo;
  }
  ax = v[0]; az = v[2];
  gy = v[5] / 131.0;   // degrees per second
  return true;
}

void setup() {
  Serial.begin(115200);
  Wire.begin(8, 9);
  Wire.beginTransmission(MPU);
  Wire.write(0x6B);    // wake the sensor
  Wire.write(0);
  Wire.endTransmission();
  delay(1000);         // keep it still while calibrating

  float ax, az, gy;
  int n = 0;
  for (int i = 0; i < 500; i++) {
    if (readMPU(ax, az, gy)) { gyroBias += gy; n++; }
    delay(2);
  }
  if (n > 0) gyroBias /= n;
  if (readMPU(ax, az, gy)) angle = atan2(-ax, az) * RAD_TO_DEG;
  last = micros();
}

void loop() {
  float ax, az, gy;
  if (!readMPU(ax, az, gy)) {
    Serial.println("MPU6050 not found - check wiring");
    delay(500);
    last = micros();
    return;
  }
  unsigned long now = micros();
  float dt = (now - last) / 1e6;
  last = now;
  float accAngle = atan2(-ax, az) * RAD_TO_DEG;
  angle = 0.98 * (angle + (gy - gyroBias) * dt) + 0.02 * accAngle;
  Serial.println(angle);
  delay(5);
}
