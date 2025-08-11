#include <Servo.h>

Servo servo1, servo2;
const int joyX = A0;
const int joyY = A1;

// Variables de lissage
float pos1 = 90, pos2 = 90;
unsigned long prevMillis = 0;

void setup() {
  servo1.attach(9);
  servo2.attach(10);
  servo1.write(90);
  servo2.write(90);
  delay(1000); // Initialisation
}

void loop() {
  if (millis() - prevMillis >= 20) {  // Contrôle à 50Hz
    prevMillis = millis();
    
    // Lecture joystick
    int xVal = analogRead(joyX);
    int yVal = analogRead(joyY);
    
    // Lissage manuel (facteur 0.1 à 0.3)
    pos1 += (map(xVal, 0, 1023, 0, 180) - pos1) * 0.2;
    pos2 += (map(yVal, 0, 1023, 0, 180) - pos2) * 0.2;
    
    servo1.write(pos1);
    servo2.write(pos2);
  }
}