/* CICS256: Make
 * Arduino 101
 */
#include <ESP32Servo.h>
#define SERVO1 23
#define POT A0
Servo myservo;  // create servo object to control a servo
void setup() {
  myservo.attach(SERVO1);  // attaches the servo on pin 23
}

void loop() {
  myservo.write(analogRead(A0)/4095.0*180);
  delay(5);
}















