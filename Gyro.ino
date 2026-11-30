#include <Wire.h>
#include <Servo.h>

Servo gimbal;

const int MPU = 0x68;

int16_t Ax, Ay, Az;
float angle;
int servoAngle;

void setup() {
  Serial.begin(9600);
  Wire.begin();

  Wire.beginTransmission(MPU);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission();

  gimbal.attach(9);
  gimbal.write(90);
}

void loop() {
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, 6, true);

  Ax = (Wire.read() << 8) | Wire.read();
  Ay = (Wire.read() << 8) | Wire.read();
  Az = (Wire.read() << 8) | Wire.read();

  angle = atan2(Ay, Az) * 180.0 / PI;

  servoAngle = constrain(90 - angle, 0, 180);

  gimbal.write(servoAngle);

  Serial.print("Angle: ");
  Serial.print(angle);
  Serial.print(" | Servo: ");
  Serial.println(servoAngle);

  delay(50);
}