#include <Servo.h>
#include <Stepper.h>

Servo myServo;
Stepper motor(2048, 8, 10, 9, 11);

void setup() {
  Serial.begin(9600);
  while (!Serial) {
    ; 
  }
  
  myServo.attach(3);
  pinMode(A4, INPUT);
  pinMode(A5, INPUT);
  
  Serial.println("=========================================");
  Serial.println("  Toy Car Diagnostics Online!            ");
  Serial.println("=========================================");
}

void loop() {
  int vrx, vry, steerAngle, speed;
  
  vrx = analogRead(A4);
  vry = analogRead(A5);
  
  steerAngle = map(vrx, 0, 1023, 0, 180);
  myServo.write(steerAngle);
  
  Serial.print("Joystick X: ");    Serial.print(vrx);
  Serial.print(" \t| Angle: ");   Serial.print(steerAngle);
  Serial.print(" \t| Joystick Y: ");    Serial.print(vry);

  if (vry <= 480) {
    speed = map(vry, 0, 480, 10, 1);
    
    Serial.print(" \t| Mode: REVERSE \t| Speed RPM: "); 
    Serial.println(speed);
    
    motor.setSpeed(speed);
    motor.step(-10);
  }
  else if (vry >= 540) {
    speed = map(vry, 540, 1023, 1, 10);
    
    Serial.print(" \t| Mode: FORWARD \t| Speed RPM: "); 
    Serial.println(speed);
    
    motor.setSpeed(speed);
    motor.step(10);
  }
  else {
    Serial.println(" \t| Mode: NEUTRAL (Idling) \t| Speed RPM: 0");
  }
  
  delay(50); 
}