#include <Wire.h>
#include <MPU6050_tockn.h>

MPU6050 mpu6050(Wire);

// Motor Pins
const int ENA = 10;
const int IN1 = 6;
const int IN2 = 7;

void setup() {
  Serial.begin(115200);
  Wire.begin();
  
  // Initialize IMU
  mpu6050.begin();
  Serial.println("Calibrating IMU... Keep it still.");
  mpu6050.calcGyroOffsets(true);
  
  // Initialize Motor Pins
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
}

void loop() {
  mpu6050.update();
  float angleY = mpu6050.getAngleY();

  Serial.print("Angle Y: ");
  Serial.println(angleY);

  // Simple Logic: If tilted forward (> 5 deg), spin motor forward
  if (angleY > 5.0) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    analogWrite(ENA, 150); // Mid-speed
    Serial.println(" -> MOVING FORWARD");
  } 
  // If tilted backward (< -5 deg), spin motor backward
  else if (angleY < -5.0) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    analogWrite(ENA, 150);
    Serial.println(" -> MOVING BACKWARD");
  } 
  // Otherwise stop
  else {
    analogWrite(ENA, 0);
  }

  delay(50); 
}