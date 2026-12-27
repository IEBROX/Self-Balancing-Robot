#include <Wire.h>

#define MPU6050_ADDR 0x68

void setup() {
  Serial.begin(115200);
  Wire.begin();

  // Wake up MPU6050
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission();

  Serial.println("MPU6050 Tilt Angle Test");
  Serial.println("-----------------------");
}

void loop() {

  int16_t ax, ay, az;

  // Request accelerometer data
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);

  Wire.requestFrom(MPU6050_ADDR, 6, true);

  if (Wire.available() == 6) {

    ax = Wire.read() << 8 | Wire.read();
    ay = Wire.read() << 8 | Wire.read();
    az = Wire.read() << 8 | Wire.read();

    // Calculate tilt angle around X axis
    float angleX = atan2(
      (float)ax,
      sqrt((float)ay * ay + (float)az * az)
    ) * 180.0 / PI;

    // Calculate tilt angle around Y axis
    float angleY = atan2(
      (float)ay,
      sqrt((float)ax * ax + (float)az * az)
    ) * 180.0 / PI;

    Serial.print("AX: ");
    Serial.print(ax);

    Serial.print("  AY: ");
    Serial.print(ay);

    Serial.print("  AZ: ");
    Serial.print(az);

    Serial.print("  | Angle X: ");
    Serial.print(angleX, 2);

    Serial.print("°  | Angle Y: ");
    Serial.print(angleY, 2);

    Serial.println("°");
  }

  delay(100);
}