#include <MPU6050_tockn.h>
#include <Wire.h>

MPU6050 mpu6050(Wire);

void setup() {
  Serial.begin(115200);
  Wire.begin();
  mpu6050.begin();
  
  Serial.println("========================================");
  Serial.println("KEEP ROBOT PERFECTLY STILL - CALIBRATING");
  Serial.println("========================================");
  
  mpu6050.calcGyroOffsets(true); 
}

void loop() {
  mpu6050.update();
  float rawAngle = mpu6050.getAngleY(); // or getAngleX

  // If the sensor is upside down, it reads 180. 
  // We subtract 180 (or 175) to bring the "equilibrium" back to 0.
  float correctedAngle;
  
  if (rawAngle > 0) {
    correctedAngle = rawAngle - 180;
  } else {
    correctedAngle = rawAngle + 180;
  }

  Serial.print("Raw:"); Serial.print(rawAngle);
  Serial.print("  Corrected:"); Serial.println(correctedAngle);
  
  delay(10);
}