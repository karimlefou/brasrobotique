#include <Servo.h>

// Déclaration des servos
Servo servo1, servo2;

// Broches
const int joyX = A0;    // Axe X pour Servo 1
const int joyY = A1;    // Axe Y pour Servo 2
const int servo1Pin = 9; // PWM Servo 1
const int servo2Pin = 10; // PWM Servo 2

// Paramètres
const int neutral = 512; // Valeur centrale du joystick
const int deadZone = 30; // Zone morte pour éviter le drift

void setup() {
  servo1.attach(servo1Pin);
  servo2.attach(servo2Pin);
  servo1.write(90); // Position neutre
  servo2.write(90);
  delay(1000); // Temps de stabilisation
}

void loop() {
  // Lecture brutale mais efficace
  int xVal = analogRead(joyX);
  int yVal = analogRead(joyY);

  // Gestion Servo 1 (Axe X)
  if (abs(xVal - neutral) > deadZone) {
    int angle1 = map(xVal, 0, 1023, 0, 180);
    servo1.write(angle1);
  }

  // Gestion Servo 2 (Axe Y)
  if (abs(yVal - neutral) > deadZone) {
    int angle2 = map(yVal, 0, 1023, 180, 0); // Inversion Y si nécessaire
    servo2.write(angle2);
  }

  delay(20); // Contrôle à ~50Hz
}
