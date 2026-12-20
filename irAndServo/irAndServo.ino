#include <IRremote.hpp>
#include <Servo.h>
Servo myServo;

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(12, ENABLE_LED_FEEDBACK);
  myServo.attach(3);
}

void loop() {
  int button,angle,prev;
  if(IrReceiver.decode()) {
    button = IrReceiver.decodedIRData.command;
    Serial.print("button code: ");
    Serial.println(button);
    switch(button) {
      case 69:

        break;

      case 70:
        break;

      case 71:
        break;

      case 68:
        break;

      case 64:
        break;

      case 67:
        break;

      case 7:
        break;

      case 21:
        break;

      case 9:
        break;

      case 22:
        myServo.write(0);
        break;

      case 25:
        break;

      case 13:
        break;

      case 12:
        myServo.write(20);
        break;

      case 24:
        myServo.write(40);
        break;

      case 94:
        myServo.write(60);
        break;

      case 8:
        myServo.write(80);
        break;

      case 28:
        myServo.write(100);
        break;

      case 90:
        myServo.write(120);
        break;

      case 66:
        myServo.write(140);
        break;

      case 82:
        myServo.write(160);
        break;

      case 74:
        myServo.write(180);
        break;

    }
    IrReceiver.resume();
  }
  delay(10);
}
