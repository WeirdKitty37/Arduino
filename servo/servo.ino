#include <Servo.h>
Servo myServo;

void setup() {
  // put your setup code here, to run once:
  myServo.attach(3);
}

void loop() {
  int i;
  // put your main code here, to run repeatedly:
  for(i=90;i<=180;i=i+10) {
    myServo.write(i);
    delay(200);
  }
  for(i=180;i>=0;i=i-10) {
    myServo.write(i);
    delay(200);
  }
  for(i=0;i<=90;i=i+10) {
    myServo.write(i);
    delay(200);
  }
}
