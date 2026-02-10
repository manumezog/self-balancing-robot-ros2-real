#include <MPU6050_tockn.h>
#include <Wire.h>

MPU6050 mpu6050(Wire);

// --- PIN CONFIGURATION ---
const int ENA = 10; 
const int IN1 = 6; 
const int IN2 = 7;
const int LED = 13;

// --- TUNED PARAMETERS ---
float targetAngle = -1.0;  
int deadband = 55;         
double Kp = 70.0;          
double Ki = 0.5;           
double Kd = 4.5;           

float error, lastError, integratedError, derivative;
unsigned long lastTime;
bool isSystemReady = false;

void setup() {
  Serial.begin(115200); // Ensure your Serial Monitor/Plotter matches this
  Wire.begin();
  mpu6050.begin();
  
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(LED, OUTPUT);

  // Startup Sequence
  for(int i=0; i<10; i++) {
    digitalWrite(LED, HIGH); delay(50);
    digitalWrite(LED, LOW);  delay(50);
  }

  mpu6050.calcGyroOffsets(true);
  digitalWrite(LED, HIGH); 
  delay(1000); 
  
  lastTime = millis();
  isSystemReady = true;
}

void loop() {
  if (!isSystemReady) return;

  mpu6050.update();
  float currentAngle = mpu6050.getAngleY();

  // Safety Kill-Switch
  if (abs(currentAngle - targetAngle) > 35) {
    stopMotors();
    digitalWrite(LED, LOW);
    // Even if stopped, keep printing for debug
    printDebug(currentAngle, 0, 0); 
    return;
  } else {
    digitalWrite(LED, HIGH);
  }

  unsigned long now = millis();
  float dt = (now - lastTime) / 1000.0;
  if (dt <= 0) return;

  error = targetAngle - currentAngle;
  integratedError += error * dt;
  integratedError = constrain(integratedError, -50, 50); 
  derivative = (error - lastError) / dt;
  
  float pidOutput = (Kp * error) + (Ki * integratedError) + (Kd * derivative);

  // Drive and Debug
  int currentPWM = moveRobot(pidOutput); 
  printDebug(currentAngle, pidOutput, currentPWM);

  lastError = error;
  lastTime = now;
}

// Modified to return the PWM value for debugging
int moveRobot(float speed) {
  float absSpeed = abs(speed);
  if (absSpeed < 0.2) { stopMotors(); return 0; }

  int finalPWM;
  if (abs(error) > 5.0) { 
    finalPWM = map(absSpeed, 0, 100, 110, 255); 
  } else {
    finalPWM = constrain(absSpeed + 60, 0, 120); 
  }
  
  int pwmValue = constrain(finalPWM, 0, 255);

  if (speed > 0) {
    digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  } else {
    digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  }
  analogWrite(ENA, pwmValue);
  return pwmValue;
}

// Serial Plotter format: "Label1:Value1,Label2:Value2"
void printDebug(float angle, float pid, int pwm) {
  Serial.print("Angle:");
  Serial.print(angle);
  Serial.print(",");
  Serial.print("PID:");
  Serial.print(pid / 10.0); // Scaled down so it fits on same graph as Angle
  Serial.print(",");
  Serial.print("PWM:");
  Serial.println(pwm / 10.0); // Scaled down
}

void stopMotors() {
  analogWrite(ENA, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
}