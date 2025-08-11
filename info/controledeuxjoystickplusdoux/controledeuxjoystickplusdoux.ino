#include <Servo.h>

// Déclaration des servos
Servo servo1, servo2, servo3, servo4;  // 1-3: FS90 (rotation continue), 4: MG90S

// Broches joystick
const int joyX1 = A0, joyY1 = A1;
const int joyX2 = A2, joyY2 = A3;

// Variables de position
float pos1 = 90, pos2 = 90, pos3 = 90, pos4 = 90;

void setup() {
  // Configuration des servos
  servo1.attach(9);   // FS90
  servo2.attach(10);  // FS90
  servo3.attach(11);  // FS90
  servo4.attach(12, 500, 2500);  // MG90S avec réglage PWM
  
  // Initialisation
  stopAllServos();
  delay(1000);
}

void loop() {
  static unsigned long lastUpdate = 0;
  if (millis() - lastUpdate >= 20) {  // 50Hz
    lastUpdate = millis();
    
    // Contrôle des FS90 (rotation continue)
    controlContinuousServo(servo1, joyX1, pos1);
    controlContinuousServo(servo2, joyY1, pos2);
    controlContinuousServo(servo3, joyX2, pos3);
    
    // Contrôle du MG90S (position)
    controlPositionServo(servo4, joyY2, pos4);
  }
}

void controlContinuousServo(Servo &servo, int joyPin, float &pos) {
  int joyVal = analogRead(joyPin);
  float target = map(joyVal, 0, 1023, 0, 180);
  
  // Lissage plus efficace
  pos = pos + (target - pos) * 0.1;
  
  // Seuils pour éviter les vibrations autour du point neutre
  if (pos > 85 && pos < 95) {
    servo.write(90);  // Arrêt complet
  } else {
    servo.write(pos);
  }
}

void controlPositionServo(Servo &servo, int joyPin, float &pos) {
  int joyVal = analogRead(joyPin);
  float target = map(joyVal, 0, 1023, 10, 170);  // Limites de sécurité
  
  // Lissage avec contrainte
  pos = constrain(pos + (target - pos) * 0.2, 10, 170);
  servo.write(pos);
}

void stopAllServos() {
  servo1.write(90);  // Arrêt pour FS90
  servo2.write(90);
  servo3.write(90);
  servo4.write(90);  // Position centrale pour MG90S
}